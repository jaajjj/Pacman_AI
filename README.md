<h1 align="center">👻 Pacman AI — Neon Edition</h1>

<p align="center">
  <img src="docs/media/pacman_1_gameplay.gif" width="520" alt="Gameplay Pacman AI" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Unreal_Engine_5-0E1128?style=for-the-badge&logo=unrealengine&logoColor=white" alt="Unreal Engine 5" />
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Behavior_Trees-FF2BD6?style=for-the-badge" alt="Behavior Trees" />
  <img src="https://img.shields.io/badge/itch.io-Bientôt-FA5C5C?style=for-the-badge&logo=itchdotio&logoColor=white" alt="itch.io" />
</p>

<p align="center">
  <em>Le Pac-Man original revisité dans un style néon rétro, avec la vraie personnalité de chaque fantôme recréée en IA.</em>
</p>

---

## Contexte du Projet

**Pacman AI** est un projet réalisé sous **Unreal Engine 5** en **C++** dans le cadre d'un cours d'intelligence artificielle pour le jeu vidéo à l'**UQAC**.

🎯 **Objectif du projet :** recréer fidèlement les **IA des quatre fantômes** de Pac-Man à l'aide des outils d'IA d'Unreal (*Behavior Trees*, *Blackboards*, *NavMesh*).

✨ **Point perso :** donner au jeu une identité visuelle **néon & rétro**, avec des murs lumineux, une ambiance arcade et des effets de portail.

---

## Le Concept

Vous incarnez Pac-Man dans un labyrinthe néon. Mangez toutes les pac-gommes pour gagner, sans vous faire attraper par les quatre fantômes.
Une **super pac-gomme** inverse les rôles : les fantômes prennent la fuite et c'est à vous de les chasser !

Chaque fantôme a **sa propre façon de vous traquer**, comme dans le jeu original de 1980 :

| Fantôme | Personnalité | Comportement en chasse |
|:---:|:---:|---|
| 🔴 **Blinky** | Le traqueur | Vise directement la position de Pac-Man. |
| 🩷 **Pinky** | L'embuscade | Vise **4 cases devant** Pac-Man pour lui couper la route. |
| 🔵 **Inky** | L'imprévisible | Calcule un point à partir de Pac-Man **et de la position de Blinky** pour le prendre en tenaille. |
| 🟠 **Clyde** | Le timide | Fonce sur Pac-Man de loin, mais **repart vers son coin** dès qu'il s'approche trop. |

---

## Fonctionnalités Principales

- 🧠 **4 IA distinctes** : chaque fantôme calcule sa propre cible, comme dans l'arcade d'origine.
- 🔄 **Cycle Chasse / Dispersion** : les fantômes alternent entre la traque de Pac-Man (20 s) et un retour vers leur coin du labyrinthe (7 s).
- 😱 **Mode Fuite** : après une super pac-gomme, les fantômes changent d'apparence, ralentissent et fuient au hasard.
- 💀 **Mort & Retour à la maison** : un fantôme mangé repart à toute vitesse vers sa base avant de reprendre la chasse.
- 🍒 **Fruits bonus** : un fruit aléatoire apparaît après un certain nombre de pac-gommes mangées, pour un bonus de points.
- 🌀 **Tunnels** : les portails sur les côtés téléportent d'un bord à l'autre du labyrinthe.
- ❤️ **Vies, score, victoire & défaite** : HUD complet, menus et ralenti de fin de partie.
- 🎵 **Ambiance sonore arcade** : musique de menu, musique de jeu et effets sonores.

---

## Aperçu

<p align="center">
  <img src="docs/media/pacman_2_fantomes.gif" width="520" alt="Les fantômes traquent Pac-Man" />
  <br>
  <i>Les quatre fantômes, chacun avec sa propre stratégie de traque</i>
</p>

---

## Côté Technique

```
Phantom_IAController ──► Behavior Tree (BT_Phantom) + Blackboard (BB_Phantom)
        │
        ├── BTService_UpdatePlayerPosition  → met à jour la cible selon le type de fantôme
        ├── BTTask_FindDispertionPoint      → coin de dispersion
        ├── BTTask_FindFrightenPosition     → point aléatoire en mode fuite
        ├── BTTask_FindRespawnPoint         → retour à la maison après la mort
        └── BTTask_SetAliveMode             → repasse le fantôme en mode chasse
```

- **États des fantômes** : `Chasse`, `Fuite`, `Dispersion`, `Mort`, partagés entre le C++ et le Blackboard.
- **Ciblage** : `APhantom::GetChaseTarget()` calcule la cible propre à chaque fantôme, puis la projette sur le **NavMesh**.
- **GameMode** : gère les vies, le score, les minuteurs Chasse/Dispersion, le mode Fuite, les fruits et la musique.

---

## Stack Technique

- **Moteur :** Unreal Engine 5
- **Langage :** C++ & Blueprints
- **IA :** Behavior Trees, Blackboards, NavMesh
- **Versioning :** Git + Git LFS

---

## Jouer

🎮 Lien itch.io : *bientôt disponible*
