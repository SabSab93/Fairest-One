---
title: Impression 3D
sidebar_position: 8
hide_table_of_contents: true
description: Impression du premier socle, corrections après le montage et fabrication du socle V2 avec ses deux pieds.
---

import Tabs from '@theme/Tabs';
import TabItem from '@theme/TabItem';

# Impression 3D

La première impression nous a permis d’essayer les [composants du miroir](./02-bom.mdx) sur le socle. Pour la deuxième, nous avons corrigé leurs logements et remplacé le socle large par deux pieds qui s’emboîtent à l’arrière du cadre.

## Comparer les deux impressions

Valérie a préparé les deux impressions dans **Ultimaker Cura**. Ce logiciel découpe le modèle en couches et estime la durée d’impression à partir de l’imprimante et des réglages choisis. D’après Valérie, ces estimations étaient proches des durées réelles.

| Paramètre | V1 (FACE B) | V2 (cadre et pieds) |
|---|---|---|
| Imprimante (profil Cura) | Creality Ender-3 / Ender-3 V2 | Creality Ender-3 / Ender-3 V2 |
| Matière | Filament PLA | Filament PLA |
| Logiciel de tranchage | Ultimaker Cura | Ultimaker Cura |
| Hauteur de couche | 0,20 mm | 0,20 mm |
| Remplissage intérieur | **20 %** | **10 %** |
| Supports d’impression | Aucun | Aucun |
| Durée estimée par Cura | **10 h 40 min** | **11 h 42 min** |
| Dimensions du miroir | 120 × 160 × 20 mm | 120 × 160 × 10 mm |
| Maintien du miroir | Cadre inséré dans un socle large | Deux pieds arrière emboîtables |
| Impression des pieds | Sans objet | Deux pièces séparées, imprimées en même temps que le cadre |

<Tabs defaultValue="v1" queryString="version">
<TabItem value="v1" label="V1">

## Le premier socle

Nous avons conçu le premier socle à partir des dimensions disponibles avant la réception de tous les composants. Le cadre devait s’insérer dans une base large, qui demandait davantage de filament.

### Préparation dans Cura

[![Dans Cura, la pièce FACE B occupe le centre du plateau. Le remplissage est réglé à 20 % et la durée estimée est de 10 h 40 min.](/img/impression-3d/cura-v1-face-b.png)](/img/impression-3d/cura-v1-face-b.png)

### Pièces imprimées

<figure className="photos-montage margin-horiz--none text--center">
  <a href="/img/montage/v1-avant-decoupe.jpg"><img src="/img/montage/v1-avant-decoupe.jpg" alt="Premier socle imprimé avec le lecteur de carte, les fils et la plaque d’essai encore entière." /></a>
  <figcaption>Premier essai de disposition des composants sur le socle V1 après impression.</figcaption>
</figure>

### Complications rencontrées

La conception du premier socle nous a pris environ douze heures. Il fallait ensuite attendre l’impression pour pouvoir y placer les composants. Lors du premier essai de montage, nous avons constaté que les logements n’étaient pas aux bonnes dimensions. Nous avons donc dû reprendre le modèle à partir des mesures des pièces reçues, puis réimprimer le socle.

[Voir le montage du premier socle](/construction/montage-final?version=v1).

</TabItem>
<TabItem value="v2" label="V2">

## Le socle corrigé et ses deux pieds

Nous avons remesuré les composants pour corriger leurs logements. Pour utiliser moins de filament et faciliter l’assemblage, nous avons dessiné deux pieds indépendants qui s’emboîtent à l’arrière du miroir.

### Préparation dans Cura

[![Dans Cura, le cadre et les deux pieds sont disposés côte à côte sur le même plateau. Le remplissage est réglé à 10 % et la durée estimée est de 11 h 42 min.](/img/impression-3d/cura-v2-cadre-et-pieds.png)](/img/impression-3d/cura-v2-cadre-et-pieds.png)

Valérie a imprimé les trois pièces en une seule fois. On distingue sur le plateau les deux pieds séparés du cadre, prêts à être emboîtés après l’impression.

### Pièces imprimées

<div className="media-grid media-grid--two photos-montage">
  <figure>
    <a href="/img/montage/v2-socle-et-pieds.jpg"><img src="/img/montage/v2-socle-et-pieds.jpg" alt="Vue intérieure du socle V2 posé à plat avec ses deux pieds à côté." /></a>
    <figcaption>Les trois pièces de la V2 avant assemblage.</figcaption>
  </figure>
  <figure>
    <a href="/img/montage/v2-sur-pieds.jpg"><img src="/img/montage/v2-sur-pieds.jpg" alt="Plaque noire du miroir V2 maintenue verticalement par un pied de chaque côté." /></a>
    <figcaption>Le socle V2 en position verticale sur ses deux supports.</figcaption>
  </figure>
</div>

### Ce qui était intéressant

Valérie a pris beaucoup de plaisir à concevoir le socle. Pour la V2, elle a pu reprendre son premier modèle et corriger rapidement les logements à partir des nouvelles mesures. Cette deuxième version a donc été plus simple à préparer.

[Voir le socle monté sur ses pieds](/construction/montage-final?version=v2).

</TabItem>
</Tabs>
