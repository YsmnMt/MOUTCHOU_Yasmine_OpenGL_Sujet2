# Simulateur de vol en 3D (OpenGL, sujet 2)

![Démonstration du simulateur](images/demo3D_leger.gif)

> Projet noté du cours d'OpenGL de M. Florent Geniet, M2 TSI, Géodata Paris, décembre 2026.
> Réalisé par MOUTCHOU Yasmine.

## Présentation

Il s'agit d'un simulateur de vol d'avion en 3D. L'utilisateur peut piloter un avion de ligne au-dessus d'une carte du monde de la NASA, éclairée par un soleil qui tourne autour de la carte.  

## Commandes
 
| Touche | Action |
| --- | --- |
| `Z` ou `↑` | Accélérer |
| `S` ou `↓` | Ralentir |
| `Q` ou `←` | Tourner à gauche |
| `D` ou `→` | Tourner à droite |
| `Espace` | Monter |
| `Shift` | Descendre |
| `Échap` | Quitter |

---

![Panneau des réglages de la scène](images/panneau_reglages.png)

Le panneau **Réglages** (en haut à gauche) permet de changer la couleur de l'avion, la puissance du soleil et l'heure, ou de laisser le temps défiler tout seul. Il affiche aussi les infos de vol : vitesse, altitude, latitude, longitude et nombre de crashs.
 
## Ce que demande le sujet
 
- Un sol carré texturé (1000 unités de côté) avec une carte du monde
- Un avion importé depuis un fichier OBJ, texturé et placé au centre de la carte
- Une lumière ponctuelle (le soleil) qui tourne autour de la carte, à 2000 unités
- Une caméra placée derrière et au-dessus de l'avion, qui le suit
- Le contrôle de l'avion au clavier, avec une vitesse minimale et un angle vertical minimal et maximal
- **Bonus** : une interface ImGui pour modifier la couleur de l'avion, la puissance de la lumière et le moment de la journée
 
## Ajouts personnels
 
| Ajout | En bref |
| --- | --- |
| Roulis | L'avion penche ses ailes dans les virages |
| Couleur du ciel qui change suivant l'heure | Aube orangée, jour bleu, crépuscule, nuit au clair de lune |
| Villes allumées la nuit | Carte NASA Black Marble 2016 |
| Brouillard au loin | L'horizon se fond dans la couleur du ciel (perspective atmosphérique) |
| Infos de vol | Vitesse, altitude, latitude et longitude en direct |
| Crash et plafond | Retour au départ en touchant le sol, altitude limitée à 200 |
| Monde qui boucle | Similaire à la réalité sur Terre (voir ci-dessous) |
 
### Quelques choix géographiques
 
- **Départ vers le nord** : l'avion part du centre de la carte (latitude 0°, longitude 0°) et suit le méridien de Greenwich, qui traverse la France.
- **Coucher du soleil à 18 h** : c'est réaliste au centre de la carte, situé sur l'équateur, où les jours durent 12 heures toute l'année.
- **Latitude et longitude** : la carte NASA est en plate carrée, donc la position sur la carte est directement proportionnelle aux coordonnées.
- **Passage des pôles** : sur une plate carrée, le pôle est étiré sur tout le bord de la carte. En le traversant, l'avion ressort 180° de longitude plus loin, en repartant dans l'autre sens. D'est en ouest, la longitude 180° E rejoint simplement 180° O.
 
### Limites connues
 
- La carte (qui est deux fois plus large que haute) est posée sur un carré, donc les continents paraissent étirés du nord au sud.
- La scène n'a pas d'échelle réelle : la vitesse et l'altitude sont ainsi affichées sans unité.
- Au bord de la carte, l'écran devient bleu (c'est-à-dire qu'il prend la couleur du ciel) quelques secondes avant le passage de l'autre côté.
 
## Compilation
 
Le chemin du projet est détecté automatiquement par CMake : aucune ligne à modifier.
 
**Ubuntu**
```bash
sudo apt install build-essential cmake libglfw3-dev libglew-dev libglm-dev
```
 
**macOS** (avec [Homebrew](https://brew.sh))
```bash
brew install cmake glfw glew glm
```
 
**Puis**, ouvrir `CMakeLists.txt` dans Qt Creator et lancer, ou en ligne de commande :
```bash
cmake -S . -B build
cmake --build build
./build/tp1
```
 
## Structure du projet
 
```
src/        code C++ (classes Avion, AvionControls, UserInterface, etc.) et ImGui
shaders/    vertex shader et fragment shader
obj/        modèle 3D de l'avion
textures/   cartes NASA (jour et nuit) et texture de l'avion
images/     GIF et capture d'écran utilisés dans ce README
```
 
## Crédits
 
- **Base du projet** : code du TP OpenGL de M. Florent Geniet (https://gitlab.com/fgeniet/opengl_tp, versions corrigées, de la V1 à la V9), nettoyé (lignes vides et code commenté retirés)
- **Carte du jour** : NASA Earth Observatory, *Blue Marble Next Generation* avec relief terrestre et sous-marin, juillet (https://visibleearth.nasa.gov/images/73751/july-blue-marble-next-generation-w-topography-and-bathymetry)
- **Carte de nuit** : NASA Earth Observatory, *Black Marble 2016* (https://visibleearth.nasa.gov/images/144898/earth-at-night-black-marble-2016-color-maps)
- **Modèle 3D** : « Jet airplane » (https://opengameart.org/content/jet-airplane) de weirdybeardyman (licence CC0), coordonnées de texture des moteurs corrigées dans Blender
- **Bibliothèques** : GLFW, GLEW, GLM, Dear ImGui, stb_image
 
## Usage de l'IA
 
**Niveau 2 de la charte IA de Géodata Paris (usage libre et documenté).**
 
J'ai réalisé ce simulateur étape par étape. J'ai choisi les fonctionnalités (avion de ligne, départ vers le nord, cycle jour/nuit, villes la nuit, passage des pôles, etc.), récupéré et préparé les données (cartes NASA de jour et de nuit, modèle 3D corrigé dans Blender), récupéré et nettoyé le code de base du TP, testé et commenté chaque étape, et privilégié des solutions simples que je maîtrise. Je me suis aidée de Claude (Anthropic) comme tuteur : explication des notions de C++ et d'OpenGL, exemples de code que j'ai adaptés, aide au débogage et à l'établissement de ce README.
 