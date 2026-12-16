<div align="center">

<img src="docs/media/pacman_1_gameplay.gif" width="560" alt="Pacman AI en jeu" />

# Pacman AI

**Le Pac-Man de 1980, ses quatre fantômes et leur vraie personnalité, dans un labyrinthe néon.**

<img src="https://img.shields.io/badge/Unreal_Engine-5.8-2121FF?style=flat-square&logo=unrealengine&logoColor=white" alt="Unreal Engine 5.8" />
<img src="https://img.shields.io/badge/C++-2121FF?style=flat-square&logo=cplusplus&logoColor=white" alt="C++" />
<img src="https://img.shields.io/badge/Behavior_Trees-2121FF?style=flat-square" alt="Behavior Trees" />
<img src="https://img.shields.io/badge/UQAC-2026-FFB8FF?style=flat-square" alt="UQAC 2026" />

[Le projet](#le-projet) &nbsp;|&nbsp; [Les fantômes](#les-fantômes) &nbsp;|&nbsp; [Aperçu](#aperçu) &nbsp;|&nbsp; [Sous le capot](#sous-le-capot) &nbsp;|&nbsp; [Jouer](#jouer)

</div>

<br>

## Le projet

<table>
<tr>
<td width="50%" valign="top">

**Objectif**

Recréer les IA des fantômes de Pac-Man avec les outils d'Unreal : Behavior Trees, Blackboards et NavMesh. Chaque fantôme devait se comporter comme dans la borne d'arcade d'origine.

</td>
<td width="50%" valign="top">

**Ma touche**

Un style néon et rétro : murs lumineux, sol sombre, portails animés et une ambiance sonore d'arcade, pour garder l'esprit de la borne avec un rendu plus moderne.

</td>
</tr>
</table>

Le jeu reprend les règles qu'on connaît tous : manger toutes les pac-gommes sans se faire attraper. Une super pac-gomme retourne la situation pendant quelques secondes, et ce sont les fantômes qui fuient.

## Les fantômes

Ce qui rend Pac-Man intéressant, c'est que les quatre fantômes ne chassent pas de la même façon. Ensemble, ils finissent par vous encercler.

| | Fantôme | Stratégie |
|:-:|---|---|
| <img src="https://img.shields.io/badge/%20-FF0000?style=flat-square" alt="rouge" /> | **Blinky** | Vise directement Pac-Man. C'est le plus insistant. |
| <img src="https://img.shields.io/badge/%20-FFB8FF?style=flat-square" alt="rose" /> | **Pinky** | Vise quatre cases devant Pac-Man pour lui couper la route. |
| <img src="https://img.shields.io/badge/%20-00FFFF?style=flat-square" alt="cyan" /> | **Inky** | Prend un point devant Pac-Man et le symétrise par rapport à Blinky : les deux le prennent en tenaille. |
| <img src="https://img.shields.io/badge/%20-FFB852?style=flat-square" alt="orange" /> | **Clyde** | Fonce sur Pac-Man de loin, puis retourne dans son coin dès qu'il s'en approche. |

Les fantômes alternent entre deux phases : **Chasse** (20 s) puis **Dispersion** (7 s), où chacun repart vers son coin du labyrinthe. Un fantôme mangé rentre à sa base à toute vitesse avant de reprendre la chasse.

## Aperçu

<div align="center">
<img src="docs/media/pacman_2_fantomes.gif" width="560" alt="Les fantômes en chasse" />
<br>
<sub>Les quatre fantômes en chasse, chacun avec sa trajectoire.</sub>
</div>

<br>

Dans le jeu, on retrouve aussi :

- des fruits bonus qui apparaissent en cours de partie et disparaissent au bout de quelques secondes,
- les tunnels sur les côtés, qui téléportent d'un bord à l'autre,
- trois vies, le score, les écrans de victoire et de défaite, et un ralenti au moment de la mort.

## Sous le capot

<details>
<summary><b>Architecture de l'IA</b></summary>
<br>

```
Phantom_IAController
 └─ BT_Phantom (Behavior Tree)  +  BB_Phantom (Blackboard)
     ├─ BTService_UpdatePlayerPosition   cible de chasse selon le fantôme
     ├─ BTTask_FindDispertionPoint       coin de dispersion
     ├─ BTTask_FindFrightenPosition      point aléatoire en mode fuite
     ├─ BTTask_FindRespawnPoint          retour à la base après la mort
     └─ BTTask_SetAliveMode              repasse le fantôme en chasse
```

- Quatre états partagés entre le C++ et le Blackboard : `Chasse`, `Fuite`, `Dispersion`, `Mort`.
- `APhantom::GetChaseTarget()` calcule la cible propre à chaque fantôme, puis la projette sur le NavMesh pour qu'elle soit toujours atteignable.
- Le GameMode gère les vies, le score, les minuteurs Chasse / Dispersion, le mode Fuite, les fruits et la musique.

</details>

<details>
<summary><b>Stack technique</b></summary>
<br>

Unreal Engine 5.8 | C++ et Blueprints | Behavior Trees, Blackboards, NavMesh | UMG | Git LFS

</details>

## Jouer

Le jeu sera bientôt disponible sur itch.io.

<br>

<div align="center">
<sub>Sami Hajadi | UQAC 2026</sub>
</div>
