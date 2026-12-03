# Documentation Fairest One

Journal de conception et de fabrication du prototype Fairest One, construit avec Docusaurus.

## Installation

```sh
npm install
```

## Développement

```sh
npm start
```

Le site est servi à la racine, sous `/`.

## Vérifications

```sh
npm run typecheck
npm run build
```

## Ajouter des médias

Placer les photographies et captures dans `static/img/`, puis remplacer les blocs d'attente dans les pages de `docs/`.

Ne documenter que les étapes, mesures et difficultés réellement rencontrées pendant la fabrication.

## Programme Arduino

La page « Programme Arduino du miroir Wi-Fi » importe les trois fichiers publics de `../firmware/fairest_one/`. Si Docusaurus est construit depuis le répertoire `documentation` sur Vercel, autoriser l’inclusion des sources situées en dehors de ce répertoire.

Après une modification du firmware public, actualiser l’archive depuis la racine du dépôt. La liste de fichiers garde le `config.h` local hors de l’archive.

```bash
cd firmware
zip -FS ../documentation/static/arduino/fairest_one-s3.zip \
  fairest_one/fairest_one.ino fairest_one/camera_s3.h fairest_one/config.example.h
```
