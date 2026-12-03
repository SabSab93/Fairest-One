// ESP32-C6 or ESP32-S3-CAM N16R8 (16 MB Flash, OPI PSRAM, 2 MB app partition).
// Arduino ESP32 core 3.3.12; MFRC522 1.4.12; ArduinoJson 7.4.2.
// Wi-Fi mirror with autonomous try-ons and optional iPhone controls.
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <Preferences.h>
#include <NetworkClientSecure.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include <mbedtls/md.h>
#include <time.h>
#include "config.h"

#ifndef MIRROR_API_URL
#define MIRROR_API_URL "https://fairest-one-documentation.vercel.app/api/clients"
#endif

#if CONFIG_IDF_TARGET_ESP32S3
#include "camera_s3.h"
// GPIOs 38-40 share the microSD socket. Leave it empty with this external RGB LED.
#define LED_RED 38
#define LED_GREEN 40
#define LED_BLUE 39
#define BUZZER_PIN 47
#define SS_PIN 21
#define RST_PIN 14
#define SCK_PIN 42
#define MOSI_PIN 41
// GPIO2 drives the board's status LED. Use the free GPIO1 for the reader output.
#define MISO_PIN 1
#else
#define LED_RED 5
#define LED_GREEN 6
#define LED_BLUE 4
#define BUZZER_PIN 20
#define SS_PIN 10
#define RST_PIN 3
#define SCK_PIN 19
#define MOSI_PIN 18
#define MISO_PIN 2
#endif

MFRC522 reader(SS_PIN, RST_PIN);
WebServer server(80);
bool connected = false;
String eventToken, eventJson;
uint32_t lastContact = 0;
enum Phase { IDLE, READING, WAIT_RESULT, COUNTDOWN, UPLOADING, WAIT_SAVE };
Phase phase = IDLE;
String token, uid;
uint32_t phaseStarted = 0, tickStarted = 0, absentSince = 0;
int countdown = 3;
bool waitRemoval = false;
bool autonomous = false;

void rgb(bool red, bool green, bool blue) {
  digitalWrite(LED_RED, RGB_COMMON_ANODE ? !red : red);
  digitalWrite(LED_GREEN, RGB_COMMON_ANODE ? !green : green);
  digitalWrite(LED_BLUE, RGB_COMMON_ANODE ? !blue : blue);
}
void pulse(uint16_t frequency, uint16_t duration) {
  if (BUZZER_ACTIVE) digitalWrite(BUZZER_PIN, HIGH);
  else tone(BUZZER_PIN, frequency);
  delay(duration);
  if (BUZZER_ACTIVE) digitalWrite(BUZZER_PIN, LOW);
  else noTone(BUZZER_PIN);
}
void beep(int count) {
  for (int i = 0; i < count && connected; ++i) {
    pulse(2000, 90);
    delay(100);
  }
}
String hexDigest(const unsigned char *digest) {
  char hex[65];
  for (int i = 0; i < 32; ++i) snprintf(hex + i * 2, 3, "%02x", digest[i]);
  return String(hex);
}
String signMirrorMessage(const String &data) {
  unsigned char digest[32];
  const auto *info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
  mbedtls_md_hmac(info, (const unsigned char *)MIRROR_SIGNING_KEY,
    strlen(MIRROR_SIGNING_KEY), (const unsigned char *)data.c_str(), data.length(), digest);
  return hexDigest(digest);
}
String proof(const char *action) {
  return signMirrorMessage(token + "|" + uid + "|" + action);
}
void emit(JsonDocument &doc) {
  eventToken = token;
  eventJson = "";
  serializeJson(doc, eventJson);
}
void event(const char *type, const char *action = nullptr) {
  JsonDocument doc;
  doc["type"] = type;
  doc["token"] = token;
  if (action) { doc["uid"] = uid; doc["proof"] = proof(action); }
  emit(doc);
}
void reset() {
  phase = IDLE;
  autonomous = false;
  token = "";
  uid = "";
  rgb(false, false, false);
  digitalWrite(BUZZER_PIN, LOW);
  if (!BUZZER_ACTIVE) noTone(BUZZER_PIN);
}
void error(const char *code) {
  Serial.printf("Operation stopped: %s\n", code);
  JsonDocument doc;
  doc["type"] = "error"; doc["token"] = token; doc["code"] = code;
  emit(doc);
  reset();
}
bool validToken(const String &s) {
  if (s.length() != 64) return false;
  for (char c : s) if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
  return true;
}

