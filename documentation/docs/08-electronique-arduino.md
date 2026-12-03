---
title: Électronique et Arduino
sidebar_position: 9
description: Les composants et les connexions du miroir final.
---

# Électronique et Arduino

Le prototype final repose sur un **ESP32-S3-CAM**. Cette carte pilote le lecteur de badges **RC522**, la **LED RGB**, le **buzzer** et la **caméra**. Elle utilise le Wi-Fi pour vérifier le badge auprès de l’API et transmettre la photo.

## Du badge à la galerie

1. Le RC522 lit le badge et l’ESP32 demande à l’API s’il est inscrit.
2. La LED et le buzzer signalent l’essayage. La caméra prend un JPEG dès le premier bip.
3. Le miroir envoie le JPEG au service en ligne. Fairest One l’affiche dans la galerie de la session lorsque le badge est relu.

Avec l’iPhone, l’application demande au miroir de lire le badge pour l’inscription et la récupération. Avec Android, ces deux opérations utilisent le NFC du téléphone. La prise de vue se déclenche au miroir dans les deux cas.

- [Voir l’électronique montée dans le prototype final](./09-montage-final.md#prototype-final).
- [Consulter les broches, les réglages et le programme Arduino](./10-programme-arduino.md).
- [Configurer le Wi-Fi et lancer l’essayage](./12-mise-en-route.md).

## Premier essai avec l’ESP32-C6

Le premier prototype utilisait un ESP32-C6 et une liaison Bluetooth avec l’application. Cette carte nous a servi à explorer la lecture des badges. Nous sommes passées à l’ESP32-S3-CAM pour intégrer la caméra et mettre en place le parcours Wi-Fi du prototype final. [Voir les composants reçus](./02-bom.mdx#composants-recus).
