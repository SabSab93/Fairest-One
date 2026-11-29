---
title: Esquisses papier
sidebar_position: 5
description: Premières recherches dessinées à la main.
---

# Premières esquisses à la main

Ces esquisses traduisent l'idée initiale du miroir et la première organisation envisagée pour ses composants. Les échanges de l'équipe ont rapidement convergé vers cette proposition, qui pourra encore évoluer pendant la modélisation et l'impression 3D.

## Lecture des esquisses

### Idée initiale

![Première esquisse extérieure du miroir connecté](/img/esquisse/01-idee-miroir-connecte.jpg)

Cette première vue présente la forme générale du miroir, son cadre et la sortie des différents éléments.

### Disposition des composants

![Esquisse de la disposition de la caméra, du lecteur RFID et de la LED](/img/esquisse/02-disposition-composants.jpg)

La caméra et la carte ESP32 sont placées au centre du miroir. Le lecteur RFID-RC522 est positionné en partie basse pour faciliter la présentation de la carte NFC. Le buzzer doit traverser le cadre afin de rester audible, sans ajouter de sortie sonore séparée.

#### Essai sur papier à taille réelle {/* #gabarit-papier */}

Une fois les composants reçus, nous les avons posés sur une feuille où nous avions tracé le contour du prototype. Ce gabarit nous permettait de déplacer les pièces et de voir la place que chacune occupait avant de les installer sur le socle.

[![Sur le contour tracé au crayon, la plaque d’essai porte la LED et le buzzer en haut. L’ESP32 et la caméra occupent la zone centrale, et le lecteur RC522 se trouve en bas.](/img/esquisse/04-gabarit-composants.jpg)](/img/esquisse/04-gabarit-composants.jpg)

Sur la photo, nous essayons encore de placer le buzzer sur la plaque d’essai. Pour le [montage de la V1](/construction/montage-final?version=v1), nous avons retiré le buzzer de cette plaque afin d’y installer l’ESP32 avec la caméra.

### Structure en deux couches

![Esquisse en coupe du cadre et du support intérieur](/img/esquisse/03-structure-deux-couches.jpg)

Après échange avec notre professeur, la structure initialement prévue en une seule pièce a été divisée en deux éléments : un cadre extérieur, puis un support intérieur comportant les logements des composants. Cette séparation évite de laisser les éléments sans maintien dans la profondeur du cadre.

## Décisions retenues

- centrer la caméra et la carte ESP32 ;
- placer le lecteur NFC en bas du miroir ;
- faire ressortir le buzzer dans le cadre ;
- modéliser séparément le cadre et le support des composants.