int postToApi(const char *action, JsonDocument &reply) {
  if (WiFi.status() != WL_CONNECTED || time(nullptr) < 1735689600) {
    Serial.println("API unavailable: Wi-Fi or clock not ready");
    return -1;
  }
  NetworkClientSecure client;
  client.useBuiltinCACertBundle();
  client.setHandshakeTimeout(5);
  HTTPClient http;
  http.setConnectTimeout(3500);
  http.setTimeout(5000);
  if (!String(MIRROR_API_URL).startsWith("https://") || !http.begin(client, MIRROR_API_URL)) return -1;
  http.addHeader("Content-Type", "application/json");
  JsonDocument request;
  request["action"] = action;
  if (token.length()) request["token"] = token;
  if (strcmp(action, "scan") == 0) {
    request["card_uid"] = uid;
    request["proof"] = proof(action);
  }
  String body;
  serializeJson(request, body);
  reply.clear();
  int status = http.POST(body);
  if (status == 200 && deserializeJson(reply, http.getString())) status = -1;
  http.end();
  if (status != 200) Serial.printf("Mirror API %s: %d\n", action, status);
  return status;
}

void startPhotoCapture();

void countdownSignal() {
  Serial.printf("Countdown: %d\n", countdown);
  rgb(false, false, true);
  if (countdown == 3) startPhotoCapture();
  pulse(2000, 75);
  if (countdown == 1) {
    rgb(false, false, false);
    phase = UPLOADING;
  }
}

void beginAutonomousCapture() {
  connected = false;
  autonomous = true;
  rgb(false, false, true);
  JsonDocument reply;
  if (postToApi("begin_recognition", reply) == 200) {
    token = reply["token"].as<String>();
    if (validToken(token) && postToApi("scan", reply) == 200) {
      String state = reply["state"] | "";
      if (state == "recognized") {
        phase = COUNTDOWN;
        tickStarted = millis();
        countdown = 3;
        countdownSignal();
        return;
      }
      if (state == "unknown") {
        Serial.println("Autonomous try-on: unregistered card");
        rgb(true, false, false);
        pulse(900, 200);
        reset();
        return;
      }
    }
    if (validToken(token)) postToApi("cancel", reply);
  }
  Serial.println("Autonomous try-on: card verification failed");
  rgb(true, false, false);
  pulse(900, 350);
  reset();
}

#if CONFIG_IDF_TARGET_ESP32S3
struct PhotoJob {
  char token[65];
  char uid[21];
};
enum PhotoResult { PHOTO_SAVED, PHOTO_CAMERA_FAILED, PHOTO_UPLOAD_FAILED };
QueueHandle_t photoJobs = nullptr;
QueueHandle_t photoResults = nullptr;
bool photoUploadRunning = false;

int uploadPhoto(const PhotoJob &job, const String &checksum);
int uploadPhoto(const PhotoJob &job, const String &checksum) {
  if (WiFi.status() != WL_CONNECTED || time(nullptr) < 1735689600) return -1;
  NetworkClientSecure client;
  client.useBuiltinCACertBundle();
  client.setHandshakeTimeout(5);
  HTTPClient http;
  http.setConnectTimeout(3500);
  http.setTimeout(10000);
  if (!String(MIRROR_API_URL).startsWith("https://") || !http.begin(client, MIRROR_API_URL)) return -1;
  http.addHeader("Content-Type", "image/jpeg");
  http.addHeader("X-Mirror-Token", job.token);
  http.addHeader("X-Mirror-Card", job.uid);
  http.addHeader("X-Mirror-Photo-Sha256", checksum);
  http.addHeader("X-Mirror-Proof", signMirrorMessage(String(job.token) + "|" + job.uid + "|capture_photo|" + checksum));
  int status = http.POST(latestPhoto->buf, latestPhoto->len);
  if (status == 200) {
    JsonDocument reply;
    if (deserializeJson(reply, http.getString()) || reply["state"] != "captured") status = -1;
  }
  http.end();
  return status;
}

