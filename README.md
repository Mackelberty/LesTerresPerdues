# Les Terres Perdues

Jeu d'exploration en 2D dans un monde infini genere proceduralement.
Projet de programmation C++ - BA2.

## Description

Le joueur explore un monde infini compose de differents biomes (plaines, forets,
montagnes, eau, desert). Le monde est peuple de monstres hostiles, d'animaux
passifs, de PNJ amicaux et d'objets a collecter.

**Objectif** : trouver 5 artefacts anciens dissemines dans le monde.

## Deux modes d'affichage

Le jeu propose deux modes au lancement :

1. **Terminal** : affichage texte avec caracteres ASCII et couleurs ANSI.
   Fonctionne partout, aucune dependance externe.

2. **Graphique** : fenetre SFML avec tuiles colorees, police de caracteres
   et HUD graphique. Necessite l'installation de SFML.

### Themes graphiques

En mode graphique, le joueur choisit un theme visuel :

- **Medieval / Fantasy** : tileset DawnLike (DragonDePlatino, CC-BY 4.0).
  Sprites 16x16 colores dans un style fantasy classique.

- **Science-Fiction** : tileset Kenney 1-Bit Colored (CC0).
  Sprites 16x16 dans un style futuriste colore.

Les sprites sont dans `assets/themes/medieval/` et `assets/themes/scifi/`.
Le `SpriteManager` charge les feuilles de sprites et extrait les tuiles
par coordonnees dans la grille (voir `SpriteManager.cpp`).

## Compilation

### Prerequis

- CMake 3.10+
- Compilateur C++17 (g++, clang++, MSVC)
- (Optionnel) SFML 3.x pour le mode graphique

### Mode texte uniquement

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Avec mode graphique (SFML)

#### Windows (vcpkg - recommande)

```bash
vcpkg install sfml:x64-windows
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=[chemin_vcpkg]/scripts/buildsystems/vcpkg.cmake
cmake --build .
```

#### Windows (telechargement manuel)

1. Telecharger SFML depuis https://www.sfml-dev.org/download.php
2. Extraire quelque part (ex: `C:/Libs/SFML-2.6.1`)
3. Compiler :

```bash
mkdir build && cd build
cmake .. -DSFML_DIR=C:/Libs/SFML-2.6.1/lib/cmake/SFML
cmake --build .
```

#### Linux

```bash
sudo apt install libsfml-dev   # Debian/Ubuntu
mkdir build && cd build
cmake ..
cmake --build .
```

#### macOS

```bash
brew install sfml
mkdir build && cd build
cmake ..
cmake --build .
```

### Execution

```bash
./LesTerresPerdues     # Linux/Mac
LesTerresPerdues.exe   # Windows
```

Si SFML est installe, le programme propose le choix du mode.
Sinon, il demarre directement en mode texte.

## Controles

| Touche      | Action                    |
|-------------|---------------------------|
| Z / Haut    | Deplacer vers le haut     |
| S / Bas     | Deplacer vers le bas      |
| Q / Gauche  | Deplacer vers la gauche   |
| D / Droite  | Deplacer vers la droite   |
| I           | Ouvrir l'inventaire       |
| F5          | Sauvegarder la partie     |
| Echap       | Quitter                   |

## Architecture

```
src/
  main.cpp                   -- Point d'entree + choix du mode
  core/                      -- Logique de jeu partagee
    IDisplay.h               -- Interface abstraite d'affichage
    IInputManager.h          -- Interface abstraite d'entrees
    Game.h/cpp               -- Boucle de jeu (utilise les interfaces)
    World.h/cpp              -- Monde infini par chunks
    Chunk.h/cpp              -- Unite de terrain (16x16)
    ProceduralGenerator.h/cpp -- Generation deterministe
    Entity.h/cpp             -- Classe de base abstraite
    Player.h/cpp             -- Joueur
    Creature.h/cpp           -- Creature de base
    Monster.h/cpp            -- Monstres hostiles
    Animal.h/cpp             -- Animaux passifs
    NPC.h/cpp                -- Personnages non joueurs
    Item.h/cpp               -- Objets ramassables
    Inventory.h/cpp          -- Inventaire
    SaveManager.h/cpp        -- Sauvegarde/chargement
    Tile.h                   -- Types de terrain
    Utils.h                  -- Constantes et utilitaires
  text/                      -- Affichage terminal
    TextDisplay.h/cpp        -- Rendu texte + couleurs ANSI
    TextInputManager.h/cpp   -- Lecture clavier terminal
  graphical/                 -- Affichage SFML
    GraphicalDisplay.h/cpp   -- Rendu fenetre avec tuiles
    GraphicalInputManager.h/cpp -- Evenements SFML
    SpriteManager.h/cpp      -- Chargement et dessin des sprites par theme
assets/
  themes/
    medieval/                -- Sprites DawnLike (fantasy 16x16)
    scifi/                   -- Sprites Kenney 1-Bit (sci-fi 16x16)
  CREDITS.txt               -- Attribution des assets
```

### Separation des responsabilites

Le dossier `core/` contient toute la logique de jeu. Il ne connait pas
le mode d'affichage : il utilise les interfaces `IDisplay` et `IInputManager`.

Les dossiers `text/` et `graphical/` implementent ces interfaces.
Ajouter un nouveau mode d'affichage (ex: ncurses, SDL) revient a creer
un nouveau dossier avec de nouvelles implementations, sans toucher au core.

## Hierarchie de classes

```
IDisplay (interface)                  IInputManager (interface)
  |-- TextDisplay                       |-- TextInputManager
  |-- GraphicalDisplay                  |-- GraphicalInputManager

Entity (abstraite)
  |-- Player
  |-- Creature (abstraite)
  |     |-- Monster
  |     |-- Animal
  |-- NPC
  |-- Item
```

## Sauvegardes

```
saves/default/
  seed.sav          -- Graine du monde
  player.sav        -- Etat du joueur
  chunks/
    chunk_0_0.sav   -- Chunks modifies uniquement
```
