# Les Terres Perdues

Jeu d'exploration en 2D dans un monde infini genere proceduralement.
Projet de programmation C++ - BA2.

## Description

Le joueur explore un monde infini compose de differents biomes (plaines, forets,
montagnes, eau, desert). Le monde est peuple de monstres hostiles, d'animaux
passifs, de PNJ amicaux et d'objets a collecter.

**Objectif** : trouver 5 artefacts anciens dissemines dans le monde.

## Fonctionnalites

- **Monde infini** : le monde se genere au fur et a mesure de l'exploration
  par un systeme de chunks charges dynamiquement autour du joueur.
- **Generation procedurale** : terrain deterministe base sur du bruit lisse
  (interpolation bilineaire). Deux couches de bruit (elevation, humidite)
  determinent les biomes.
- **Persistance** : les modifications du joueur (objets ramasces, monstres
  tues) sont sauvegardees par chunk. Les zones non modifiees sont regenerees
  a l'identique grace a la graine du monde.
- **Combat** : systeme de combat au contact -- le joueur attaque en marchant
  sur un monstre, et les monstres adjacents attaquent chaque tour.
- **Inventaire** : collecte d'objets (potions, nourriture, armes, artefacts)
  et utilisation depuis un menu d'inventaire.
- **PNJ** : personnages non joueurs qui soignent ou donnent des indices.

## Compilation

### Prerequis

- CMake 3.10 ou superieur
- Compilateur C++17 (g++, clang++, MSVC)

### Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Execution

```bash
# Linux / Mac
./LesTerresPerdues

# Windows
LesTerresPerdues.exe
```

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
  main.cpp                 - Point d'entree
  Game.h/cpp               - Boucle de jeu, interactions
  World.h/cpp              - Monde infini par chunks
  Chunk.h/cpp              - Unite de terrain (16x16 tuiles)
  ProceduralGenerator.h/cpp - Generation deterministe du terrain
  Entity.h/cpp             - Classe de base abstraite des entites
  Player.h/cpp             - Joueur (PV, attaque, inventaire)
  Creature.h/cpp           - Classe de base des creatures
  Monster.h/cpp            - Monstres hostiles (Slime, Loup, Dragon)
  Animal.h/cpp             - Animaux passifs (Lapin, Cerf)
  NPC.h/cpp                - Personnages non joueurs
  Item.h/cpp               - Objets ramassables
  Inventory.h/cpp          - Inventaire du joueur
  Display.h/cpp            - Rendu terminal avec couleurs ANSI
  SaveManager.h/cpp        - Sauvegarde/chargement fichiers texte
  InputManager.h/cpp       - Lecture des entrees clavier
  Tile.h                   - Types de terrain (enum)
  Utils.h                  - Constantes et utilitaires
```

## Hierarchie de classes

```
Entity (abstraite)
  |-- Player
  |-- Creature (abstraite)
  |     |-- Monster
  |     |-- Animal
  |-- NPC
  |-- Item
```

## Sauvegardes

Les fichiers de sauvegarde sont en texte lisible :

```
saves/default/
  seed.sav          - Graine du monde
  player.sav        - Etat du joueur
  chunks/
    chunk_0_0.sav   - Chunks modifies uniquement
```
