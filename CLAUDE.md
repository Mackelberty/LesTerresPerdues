# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Mode de travail

Ce depot contient une **implementation de reference** d'un projet BA2 (jeu d'exploration en monde infini en C++). Le but est double :

1. **Phase 1 (terminee)** : Generer un projet complet comme exemple pour les etudiants, avec documentation en francais.
2. **Phase 2 (en cours)** : Assister les etudiants dans l'ecriture de leur propre code, en s'appuyant sur cet exemple.

Claude doit generer du code et de la documentation **en francais** (commentaires, noms de variables acceptes en anglais par convention C++). Privilegier la **lisibilite** sur la performance ou la concision. Utiliser des **design patterns simples**, au niveau etudiant.

## Build

### Mode texte seul (sans dependance)
```bash
cmake -B build && cmake --build build
```

### Avec mode graphique SFML (recommande)
```bash
# Installer SFML via vcpkg
vcpkg install sfml:x64-windows

# Compiler avec le toolchain vcpkg
cmake -B build -DCMAKE_TOOLCHAIN_FILE=[chemin_vcpkg]/scripts/buildsystems/vcpkg.cmake
cmake --build build
```

Executable : `build/Debug/LesTerresPerdues.exe`

Au lancement, le programme propose le choix entre mode terminal et mode graphique (si SFML est disponible).
En mode graphique, un second menu propose le choix du theme (medieval ou sci-fi).

## Architecture

Jeu terminal/graphique 2D en C++17 avec CMake. Monde infini par chunks de 16x16 tuiles.

### Structure des dossiers

```
src/
  main.cpp          -- Point d'entree, choix du mode d'affichage et du theme
  core/             -- Logique de jeu partagee (independante de l'affichage)
  text/             -- Affichage terminal (TextDisplay, TextInputManager)
  graphical/        -- Affichage SFML (GraphicalDisplay, GraphicalInputManager, SpriteManager)
assets/
  themes/medieval/  -- Sprites DawnLike 16x16 (CC-BY 4.0)
  themes/scifi/     -- Sprites Kenney 1-Bit 16x16 (CC0)
```

Le dossier `core/` ne connait pas le mode d'affichage : il utilise les interfaces
`IDisplay` et `IInputManager`. C'est un exemple concret de polymorphisme.

### Interfaces (polymorphisme)

```
IDisplay (interface abstraite)         IInputManager (interface abstraite)
  |-- TextDisplay (terminal)             |-- TextInputManager (conio/_getch)
  |-- GraphicalDisplay (SFML)            |-- GraphicalInputManager (sf::Event)
```

### Hierarchie d'entites (OOP)

```
Entity (abstraite) -- posX, posY, symbol, name, alive
  |-- Player         -- hp, inventaire, weaponBonus
  |-- Creature       -- hp, attackPower, getNextMove() virtuel pur
  |     |-- Monster  -- se rapproche du joueur, lache un objet
  |     |-- Animal   -- fuit le joueur
  |-- NPC            -- dialogue, peut soigner
  |-- Item           -- type (potion/food/artifact/weapon), valeur
```

### Gestion memoire

- Les chunks possedent leurs entites (`vector<Entity*>`, delete dans le destructeur)
- Le World possede ses chunks (`map<pair, Chunk*>`, delete dans le destructeur)
- Copie interdite (`= delete`) sur Chunk, World, Game
- GraphicalInputManager reference la fenetre du GraphicalDisplay (non proprietaire)

### Generation procedurale

Deux couches de bruit lisse (gridSize=10 pour elevation, gridSize=12 pour humidite).
Entites generees par hash du chunk (0-4 par chunk). Artefacts rares (1/8 chunks).

### Persistance

```
saves/default/
  seed.sav          -- graine du monde
  player.sav        -- position, PV, attaque, inventaire
  chunks/
    chunk_X_Y.sav   -- terrain + entites (seulement si modifie)
```

### Systeme de sprites (SpriteManager)

Le `SpriteManager` charge des feuilles de sprites (spritesheets) et dessine
des tuiles 16x16 extraites par coordonnees de grille. Chaque theme definit
un mapping `SpriteId -> (fichier, colX, ligneY)`. Le `GraphicalDisplay` utilise
les sprites si charges, sinon retombe sur le mode colore avec caracteres.

### Compilation conditionnelle SFML

Le flag `HAS_SFML` est defini par CMake si SFML est trouve. Le code dans `main.cpp`
utilise `#ifdef HAS_SFML` pour inclure ou non le mode graphique. Sans SFML, seul
le mode texte est compile.
