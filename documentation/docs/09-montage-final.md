---
title: Montage et assemblage
sidebar_position: 10
hide_table_of_contents: true
description: Le miroir assemblé en photos, du premier montage au prototype final sur pieds.
---

import Tabs from '@theme/Tabs';
import TabItem from '@theme/TabItem';

# Montage et assemblage

## Prototype final

Nous avons monté les composants sur le cadre V2 et installé la surface réfléchissante. Les deux pieds emboîtés tiennent le miroir debout. La façade regroupe la caméra, le voyant, le buzzer et le repère où présenter le badge.

<div className="media-grid media-grid--two photos-montage">
  <figure>
    <a href="/img/montage/final-face.jpg"><img src="/img/montage/final-face.jpg" alt="Façade réfléchissante du miroir final, posée verticalement sur ses deux pieds noirs." width="1260" height="1680" /></a>
    <figcaption>Vue de face du miroir terminé.</figcaption>
  </figure>
  <figure>
    <a href="/img/montage/final-installation.jpg"><img src="/img/montage/final-installation.jpg" alt="Miroir assemblé sur une table, avec son câble d’alimentation qui remonte derrière le cadre." width="1260" height="1680" loading="lazy" /></a>
    <figcaption>Installation du prototype pour la démonstration.</figcaption>
  </figure>
  <figure>
    <a href="/img/montage/final-facade-technique.jpg"><img src="/img/montage/final-facade-technique.jpg" alt="Façade avant la pose de la surface réfléchissante, avec la LED en haut à gauche, le buzzer à droite, la caméra au centre et le repère du badge en bas." width="1260" height="1680" loading="lazy" /></a>
    <figcaption>Emplacement des composants avant la pose de la surface réfléchissante.</figcaption>
  </figure>
  <figure>
    <a href="/img/montage/final-profil.jpg"><img src="/img/montage/final-profil.jpg" alt="Vue de profil du miroir sur ses deux pieds, avec la carte et les fils de connexion à l’arrière du cadre." width="1260" height="1680" loading="lazy" /></a>
    <figcaption>Vue de profil du câblage et des supports du cadre.</figcaption>
  </figure>
</div>

[Démarrer le miroir et faire un premier essayage](./12-mise-en-route.md).

## À la réception des composants

Nous avions déjà imprimé le premier socle du miroir à partir des [dimensions relevées sur les fiches fournisseurs](./03-releves-dimensionnels.md). La première carte reçue, un ESP32-C6, n’avait pas le connecteur pour la caméra. Nous avons donc attendu l’ESP32-S3, visible sur les [photos des deux cartes](./02-bom.mdx#composants-recus). Une fois les composants en main, nous les avons remesurés. Les dimensions prévues pour les loger ne correspondaient pas à celles des pièces reçues. Nous avons quand même utilisé ce premier socle pour essayer le montage.

<Tabs defaultValue="v1" queryString="version">
<TabItem value="v1" label="V1">

## Faire tenir la carte, les fils et la caméra

Les broches de l’ESP32-S3 étaient trop fines et trop courtes pour y raccorder directement nos fils Dupont. Nous avons donc essayé une plaque d’essai sans soudure, aussi appelée *breadboard*. Sur la première photo ci-dessous, la plaque est encore entière. Nous l’avons ensuite coupée en deux et avons écarté les deux moitiés. Chaque rangée de broches de l’ESP32 repose ainsi sur une moitié de la plaque. Les fils restent accessibles sur les côtés et l’espace libre au centre accueille la caméra.

<div className="media-grid media-grid--two photos-montage">
  <figure>
    <a href="/img/montage/v1-avant-decoupe.jpg"><img src="/img/montage/v1-avant-decoupe.jpg" alt="Premier socle avec la plaque d’essai entière, les fils Dupont et le lecteur RC522 bleu." /></a>
    <figcaption>Premier essai de disposition, avant la découpe de la plaque.</figcaption>
  </figure>
  <figure>
    <a href="/img/montage/v1-apres-decoupe.jpg"><img src="/img/montage/v1-apres-decoupe.jpg" alt="ESP32 retourné à cheval sur les deux moitiés de la plaque, avec les fils répartis de part et d’autre." /></a>
    <figcaption>Fin du montage V1. L’écartement des deux moitiés laisse la place à la caméra sur le support.</figcaption>
  </figure>
</div>

Nous avons placé les composants sur le socle, puis utilisé un fer à souder pour agrandir les ouvertures du buzzer et de la lampe afin que chacun puisse entrer dans son logement.

### Retrouver les numéros des broches

Une fois la carte retournée sur son support, nous ne pouvions plus lire les numéros imprimés sur l’ESP32. Nous avons dessiné les deux rangées sur papier et reporté les numéros dans le sens du montage. Ce dessin nous a servi à retrouver la bonne broche au moment de brancher chaque fil.

[![Dessin de la carte retournée, avec les numéros manuscrits le long des deux rangées de broches.](/img/montage/v1-repere-broches.jpg)](/img/montage/v1-repere-broches.jpg)

Les raccordements de la LED, du buzzer et du lecteur RC522 sont détaillés dans [le programme Arduino de l’ESP32-S3-CAM](./10-programme-arduino.md).

</TabItem>
<TabItem value="v2" label="V2">

## Reprendre le socle à partir des pièces réelles

Pour la deuxième version, nous avons redimensionné les logements à partir des mesures prises directement sur les composants. Nous avons aussi ajouté deux pieds pour que le socle tienne debout. La vue intérieure montre les nouveaux emplacements. La vue de face montre comment les pieds portent la plaque.

<div className="media-grid media-grid--two photos-montage">
  <figure>
    <a href="/img/montage/v2-socle-et-pieds.jpg"><img src="/img/montage/v2-socle-et-pieds.jpg" alt="Intérieur du socle V2 posé à plat avec ses logements, ses ouvertures et les deux pieds à côté." /></a>
    <figcaption>Les pièces de la V2, avant la mise sur pieds.</figcaption>
  </figure>
  <figure>
    <a href="/img/montage/v2-sur-pieds.jpg"><img src="/img/montage/v2-sur-pieds.jpg" alt="Plaque noire du miroir V2 maintenue verticalement par un pied de chaque côté." /></a>
    <figcaption>Le socle V2 en position verticale sur ses deux supports.</figcaption>
  </figure>
</div>

### Montage des composants

Ce socle a servi au [montage du prototype final](#prototype-final).

</TabItem>
</Tabs>
