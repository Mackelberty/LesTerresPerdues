# Les Terres Perdues - Tutoriel complet

Guide pas a pas pour recreer un jeu d'exploration 2D en C++17.

## Sommaire

| Chapitre | Titre | Concepts C++ |
|----------|-------|--------------|
| [01](01-introduction.md) | Introduction et objectifs | Vue d'ensemble du projet |
| [02](02-environnement.md) | Preparation de l'environnement | CMake, compilation, organisation |
| [03](03-concepts-cpp.md) | Concepts C++ essentiels | Classes, heritage, polymorphisme, memoire |
| [04](04-architecture.md) | Architecture du jeu | UML, design patterns, separation des responsabilites |
| [05](05-terrain.md) | Le systeme de terrain | Enums, fonctions inline, coordonnees |
| [06](06-entites.md) | Les entites du jeu | Heritage, classes abstraites, methodes virtuelles |
| [07](07-generation.md) | Generation procedurale | Hash, bruit lisse, interpolation bilineaire |
| [08](08-monde.md) | Le monde infini par chunks | map, gestion memoire, chargement dynamique |
| [09](09-affichage.md) | L'affichage (interface + texte) | Interfaces, polymorphisme, ANSI |
| [10](10-entrees.md) | La gestion des entrees | Abstraction, portabilite, compilation conditionnelle |
| [11](11-boucle-de-jeu.md) | La boucle de jeu | Boucle principale, combat, interactions |
| [12](12-sauvegarde.md) | Sauvegarde et chargement | Fichiers, serialisation, repertoires |
| [13](13-mode-graphique.md) | Le mode graphique SFML | SFML 3.x, sprites, themes |
| [14](14-pour-aller-plus-loin.md) | Pour aller plus loin | Idees d'ameliorations |

## Comment utiliser ce tutoriel

1. **Lisez les chapitres dans l'ordre.** Chaque chapitre s'appuie sur les precedents.
2. **Recreez le code vous-meme.** Ne copiez pas : tapez le code, comprenez chaque ligne.
3. **Compilez souvent.** Apres chaque etape, verifiez que votre code compile.
4. **Experimentez.** Modifiez les valeurs, ajoutez des variantes, cassez des choses et reparez-les.

## Structure du projet final

```
LesTerresPerdues/
  CMakeLists.txt
  src/
    main.cpp
    core/           <- Logique de jeu (independante de l'affichage)
    text/           <- Affichage terminal
    graphical/      <- Affichage SFML (optionnel)
  assets/
    themes/
      medieval/     <- Sprites fantasy
      scifi/        <- Sprites sci-fi
  doc/              <- Ce tutoriel
  saves/            <- Sauvegardes (generees au runtime)
```