void runPhotoJobs(void *) {
  PhotoJob job;
  while (xQueueReceive(photoJobs, &job, portMAX_DELAY) == pdTRUE) {
    PhotoResult result = PHOTO_CAMERA_FAILED;
    if (takeMirrorPhoto()) {
      unsigned char digest[32];
      const auto *info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
      mbedtls_md(info, latestPhoto->buf, latestPhoto->len, digest);
      const String checksum = hexDigest(digest);
      int status = uploadPhoto(job, checksum);
      // A retry sends the same frame and uses the same recognition challenge.
      if (status < 0 || status >= 500) status = uploadPhoto(job, checksum);
      Serial.printf("Photo upload: HTTP %d\n", status);
      result = status == 200 ? PHOTO_SAVED : PHOTO_UPLOAD_FAILED;
    }
    xQueueSend(photoResults, &result, portMAX_DELAY);
  }
  vTaskDelete(nullptr);
}

void startPhotoWorker() {
  photoJobs = xQueueCreate(1, sizeof(PhotoJob));
  photoResults = xQueueCreate(1, sizeof(PhotoResult));
  if (!photoJobs || !photoResults || xTaskCreate(runPhotoJobs, "mirror-photo", 12288, nullptr, 1, nullptr) != pdPASS) {
    if (photoJobs) vQueueDelete(photoJobs);
    if (photoResults) vQueueDelete(photoResults);
    photoJobs = nullptr;
    photoResults = nullptr;
    Serial.println("Photo worker unavailable");
  }
}

void checkPhotoResult() {
  // The worker can finish while the autonomous countdown is still audible.
  if (phase == COUNTDOWN) return;
  PhotoResult result;
  if (!photoUploadRunning || xQueueReceive(photoResults, &result, 0) != pdTRUE) return;
  photoUploadRunning = false;
  if (phase != UPLOADING) return;
  if (result != PHOTO_SAVED) {
    error(result == PHOTO_CAMERA_FAILED ? "camera_capture_failed" : "photo_upload_failed");
    return;
  }
  if (autonomous) {
    rgb(false, true, false);
    pulse(2600, 150);
    reset();
  } else {
    phase = WAIT_SAVE;
    phaseStarted = millis();
    event("photo_captured", "capture_status");
  }
}
#endif

void startPhotoCapture() {
#if CONFIG_IDF_TARGET_ESP32S3
  if (photoJobs && cameraReady && !photoUploadRunning) {
    PhotoJob job = {};
    token.toCharArray(job.token, sizeof(job.token));
    uid.toCharArray(job.uid, sizeof(job.uid));
    if (xQueueSend(photoJobs, &job, 0) == pdTRUE) {
      photoUploadRunning = true;
      if (!autonomous) {
        phase = UPLOADING;
        rgb(false, false, false);
        pulse(2600, 25);
      }
      return;
    }
  }
#endif
  error("camera_unavailable");
}

