# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Mode de travail

Ce depot contient une **implementation de reference** d'un projet BA2 (jeu d'exploration en monde infini en C++). Le but est double :

1. **Phase 1 (terminee)** : Generer un projet complet comme exemple pour les etudiants, avec documentation en francais.
2. **Phase 2 (en cours)** : Assister les etudiants dans l'ecriture de leur propre code, en s'appuyant sur cet exemple.

Claude doit generer du code et de la documentation **en francais** (commentaires, noms de variables acceptes en anglais par convention C++). Privilegier la **lisibilite** sur la performance ou la concision. Utiliser des **design patterns simples**, au niveau etudiant.

## Build

```bash
mkdir build && cd build
cmake .. && cmake --build .
```

Executable produit : `LesTerresPerdues` (ou `LesTerresPerdues.exe` sur Windows).

## Lancer le jeu

```bash
./build/LesTerresPerdues
```

Controles : ZQSD ou fleches, I (inventaire), F5 (sauvegarder), Echap (quitter).

## Architecture

Jeu terminal 2D en C++17 avec CMake. Monde infini par chunks de 16x16 tuiles.

### Composants principaux

- **Game** (`Game.h/cpp`) : Boucle de jeu, dispatch des actions, orchestration
- **World** (`World.h/cpp`) : Gestion des chunks charges (map de Chunk*), chargement/dechargement dynamique
- **Chunk** (`Chunk.h/cpp`) : Unite de monde, possede ses entites (new/delete), grille de TileType
- **ProceduralGenerator** (`ProceduralGenerator.h/cpp`) : Bruit lisse deterministe (hash + interpolation bilineaire), generation terrain + entites
- **SaveManager** (`SaveManager.h/cpp`) : Persistance fichiers texte (chunks modifies + joueur + graine)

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
- Copie interdite (delete copy constructor/operator=) sur Chunk, World, Game
- Player::loadState() pour restaurer l'etat depuis une sauvegarde

### Generation procedurale

Deux couches de bruit lisse (gridSize=10 pour elevation, gridSize=12 pour humidite) :
- elevation < 0.25 → eau, > 0.78 → montagne
- humidite > 0.60 → foret, < 0.30 → sable
- reste → herbe

Entites generees par hash du chunk (0-4 par chunk). Artefacts rares (1/8 chunks).

### Persistance

```
saves/default/
  seed.sav          -- graine du monde (1 ligne)
  player.sav        -- position, PV, attaque, inventaire
  chunks/
    chunk_X_Y.sav   -- terrain + entites (seulement si modifie)
```

## Criteres du projet (spec)

| Critere | Poids |
|---------|-------|
| Conception OOP + UML | 20% |
| Generation + monde infini | 20% |
| Persistance + gameplay | 20% |
| Jeu et creativite | 20% |
| Travail de groupe | 20% |
| Bonus (GUI, multijoueur, IA, crafting...) | Jusqu'a +1 pt |
