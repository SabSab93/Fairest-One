---
title: Démarrer le miroir et l’application
sidebar_position: 13
description: Lancer la démonstration, configurer le partage Wi-Fi et installer Fairest One sur iPhone ou Android.
---

import Glossaire, {RepereGlossaire} from '@site/src/components/Glossaire';

# Démarrer le miroir et l’application

<div className="guide-miroir">

Pour installer Fairest One avec vos propres comptes et un nouveau miroir, commencez par le [guide de reprise](./14-reprendre-le-projet.md).

## Supports A4 à imprimer {/* #supports-a4 */}

- <a href="/supports/Affiche-Fairest-One-A4.pdf" download>Télécharger l’affiche A4 (PDF)</a> pour présenter Fairest One en magasin.
- <a href="/supports/Mode-emploi-express-Fairest-One-A4.pdf" download>Télécharger le mode d’emploi express A4 (PDF)</a> pour guider les essayages sur Android et iPhone.

## 1. Lancer la démonstration

Le miroir a déjà mémorisé le Wi-Fi et Fairest One est installé sur le téléphone. Si vous préparez un nouvel appareil, utilisez la [première configuration](#premiere-installation).

1. **Activez le partage Wi-Fi.** Pour la démo, Sabrina le fournit avec son iPhone. Dans **Réglages → Partage de connexion**, activez **Autoriser d’autres utilisateurs** et **Maximiser la compatibilité**. Laissez le partage actif pendant l’essayage.
2. **Alimentez le miroir.** Branchez son port **USB / OTG** à un **chargeur USB 5 V**. Après le cycle rouge, vert, bleu, attendez quelques secondes pendant que le miroir rejoint le partage mémorisé.
3. **Ouvrez Fairest One** sur le téléphone choisi. Préparez un badge et suivez le parcours ci-dessous.

Le Mac intervient lors de la configuration du miroir ou de l’installation de l’application. Pendant la démo, le miroir est alimenté par le chargeur et les appareils communiquent en Wi-Fi.

<RepereGlossaire />

### Avec l’iPhone {/* #relier-liphone-au-miroir */}

Si l’adresse est déjà enregistrée, ouvrez **Fairest One**. Si c’est la première connexion ou si l’adresse a changé, recopiez la ligne **Adresse du miroir** du moniteur série dans **Adresse Wi-Fi du miroir** et touchez **Utiliser cette adresse**. Autorisez le **Réseau local** si iOS le demande.

<figure className="capture-app capture-app--large">
  <img src="/img/app/iphone-adresse-miroir.png" alt="Champ Adresse Wi-Fi du miroir sur iPhone, suivi du bouton Utiliser cette adresse." width="780" height="473" loading="lazy" />
  <figcaption>Recopiez l’adresse affichée par votre miroir. Celle de la capture correspond à notre démonstration.</figcaption>
</figure>

### Avec Android {/* #préparer-android */}

Pour l’essai sur Android, nous avons récupéré un téléphone compatible NFC. Connectez cet Android au **partage de connexion activé par Sabrina sur son iPhone**, le même réseau que le miroir. Activez le NFC, puis ouvrez **Fairest One**. Gardez cette installation de l’application et ce téléphone pour retrouver les photos du badge inscrit.

### Faire un essayage

1. **Inscrivez le badge.** Dans **Nouveau client**, saisissez l’e-mail. Sur iPhone, présentez le badge au miroir à l’invite. Sur Android, présentez-le au dos du téléphone.
2. **Regardez la caméra, puis présentez le badge au miroir.** La prise de vue démarre au **premier bip** du décompte. Le voyant vert et un bip confirment l’enregistrement.
3. **Ouvrez la galerie.** Dans **Récupérer ma session**, relisez le même badge comme à l’inscription. Touchez une miniature pour l’agrandir.

[Voir les détails du parcours sur chaque téléphone et de l’envoi des photos](./11-parcours-utilisateur.mdx).

## 2. Première configuration {/* #premiere-installation */}

### Relier le miroir au partage Wi-Fi {/* #1-connecter-le-miroir-au-wi-fi */}

1. Activez le partage sur le téléphone qui fournit le réseau. Sur iPhone, activez **Autoriser d’autres utilisateurs** et **Maximiser la compatibilité** si l’option est disponible. Gardez l’écran **Partage de connexion** ouvert jusqu’à la première connexion du miroir.
2. Reliez le miroir à l’ordinateur par un **câble USB de données**. Dans Arduino IDE, sélectionnez le port du miroir et ouvrez le <Glossaire terme="moniteur-serie">moniteur série</Glossaire> à **115200 bauds**, avec **New Line**.
3. Renseignez les deux valeurs ci-dessous, dans l’ordre des invites. Validez chacune avec **Entrée**.

   | Invite dans le moniteur série | Valeur à saisir |
   | --- | --- |
   | `Nom du partage de connexion :` | Le nom exact de votre réseau Wi-Fi. Pour un partage de connexion, relevez le nom sous lequel le réseau apparaît sur un autre appareil. Respectez les espaces et les majuscules. |
   | `Mot de passe Wi-Fi :` | Le mot de passe affiché dans les réglages du partage ou du réseau Wi-Fi choisi. |

4. Attendez **Wi-Fi enregistre pour les prochains demarrages**, puis relevez l’adresse annoncée par **Adresse du miroir**. L’ESP32-S3-CAM garde les paramètres après une coupure d’alimentation. Vous pouvez ensuite le brancher à son chargeur.

Pour changer de réseau, démarrez le miroir avec l’ancien partage désactivé. Envoyez `wifi` dans le moniteur série pendant que le miroir tente de se reconnecter, puis saisissez le nouveau nom et le nouveau mot de passe.

### Programmer une nouvelle carte ESP32-S3-CAM {/* #programmer-la-carte */}

1. Téléchargez et décompressez [le programme Arduino du miroir](./10-programme-arduino.md). Ouvrez `fairest_one/fairest_one.ino` dans Arduino IDE.
2. Dans les préférences d’Arduino IDE, ajoutez `https://espressif.github.io/arduino-esp32/package_esp32_index.json` aux **URL de gestionnaire de cartes supplémentaires**. Dans le gestionnaire de cartes, installez **esp32 by Espressif Systems 3.3.12**. [Guide d’installation Espressif](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html).
3. Dans le gestionnaire de bibliothèques, installez **MFRC522 1.4.12** et **ArduinoJson 7.4.2**.
4. Créez `config.h` à partir de `config.example.h` et renseignez [la clé de signature et l’URL de votre API](./14-reprendre-le-projet.md#configurer-le-firmware).
5. Branchez la carte par USB, sélectionnez son port et configurez Arduino IDE.

| Réglage | Valeur |
| --- | --- |
| Carte | ESP32S3 Dev Module |
| Flash Size | 16 MB |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (2MB APP/12.5MB FATFS) |
| Port USB natif / OTG | USB Mode **Hardware CDC and JTAG**, USB CDC On Boot **Enabled** |
| Port USB-UART | USB CDC On Boot **Disabled** |

Cliquez sur **Téléverser**. Le moniteur série doit afficher la détection de la caméra avant la connexion Wi-Fi.

### Préparer l’installation de l’application {/* #installer-lapplication */}

Depuis la racine du dépôt, allez dans `mobile` et lancez `npm ci` avec la version de Node indiquée dans `mobile/.nvmrc`. Créez `.env.local` à partir de `.env.local.example`, puis renseignez `EXPO_PUBLIC_API_URL` avec l’adresse HTTPS de **votre API, terminée par `/api/`**. [Préparer le serveur et l’URL de l’application](./14-reprendre-le-projet.md#installer-app).

<details>
<summary>Installer ou réinstaller Fairest One sur iPhone avec Xcode</summary>

1. Sur un Mac avec Xcode, placez le projet dans un **chemin de dossier sans espaces**. Dans `mobile`, lancez `npx expo prebuild --platform ios --no-clean` pour préparer le projet Xcode.
2. Branchez l’iPhone, déverrouillez-le et acceptez **Faire confiance**. Si le **Mode développeur** est désactivé, activez-le dans **Réglages → Confidentialité et sécurité**, puis confirmez après le redémarrage de l’iPhone.
3. Ouvrez `mobile/ios/FairestOne.xcworkspace` dans Xcode. Choisissez l’iPhone physique comme destination et votre équipe dans **Signing & Capabilities**. Si Xcode refuse l’identifiant d’app du projet, choisissez un **Bundle Identifier** unique pour votre équipe.
4. Pour installer une version autonome, choisissez **Release** dans **Product → Scheme → Edit Scheme → Run**, puis cliquez sur **Run**. Ouvrez ensuite **Fairest One** sur l’iPhone. Si le profil de signature de développement expire, relancez l’installation depuis Xcode.

</details>

<details>
<summary>Installer Fairest One sur un appareil Android</summary>

Avec Android Studio, le SDK Android et Java configurés, branchez un téléphone compatible NFC et autorisez le **débogage USB**. Dans `mobile`, exécutez `npm run android -- --device --variant release`. Ouvrez l’application, activez le NFC et rejoignez le réseau utilisé pour le test. [Commandes de compilation native Expo](https://docs.expo.dev/more/expo-cli/#compiling).

</details>

## 3. Résoudre un blocage {/* #depannage */}

- **Moniteur série vide.** Sur le port USB natif / OTG, vérifiez **USB CDC On Boot → Enabled**. Après un changement de ce réglage, téléversez de nouveau le programme.
- **« Miroir Wi-Fi inaccessible ».** Vérifiez que le partage est toujours actif et contrôlez l’autorisation **Réseau local** dans les réglages de l’iPhone. Si le miroir a changé d’adresse, recopiez celle du moniteur série dans l’application.
- **Galerie vide.** Relisez le même badge. Sur Android, utilisez le téléphone et l’installation qui ont inscrit le badge. Le voyant vert et le bip signalent que la photo a été enregistrée. Le moniteur série indique alors `Photo upload: HTTP 200`.

<details>
<summary>Tester l’adresse du miroir</summary>

Depuis un appareil connecté au même réseau, ouvrez `http://<IP-du-miroir>/mirror/status` dans un navigateur. Remplacez `<IP-du-miroir>` par l’adresse affichée dans le moniteur série. Le miroir répond `fairest-one-wifi-v1`.

</details>

</div>
