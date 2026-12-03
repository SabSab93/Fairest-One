---
id: reprendre-le-projet
title: Reprendre le projet de zéro
sidebar_position: 14
description: Préparer le matériel, créer la base Supabase, déployer l’API et installer le miroir et l’application.
---

# Reprendre Fairest One de zéro

Ce guide part d’un miroir à configurer et de vos propres projets **Supabase** et **Vercel**. Si vous avez déjà un miroir et un téléphone préparés, suivez directement la [mise en route de la démonstration](./12-mise-en-route.md).

## 1. Récupérer le dépôt et préparer le matériel

Créez un fork du dépôt sur votre compte GitHub pour pouvoir l’importer dans Vercel. Pour cloner votre fork, remplacez l’URL ci-dessous par celle de votre copie.

```bash
git clone https://github.com/SabSab93/Fairest-One.git
cd Fairest-One
```

| Prévoir | Détail |
| --- | --- |
| Miroir | ESP32-S3-CAM N16R8 avec caméra OV5640 et sa nappe, lecteur RC522, badge compatible, LED RGB, buzzer et fils. Consultez la [nomenclature](./02-bom.mdx) et les [branchements de la carte S3](./10-programme-arduino.md#raccordements-sur-la-carte-s3). |
| Alimentation et réseau | Câble USB de données pour programmer la carte, chargeur USB 5 V pour l’alimenter ensuite, réseau Wi-Fi avec accès à Internet. |
| Ordinateur et téléphone | Arduino IDE et Git. Pour l’app, suivez la version de Node indiquée dans `mobile/.nvmrc`. Prévoyez un Android avec NFC et Android Studio, ou un iPhone et un Mac avec Xcode. |
| Comptes | Un projet Supabase vide et un projet Vercel relié à votre copie du dépôt. |

Pour fabriquer le cadre, partez des [relevés dimensionnels](./03-releves-dimensionnels.md), des [cotes des pièces V2](./06-pieces-3d.md) et des [photos de montage](./09-montage-final.md#prototype-final). Le modèle Fusion 360 et les exports d’impression sont à récupérer auprès de l’équipe pour reproduire exactement la V2.

## 2. Initialiser Supabase

Dans le **SQL Editor** d’un nouveau projet Supabase, ouvrez successivement les fichiers suivants du dossier `docs/` de votre copie du dépôt. Copiez le contenu d’un fichier, exécutez-le et vérifiez le résultat avant de passer au suivant.

| Ordre | Fichier | Ce qu’il prépare |
| --- | --- | --- |
| 1 | `supabase-schema.sql` | Tables des clients, sessions, photos et journaux. |
| 2 | `supabase-production.sql` | Droits d’accès des tables pour l’API serveur. |
| 3 | `supabase-nfc.sql` | Demandes temporaires et opérations de lecture du badge par le miroir. |
| 4 | `supabase-phone-nfc.sql` | Inscription et récupération par le NFC du téléphone Android. |
| 5 | `supabase-mirror-photos.sql` | Enregistrement des JPEG et création du compartiment privé `mirror-photos`. |

Vérifiez que **Storage → mirror-photos** est présent et privé. Relevez l’URL du projet Supabase et une clé serveur secrète (`sb_secret_…`) pour l’étape Vercel. [Ouvrir les scripts SQL dans le dépôt](https://github.com/SabSab93/Fairest-One/tree/main/docs) · [Retrouver les clés dans Supabase](https://supabase.com/docs/guides/getting-started/api-keys).

## 3. Déployer l’API sur Vercel

1. Importez votre copie GitHub dans Vercel. Sélectionnez **la racine du dépôt** pour le projet qui sert l’API. Elle contient `api/clients.mjs` et le `vercel.json` de l’application.
2. Pour utiliser la configuration du dépôt, gardez la commande `npm run build` et le répertoire de sortie `build/web` définis dans ce `vercel.json`.
3. Renseignez les variables suivantes dans les paramètres du projet Vercel pour l’environnement que vous allez déployer. Le fichier `.env.example` à la racine sert de mémo.

| Variable Vercel | Valeur à renseigner |
| --- | --- |
| `SUPABASE_URL` | URL de votre projet, par exemple `https://VOTRE-PROJET.supabase.co`. |
| `SUPABASE_SECRET_KEY` | Clé serveur secrète de ce projet Supabase, conservée dans Vercel. |
| `MIRROR_DEVICE_ID` | Identifiant choisi pour ce miroir, par exemple `fairest-one-s3-01`. La valeur `native-ios` est réservée. |
| `MIRROR_SIGNING_KEY` | Au moins 32 caractères ASCII aléatoires. Vous pouvez générer une valeur de 64 caractères avec `openssl rand -hex 32`. Copiez exactement la même valeur dans le `config.h` local du miroir. |
| `ADMIN_PASSWORD` | Mot de passe choisi pour ouvrir l’Administration dans l’app. |

Déployez ou redéployez après avoir enregistré ces valeurs. Utilisez l’URL HTTPS de production de votre projet Vercel de test, joignable par le miroir et le téléphone. Pour un premier contrôle, ouvrez `https://VOTRE-DOMAINE.vercel.app/api/clients` dans un navigateur. La réponse JSON **« Accès administrateur refusé. » (401)** indique que la route répond. Le premier essayage vérifiera la connexion à Supabase. [Variables d’environnement Vercel](https://vercel.com/docs/environment-variables).

Pour héberger aussi Docusaurus, créez un projet Vercel distinct avec `documentation` comme répertoire racine. Activez l’inclusion des fichiers situés en dehors de ce répertoire si nécessaire, car la page Arduino affiche le code du dossier `firmware/`. [Réglage des fichiers partagés sur Vercel](https://vercel.com/docs/monorepos/monorepo-faq).

## 4. Configurer le firmware {/* #configurer-le-firmware */}

Le dossier `firmware/fairest_one/` contient les mêmes fichiers que le [ZIP Arduino](/arduino/fairest_one-s3.zip). Copiez `config.example.h` sous le nom **`config.h`**, à côté de `fairest_one.ino` et `camera_s3.h`.

| Où renseigner la valeur | Exemple ou valeur attendue |
| --- | --- |
| `config.h`, `MIRROR_SIGNING_KEY` | La même clé privée que sur Vercel. Remplacez entièrement le texte d’exemple. |
| `config.h`, nouvelle ligne `MIRROR_API_URL` | `https://VOTRE-DOMAINE.vercel.app/api/clients`. Le firmware utilise cette ligne pour joindre votre API. |
| `config.h`, `RGB_COMMON_ANODE` | `false` pour une LED à cathode commune, `true` pour une LED à anode commune. |
| `config.h`, `BUZZER_ACTIVE` | `true` pour un buzzer actif, `false` pour un buzzer passif. |

Ajoutez la ligne suivante dans `config.h` en remplaçant le domaine par celui de votre déploiement.

```cpp
#define MIRROR_API_URL "https://VOTRE-DOMAINE.vercel.app/api/clients"
```

Gardez `config.h` sur votre ordinateur. Le modèle public reste dans `config.example.h`. Suivez les [réglages Arduino IDE et le téléversement](./12-mise-en-route.md#programmer-la-carte), puis [connectez le miroir à votre propre partage Wi-Fi](./12-mise-en-route.md#1-connecter-le-miroir-au-wi-fi). Ayez sous la main le nom exact du réseau, son mot de passe et l’adresse du miroir affichée après la connexion.

## 5. Installer l’application {/* #installer-app */}

Depuis la racine du dépôt, ouvrez le dossier `mobile`. Avec la version de Node indiquée dans `mobile/.nvmrc`, installez les dépendances et préparez le fichier local de configuration Expo.

```bash
cd mobile
npm ci
cp .env.local.example .env.local
```

Dans `mobile/.env.local`, remplacez l’adresse d’exemple par **votre URL publique terminée par `/api/`**. Expo ajoute le chemin `clients` aux requêtes de l’application.

```dotenv
EXPO_PUBLIC_API_URL=https://VOTRE-DOMAINE.vercel.app/api/
```

Installez la version native sur un téléphone physique en suivant [les étapes iPhone ou Android](./12-mise-en-route.md#installer-lapplication). Si vous changez l’URL après une compilation en mode Release, reconstruisez et réinstallez l’app pour prendre en compte la nouvelle adresse.

## 6. Vérifier un essayage complet

1. Connectez le miroir à Internet. Sur iPhone, le téléphone et le miroir doivent pouvoir communiquer sur le même réseau. Recopiez l’adresse affichée par le miroir dans l’app et autorisez le **Réseau local** à l’invite. Sur Android, activez le NFC.
2. Dans **Nouveau client**, inscrivez un badge avec une adresse de test. L’iPhone demande la lecture au miroir. L’Android lit le badge au dos du téléphone.
3. Présentez le badge inscrit au miroir. Le premier bip déclenche la prise de vue. Le voyant vert confirme l’enregistrement.
4. Ouvrez **Récupérer ma session** et relisez le même badge selon le parcours de votre téléphone. Sur Android, utilisez le téléphone et l’installation de l’app qui ont inscrit le badge. Vérifiez que le JPEG apparaît dans la galerie.
5. Pour tester l’envoi, configurez la messagerie sur le téléphone. Sélectionnez une photo, touchez **Envoyer par e-mail** et vérifiez la pièce jointe dans le message préparé.

[Suivre les étapes en images](./11-parcours-utilisateur.mdx) · [Résoudre un blocage](./12-mise-en-route.md#depannage).