void handleCommand(const JsonDocument &doc) {
  String type = doc["type"] | "";
  if (type == "scan" && phase == IDLE) {
    token = doc["token"].as<String>();
    eventToken = "";
    eventJson = "";
    phase = READING; phaseStarted = millis();
    rgb(false, false, true);
    Serial.println("Scan armed: present card to RC522");
    return;
  }
  if (type == "cancel") { reset(); return; }
  if (type == "capture_saved" && phase == WAIT_SAVE) {
    Serial.println("Backend confirmed capture event"); reset(); return;
  }
  if (type != "card_result" || phase != WAIT_RESULT || !doc["recognized"].is<bool>()) return;
  if (!doc["recognized"].as<bool>()) {
    Serial.println("Rejected: no countdown or capture");
    rgb(true, false, false); beep(3);
    event("card_result_applied"); reset(); return;
  }
  rgb(false, true, false); beep(2);
  if (!(doc["capture"] | false)) { event("card_result_applied"); reset(); return; }
  if (!connected) { reset(); return; }
  phase = COUNTDOWN; phaseStarted = millis(); tickStarted = millis(); countdown = 3;
  Serial.println("Countdown: 3");
}
bool wakePresentedCard() {
  byte atqa[2]; byte size = sizeof(atqa);
  auto status = reader.PICC_WakeupA(atqa, &size);
  return status == MFRC522::STATUS_OK || status == MFRC522::STATUS_COLLISION;
}
void checkRemoval() {
  if (!waitRemoval) return;
  if (wakePresentedCard()) { absentSince = 0; reader.PICC_ReadCardSerial(); reader.PICC_HaltA(); reader.PCD_StopCrypto1(); }
  else if (absentSince == 0) absentSince = millis();
  else if (millis() - absentSince > 600) { waitRemoval = false; absentSince = 0; }
}
void handleHttp(bool polling) {
  if (autonomous) {
    server.send(409, "text/plain", "Autonomous try-on in progress");
    return;
  }
  const String body = server.arg("plain");
  JsonDocument doc;
  if (body.length() > 512 || deserializeJson(doc, body)) {
    server.send(400, "text/plain", "Invalid request");
    return;
  }
  String incoming = doc["token"] | "";
  if (!validToken(incoming)) {
    server.send(400, "text/plain", "Invalid token");
    return;
  }
  if (polling) {
    if (incoming == token) lastContact = millis();
    if (incoming == eventToken) server.send(200, "application/json", eventJson);
    else server.send(204);
    return;
  }
  String type = doc["type"] | "";
  if (type == "scan" && phase == IDLE) {
    connected = true;
  } else if (incoming != token) {
    server.send(409, "text/plain", "Mirror busy or session expired");
    return;
  }
  lastContact = millis();
  // Reply before running LED/buzzer feedback, which may take several hundred ms.
  server.send(204);
  handleCommand(doc);
}

String readWifiLine() {
  while (true) {
    if (Serial.available()) {
      String value = Serial.readStringUntil('\n');
      if (value.endsWith("\r")) value.remove(value.length() - 1);
      if (value.length()) return value;
    }
    delay(20);
  }
}

bool joinWifi(const char *ssid, const char *password) {
  WiFi.begin(ssid, password);
  const uint32_t started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 25000) delay(250);
  if (WiFi.status() == WL_CONNECTED) return true;
  WiFi.disconnect();
  return false;
}

void connectWifi() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);

  Preferences settings;
  const bool storageReady = settings.begin("fairest-wifi");
  JsonDocument savedNetwork;
  if (storageReady && settings.isKey("network")) {
    if (deserializeJson(savedNetwork, settings.getString("network"))) savedNetwork.clear();
  }
  const char *savedSsid = savedNetwork["ssid"] | "";
  const char *savedPassword = savedNetwork["password"] | "";
  if (*savedSsid && *savedPassword) {
    Serial.println("Connexion au Wi-Fi memorise.");
    for (;;) {
      if (joinWifi(savedSsid, savedPassword)) return;
      Serial.println("Wi-Fi memorise indisponible. Nouvelle tentative, ou envoyez wifi pour changer de reseau.");
      if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();
        if (command == "wifi") break;
      }
    }
  }

  for (;;) {
    Serial.println("Nom du partage de connexion :");
    const String ssid = readWifiLine();
    Serial.println("Mot de passe Wi-Fi :");
    const String password = readWifiLine();
    if (!joinWifi(ssid.c_str(), password.c_str())) {
      Serial.println("Connexion echouee. Verifiez le partage de connexion.");
      continue;
    }

    // Store both values together, only after the network accepted them.
    JsonDocument network;
    network["ssid"] = ssid;
    network["password"] = password;
    String encoded;
    serializeJson(network, encoded);
    if (storageReady && settings.putString("network", encoded) == encoded.length()) {
      Serial.println("Wi-Fi enregistre pour les prochains demarrages.");
    } else {
      Serial.println("Wi-Fi connecte, mais enregistrement impossible.");
    }
    return;
  }
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(1000);
  pinMode(LED_RED, OUTPUT); pinMode(LED_GREEN, OUTPUT); pinMode(LED_BLUE, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT); reset();
  // Hold each color long enough to check the wiring by eye.
  constexpr uint32_t ledTestDuration = 3000;
  rgb(true, false, false); Serial.printf("RGB test: RED (GPIO%d)\n", LED_RED); delay(ledTestDuration);
  rgb(false, true, false); Serial.printf("RGB test: GREEN (GPIO%d)\n", LED_GREEN); delay(ledTestDuration);
  rgb(false, false, true); Serial.printf("RGB test: BLUE (GPIO%d)\n", LED_BLUE); delay(ledTestDuration);
  reset();
  if (strlen(MIRROR_SIGNING_KEY) < 32 || String(MIRROR_SIGNING_KEY).startsWith("REPLACE_")) {
    Serial.println("Configure MIRROR_SIGNING_KEY in config.h first.");
    while (true) delay(1000);
  }
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  reader.PCD_Init(); reader.PCD_DumpVersionToSerial();
#if CONFIG_IDF_TARGET_ESP32S3
  beginMirrorCamera();
  startPhotoWorker();
