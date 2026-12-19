# Pacman AI

Projet de cours à l'UQAC (2026) : un Pac-Man sous Unreal Engine 5 en C++, où les quatre fantômes ont chacun leur IA.

<img src="docs/media/pacman_1_gameplay.gif" width="560" alt="Pacman AI en jeu" />

Le but du TP était de coder le comportement des fantômes avec les outils d'Unreal (Behavior Trees, Blackboards et NavMesh) pour qu'ils chassent comme dans la borne d'arcade. De mon côté, j'ai ajouté un style néon avec des murs lumineux, des portails animés et des sons d'arcade.

On mange toutes les pac-gommes sans se faire attraper, et une super pac-gomme fait fuir les fantômes pendant quelques secondes.

## Les fantômes

| Fantôme | Comment il vise Pac-Man |
|---|---|
| Blinky (rouge) | Il va droit sur lui. |
| Pinky (rose) | Il vise quatre cases devant lui pour lui couper la route. |
| Inky (cyan) | Il prend un point devant Pac-Man et le symétrise par rapport à Blinky, ce qui les met en tenaille. |
| Clyde (orange) | Il fonce sur lui de loin, puis repart dans son coin quand il est trop près. |

Ils alternent entre 20 s de chasse et 7 s de dispersion, où chacun retourne dans son coin. Un fantôme mangé rentre à sa base avant de repartir.

<img src="docs/media/pacman_2_fantomes.gif" width="560" alt="Les fantômes en chasse" />

Il y a aussi les fruits bonus, les tunnels sur les côtés, trois vies, le score et un ralenti quand on meurt. On se déplace en ZQSD.

Le build Windows est sur itch.io : https://imas-01.itch.io/pacman-ai
