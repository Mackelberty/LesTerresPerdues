# Chapitre 1 - Introduction et objectifs

[Retour au sommaire](00-sommaire.md) | [Chapitre suivant ->](02-environnement.md)

## Qu'allons-nous construire ?

**Les Terres Perdues** est un jeu d'exploration 2D dans un monde infini.
Le joueur se deplace dans un monde genere proceduralement, combat des monstres,
rencontre des PNJ, collecte des objets et cherche 5 artefacts anciens pour gagner.

Le monde est compose de differents biomes :
- **Plaines** (herbe) - terrain de base
- **Forets** - zones boisees
- **Montagnes** - infranchissables
- **Eau** - infranchissable
- **Desert** (sable) - terrain aride

## Deux modes d'affichage

Le meme jeu fonctionne avec deux rendus differents :

**Mode terminal** (aucune dependance) :
```
   ......T..TT.....^^...
   .....TTT..T....^^^...
   ..r..TT........^^....
   .....T....@....^.....
   ..........M..........
   ~~~~~~.......::::.D..
   ~~~~~~.......:::::...
```

**Mode graphique** (avec SFML) :
Une fenetre avec des tuiles colorees, des sprites et un HUD.

## Ce que vous allez apprendre

Ce projet couvre les concepts fondamentaux de la programmation C++ :

| Concept | Ou dans le projet |
|---------|-------------------|
| Classes et objets | Toutes les entites (Player, Monster...) |
| Heritage et polymorphisme | Hierarchie Entity -> Creature -> Monster |
| Classes abstraites | Entity, Creature, IDisplay, IInputManager |
| Methodes virtuelles pures | `getNextMove()`, `serialize()`, `render()` |
| Gestion de la memoire | Chunks qui possedent leurs entites (`new`/`delete`) |
| Conteneurs STL | `vector`, `map`, `string` |
| Lecture/ecriture de fichiers | Systeme de sauvegarde |
| Compilation conditionnelle | `#ifdef HAS_SFML` |
| Enums fortement types | `TileType`, `EntityType`, `Action` |
| Design patterns | Interface, Strategy, Factory |

## Prerequis

- Bases en C++ : variables, boucles, fonctions, tableaux
- Un compilateur C++17 (g++, clang++, ou MSVC)
- CMake (version 3.10 minimum)
- (Optionnel) SFML 3.x pour le mode graphique

## Plan de construction

Nous allons construire le jeu etape par etape, dans cet ordre :

```
1. Terrain (Tile)           <- Definir les types de sol
2. Entites (Entity...)      <- Le joueur, les monstres, etc.
3. Chunks                   <- Unites de terrain 16x16
4. Generation procedurale   <- Creer le monde automatiquement
5. Monde infini (World)     <- Gerer les chunks dynamiquement
6. Affichage texte          <- Voir le jeu dans le terminal
7. Entrees clavier          <- Controler le joueur
8. Boucle de jeu (Game)     <- Assembler le tout
9. Sauvegarde               <- Persister la progression
10. Mode graphique SFML     <- Rendu avec tuiles et sprites
```

Chaque etape produit du code compilable et testable.
On commence petit, on ajoute des fonctionnalites progressivement.

[Retour au sommaire](00-sommaire.md) | [Chapitre suivant ->](02-environnement.md)
