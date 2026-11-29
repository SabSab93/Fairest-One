---
title: Mettre le miroir et l’application en route
sidebar_position: 13
description: Connecter le miroir au Wi-Fi, préparer son téléphone et vérifier la première photo d’essayage.
---

import Glossaire, {RepereGlossaire} from '@site/src/components/Glossaire';

# Mettre le miroir et l’application en route

<div className="guide-miroir">

Pour le premier essayage, préparez le miroir câblé, un badge compatible avec son lecteur, un téléphone connecté à Internet et un ordinateur avec l’IDE Arduino. Un **câble USB de données** relie le miroir à l’ordinateur pour lui indiquer le réseau à rejoindre.

<RepereGlossaire />

Si le miroir est déjà programmé et **Fairest One** installé, commencez ci-dessous. Sinon, ouvrez d’abord les [instructions de première installation](#premiere-installation).

## 1. Connecter le miroir au Wi-Fi

1. **Sur le téléphone**, activez le <Glossaire terme="partage-de-connexion">partage de connexion</Glossaire> et gardez-le actif. Sur iPhone, activez aussi **Maximiser la compatibilité**.
2. **Sur l’ordinateur**, branchez le miroir. Dans l’IDE Arduino, sélectionnez le port de la carte et ouvrez le <Glossaire terme="moniteur-serie">moniteur série</Glossaire>. Réglez-le sur **115200 bauds** et **New Line**.
3. **Dans le moniteur**, saisissez le nom du partage, puis son mot de passe, en validant chaque réponse. Le miroir les redemande à chaque démarrage.

Quand la ligne **Adresse du miroir** apparaît, le miroir a rejoint le réseau. Sur iPhone, gardez son <Glossaire terme="ipv4">adresse IPv4</Glossaire> sous les yeux pour l’étape suivante.

## 2. Ouvrir Fairest One sur le téléphone

### Avec Android {/* #préparer-android */}

Activez le <Glossaire terme="nfc">NFC</Glossaire> dans les réglages et ouvrez **Fairest One**. Le téléphone est prêt à lire le badge. Gardez la même installation de l’application pour récupérer vos photos.

### Avec l’iPhone {/* #relier-liphone-au-miroir */}

Gardez l’iPhone et le miroir sur le même <Glossaire terme="reseau-local">réseau local</Glossaire>. Le partage de connexion de l’iPhone convient. Autorisez l’accès au réseau local si iOS le demande.

| Où regarder | Que faire |
| --- | --- |
| Moniteur série | Repérez la ligne **Adresse du miroir**. Elle peut indiquer, par exemple, `172.20.10.8`. |
| Accueil de Fairest One | Dans **Adresse Wi-Fi du miroir**, recopiez **les chiffres et les points** affichés chez vous. L’application ajoute elle-même `http://`. |
| Même écran | Touchez **Utiliser cette adresse**. Le message **Adresse enregistrée sur cet iPhone** confirme la saisie. |

Si le moniteur affiche une nouvelle adresse après un redémarrage, enregistrez-la à nouveau dans l’application.

## 3. Vérifier la première photo

1. Ouvrez **Nouveau client**, saisissez votre e-mail et inscrivez le badge. Sur Android, présentez-le au dos du téléphone. Sur iPhone, présentez-le au lecteur du miroir lorsque l’application le demande.
2. Après la confirmation, retirez le badge. Mettez vos lunettes et présentez-le **au miroir**. Attendez la fin du compte à rebours et le voyant vert.
3. Ouvrez **Récupérer ma session** et relisez le badge comme à l’inscription. Touchez la miniature pour voir la photo en grand.

[Voir les schémas Android et iPhone et les étapes d’envoi par e-mail](./11-parcours-utilisateur.mdx).

## Si quelque chose bloque

| Ce que vous voyez | Ce que vous pouvez vérifier |
| --- | --- |
| Le miroir redemande le nom du partage | Vérifiez que le partage est actif, puis ressaisissez son nom et son mot de passe. |
| « Miroir Wi-Fi inaccessible » | Vérifiez l’autorisation de réseau local de l’iPhone. Comparez l’adresse enregistrée avec celle du moniteur, puis testez la connexion ci-dessous. |
| « Camera: activez OPI PSRAM dans Arduino. » | Dans l’IDE Arduino, sélectionnez **OPI PSRAM** et téléversez de nouveau le programme. Les réglages figurent dans la première installation. |
| La galerie est vide | Faites un nouvel essayage avec le badge inscrit. Le message `Photo upload: HTTP 200` dans le moniteur confirme que le service a reçu la photo. Relisez le même badge. |

<details>
<summary>Tester la connexion au miroir depuis un navigateur</summary>

Sur un appareil du même réseau, ouvrez `http://<IP-du-miroir>/mirror/status`. Remplacez `<IP-du-miroir>` par les chiffres et les points affichés dans le moniteur. La réponse attendue est `fairest-one-wifi-v1`.

</details>

## Première installation {/* #premiere-installation */}

<details>
<summary>Programmer une nouvelle carte ESP32-S3-CAM</summary>

1. Sur l’ordinateur, téléchargez et décompressez le [programme Arduino du miroir](./10-programme-arduino.md). Dans l’<Glossaire terme="ide-arduino">IDE Arduino</Glossaire>, ouvrez le <Glossaire terme="sketch">sketch</Glossaire> `fairest_one/fairest_one.ino`.
2. Installez le paquet de cartes **esp32 3.3.12** et les deux <Glossaire terme="bibliotheque">bibliothèques</Glossaire> **MFRC522 1.4.12** et **ArduinoJson 7.4.2**.
3. À côté du sketch, créez `config.h` à partir de `config.example.h` si le fichier local n’existe pas. Dans `MIRROR_SIGNING_KEY`, renseignez la <Glossaire terme="cle-de-signature">clé de signature</Glossaire> privée configurée côté serveur (au moins 32 caractères ASCII). Adaptez `RGB_COMMON_ANODE` et `BUZZER_ACTIVE` au voyant et au buzzer montés.
4. Branchez la carte en USB, sélectionnez son port et appliquez les réglages ci-dessous dans l’IDE.

| Réglage | Valeur du prototype |
| --- | --- |
| Carte | ESP32S3 Dev Module |
| Flash Size | 16 MB |
| PSRAM | OPI PSRAM |
| Partition Scheme | 16M Flash (2MB APP/12.5MB FATFS) |
| USB CDC On Boot (port USB-UART) | Disabled |

Cliquez sur **Téléverser** pour transférer le programme sur la carte. Les couleurs du voyant se succèdent au démarrage. Le moniteur série indique si la caméra a été détectée. [Passer à la connexion Wi-Fi](#1-connecter-le-miroir-au-wi-fi).

</details>

<details>
<summary>Installer Fairest One sur un téléphone depuis le projet</summary>

Utilisez les sources actuelles de l’application dans `mobile/` (<Glossaire terme="outils-mobiles">Expo</Glossaire>), y compris pour mettre à jour une ancienne version Android et obtenir la galerie de photos. Sur Android, conservez l’installation qui a inscrit le badge.

**Préparer le projet.** Depuis la racine du dépôt, utilisez la version de Node indiquée dans `mobile/.nvmrc` et exécutez ces commandes.

```sh
cd mobile
npm ci
test -f .env.local || cp .env.local.example .env.local
```

**Relier l’application au service en ligne.** Dans `.env.local`, renseignez l’adresse HTTPS de l’<Glossaire terme="api">API</Glossaire>. Voici celle configurée par défaut dans le programme du miroir.

```dotenv
EXPO_PUBLIC_API_URL=https://fairest-one-documentation.vercel.app/api/
```

Gardez la terminaison `/api/`. L’application ajoute `clients` à cette adresse. Le sketch utilise l’adresse complète terminée par `/api/clients`. Le service doit être configuré pour les badges et le stockage privé des photos. [Configuration du stockage des JPEG](https://github.com/SabSab93/Fairest-One/blob/729ce81535b8764b6d822d3c9ff4e82a79fad2f0/docs/supabase-mirror-photos.sql).

**Installer sur le téléphone.** Exécutez la commande correspondante depuis `mobile/`.

- **Android** — Préparez le SDK Android. Branchez le téléphone, activez le débogage USB et acceptez la connexion. Exécutez `npm run android -- --device --variant release`.
- **iPhone** — Utilisez un Mac équipé de Xcode. Branchez l’iPhone, autorisez l’ordinateur, activez le mode développeur et choisissez l’équipe de signature dans Xcode. Exécutez `npm run ios:device`.

La version installée embarque son code JavaScript. Ouvrez **Fairest One** sur le téléphone.

</details>

</div>