#endif
  connectWifi();
  configTime(0, 0, "time.cloudflare.com", "pool.ntp.org");
  server.on("/mirror/status", HTTP_GET, [] {
    server.send(200, "text/plain", "fairest-one-wifi-v1");
  });
  server.on("/mirror/command", HTTP_POST, [] { handleHttp(false); });
  server.on("/mirror/event", HTTP_POST, [] { handleHttp(true); });
  server.begin();
  Serial.println("Autonomous try-on ready: present a registered card");
}
void loop() {
#if CONFIG_IDF_TARGET_ESP32S3
  checkPhotoResult();
  if (phase == IDLE && !photoUploadRunning && Serial.read() == 'j') exportMirrorPhoto();
#endif
  if (WiFi.status() != WL_CONNECTED || (connected && millis() - lastContact > 5500)) {
    if (connected) {
      reset();
      eventToken = "";
      eventJson = "";
      connected = false;
    }
  }
  static IPAddress lastIp;
  if (WiFi.status() == WL_CONNECTED) {
    if (WiFi.localIP() != lastIp) {
      lastIp = WiFi.localIP();
      Serial.print("Adresse du miroir : ");
      Serial.println(lastIp);
    }
    server.handleClient();
  } else {
    lastIp = IPAddress();
  }
  const bool readingFromApp = phase == READING;
  if (!readingFromApp) checkRemoval();
  // An explicit app read can wake a card still on the reader after an essayage.
  // Autonomous essayages still require removal before triggering another capture.
  const bool cardPresent = readingFromApp ? wakePresentedCard() :
    phase == IDLE && WiFi.status() == WL_CONNECTED && !waitRemoval && reader.PICC_IsNewCardPresent();
  if (cardPresent && reader.PICC_ReadCardSerial()) {
    uid = "";
    for (byte i = 0; i < reader.uid.size; i++) {
      char hex[3]; snprintf(hex, sizeof(hex), "%02X", reader.uid.uidByte[i]); uid += hex;
    }
    reader.PICC_HaltA(); reader.PCD_StopCrypto1();
    waitRemoval = true; absentSince = 0;
    if (readingFromApp) {
      phase = WAIT_RESULT; phaseStarted = millis();
      Serial.println("NFC read; waiting for app/backend confirmation");
      event("card_scanned", "scan");
    } else {
      beginAutonomousCapture();
    }
  }
  if (phase == COUNTDOWN) {
    const uint32_t now = millis();
    const uint32_t elapsed = now - tickStarted;
    if (autonomous && elapsed >= 200) rgb(false, false, false);
    if (elapsed >= 1000) {
      tickStarted = now;
      --countdown;
      if (autonomous) {
        countdownSignal();
      } else {
        Serial.printf("Countdown: %d\n", countdown);
        if (countdown == 1) startPhotoCapture();
      }
    }
  }
  if ((phase == READING && millis() - phaseStarted > 35000) ||
      (phase == WAIT_RESULT && millis() - phaseStarted > 12000) ||
      (phase == WAIT_SAVE && millis() - phaseStarted > 25000)) error("mirror_timeout");
  delay(20);
}
