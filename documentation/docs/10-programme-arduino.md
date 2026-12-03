---
title: Programme Arduino du miroir Wi-Fi
sidebar_position: 11
description: Sketch utilisé sur l’ESP32-S3-CAM, raccordements et prise de vue déclenchée par le badge.
---

import Glossaire, {RepereGlossaire} from '@site/src/components/Glossaire';

# Programme Arduino du miroir Wi-Fi

<RepereGlossaire />

L’<Glossaire terme="esp32">ESP32-S3-CAM</Glossaire> N16R8 pilote le lecteur RC522, la LED RGB, le buzzer et la caméra. Il utilise le Wi-Fi pour vérifier le badge auprès de l’<Glossaire terme="api">API</Glossaire> du projet et lui transmettre chaque photo. L’iPhone utilise aussi ce réseau pour demander au miroir de lire une carte lors de l’inscription ou de la récupération.

**[Télécharger le sketch Arduino complet](/arduino/fairest_one-s3.zip)**. Décompressez l’archive et ouvrez `fairest_one/fairest_one.ino`. Le dossier contient le programme utilisé pour le prototype, le fichier `camera_s3.h` pour la caméra et le modèle `config.example.h` pour préparer la configuration locale. [Consulter ces trois fichiers dans le dépôt](https://github.com/SabSab93/Fairest-One/tree/729ce81535b8764b6d822d3c9ff4e82a79fad2f0/firmware/fairest_one).

## Raccordements sur la carte S3

| Composant | Repère sur le composant | <Glossaire terme="gpio">GPIO</Glossaire> de l’ESP32-S3 |
| --- | --- | --- |
| <Glossaire terme="led-rgb">LED RGB</Glossaire> | Rouge / vert / bleu | 38 / 40 / 39 |
| Buzzer | Signal | 47 |
| RC522 | SDA (SS en mode <Glossaire terme="spi">SPI</Glossaire>) / RST | 21 / 14 |
| RC522 | SCK / MOSI / MISO | 42 / 41 / 1 |

Le RC522 est alimenté en 3,3 V avec une masse commune. Les GPIO 38 à 40 sont partagés avec le logement microSD de la carte. Laissez ce logement vide avec ce câblage. Au démarrage, le programme allume successivement le rouge, le vert et le bleu pendant trois secondes chacun pour permettre de vérifier les trois fils.

## Du badge à la photo

Au repos, le miroir attend un badge sur le RC522. Il en lit l’identifiant et demande à l’API si le badge est inscrit. Pour un badge reconnu, le miroir lance la prise de vue au premier bip, sur le **3**. Le décompte bleu **3, 2, 1** se poursuit pendant la capture et l’envoi du JPEG par HTTPS. Après le décompte, le voyant vert et un bip confirment l’enregistrement. Un badge inconnu provoque un signal rouge et sonore et la séquence s’arrête avant la prise de vue.

Le fichier `camera_s3.h` configure la caméra pour produire les JPEG au format VGA et placer son tampon d’image en <Glossaire terme="psram">PSRAM</Glossaire>.

```cpp
config.pixel_format = PIXFORMAT_JPEG;
config.frame_size = FRAMESIZE_VGA;
config.jpeg_quality = 12;
config.fb_count = 1;
config.fb_location = CAMERA_FB_IN_PSRAM;
config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
```

La caméra écarte l’image déjà en attente avant de prendre celle de l’essayage. Pour photographier une autre monture, retirez le badge, changez de lunettes et présentez-le de nouveau au miroir. Si l’iPhone a demandé une lecture pour associer la carte ou retrouver la session, ce passage sert uniquement à cette opération.

Pour téléverser le sketch, configurer le Wi-Fi et faire un premier essayage, suivez le [guide de mise en route](./12-mise-en-route.md).
