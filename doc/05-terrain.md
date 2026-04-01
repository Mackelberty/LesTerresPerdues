# Chapitre 5 - Le systeme de terrain

[<- Chapitre precedent](04-architecture.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](06-entites.md)

## Objectif

Definir les types de terrain du jeu et les fonctions utilitaires associees.
A la fin de ce chapitre, vous aurez cree deux fichiers : `Tile.h` et `Utils.h`.

## Les types de terrain

Le monde est compose de 5 types de terrain. Certains sont traversables,
d'autres bloquent le passage.

Creez `src/core/Tile.h` :

```cpp
#ifndef TILE_H
#define TILE_H

#include <string>

// Types de terrain possibles pour chaque case du monde
enum class TileType {
    GRASS,      // Plaine - traversable
    FOREST,     // Foret - traversable
    MOUNTAIN,   // Montagne - BLOQUE le passage
    WATER,      // Eau - BLOQUE le passage
    SAND        // Sable/desert - traversable
};
```

### Pourquoi `enum class` ?

Comparez ces deux approches :

```cpp
// MAUVAIS : enum classique
enum TileType { GRASS, FOREST, MOUNTAIN };
int x = GRASS;          // compile ! melanges possibles
if (GRASS == 0) { ... } // compare un terrain avec un nombre

// BON : enum class (fortement type)
enum class TileType { GRASS, FOREST, MOUNTAIN };
int x = TileType::GRASS;           // ERREUR de compilation
if (TileType::GRASS == 0) { ... }  // ERREUR de compilation
```

`enum class` empeche les erreurs de logique en interdisant les conversions implicites.

## Fonctions utilitaires pour les tuiles

Ajoutez dans le meme fichier `Tile.h` les fonctions `inline` suivantes :

```cpp
// Est-ce que le joueur peut marcher sur ce terrain ?
inline bool isWalkable(TileType type) {
    return type != TileType::MOUNTAIN && type != TileType::WATER;
}

// Conversion terrain -> caractere pour l'affichage texte
inline char tileToChar(TileType type) {
    switch (type) {
        case TileType::GRASS:    return '.';
        case TileType::FOREST:   return 'T';
        case TileType::MOUNTAIN: return '^';
        case TileType::WATER:    return '~';
        case TileType::SAND:     return ':';
        default:                 return '?';
    }
}

// Conversion caractere -> terrain pour le chargement de sauvegardes
inline TileType charToTile(char c) {
    switch (c) {
        case '.': return TileType::GRASS;
        case 'T': return TileType::FOREST;
        case '^': return TileType::MOUNTAIN;
        case '~': return TileType::WATER;
        case ':': return TileType::SAND;
        default:  return TileType::GRASS;
    }
}

#endif // TILE_H
```

### Pourquoi `inline` ?

Les fonctions definies dans un fichier `.h` (header) doivent etre `inline`.
Sans cela, si le header est inclus dans plusieurs `.cpp`, le compilateur
verra plusieurs definitions de la meme fonction -> erreur de lien.

`inline` dit au compilateur : "cette fonction peut etre definie plusieurs
fois, c'est normal".

### Pourquoi pas un `.cpp` ?

Ces fonctions sont tres courtes (quelques lignes). Les definir `inline`
dans le header evite de creer un fichier `.cpp` supplementaire et permet
au compilateur de les optimiser (les inserer directement dans le code appelant).

## Constantes et utilitaires mathematiques

Creez `src/core/Utils.h` :

```cpp
#ifndef UTILS_H
#define UTILS_H

// ============================================================
// Constantes du jeu
// ============================================================

const int CHUNK_SIZE = 16;       // Un chunk = 16x16 tuiles
const int LOAD_RADIUS = 2;      // Charger les chunks dans un rayon de 2
const int UNLOAD_RADIUS = 3;    // Decharger au-dela de 3 chunks
const int VIEW_WIDTH = 41;      // Largeur de la vue (impair pour centrer)
const int VIEW_HEIGHT = 21;     // Hauteur de la vue (impair pour centrer)
const int ARTIFACTS_TO_WIN = 5; // Nombre d'artefacts pour gagner
```

### Division entiere et coordonnees negatives

Le monde est infini dans les 4 directions. Le joueur peut avoir des
coordonnees negatives (aller a gauche ou en haut du point de depart).

**Probleme** : en C++, la division entiere tronque vers zero :

```
  7 / 16 =  0   (correct : chunk 0)
 -1 / 16 =  0   (FAUX ! devrait etre chunk -1)
-16 / 16 = -1   (correct)
-17 / 16 = -1   (FAUX ! devrait etre chunk -2)
```

On a besoin d'une **division plancher** (floor division) :

```cpp
// Division entiere qui arrondit toujours vers le bas (vers -infini)
inline int floorDiv(int a, int b) {
    return (a >= 0) ? (a / b) : ((a - b + 1) / b);
}
```

**Verification :**
```
floorDiv( 7, 16) =  0   <- tuile 7 est dans le chunk 0
floorDiv(-1, 16) = -1   <- tuile -1 est dans le chunk -1
floorDiv(-17, 16) = -2  <- tuile -17 est dans le chunk -2
```

### Modulo positif

Le meme probleme existe pour le modulo :

```cpp
// Modulo qui retourne toujours un resultat positif [0, b)
inline int positiveMod(int a, int b) {
    int r = a % b;
    return (r < 0) ? r + b : r;
}

#endif // UTILS_H
```

**Utilisation :** pour convertir une coordonnee monde en position locale dans un chunk :

```cpp
int chunkX = floorDiv(worldX, CHUNK_SIZE);    // quel chunk ?
int localX = positiveMod(worldX, CHUNK_SIZE); // quelle case dans le chunk ?
```

## Schema des coordonnees

```
    Coordonnees monde (infinies)
    <-------- x -------->

    chunk(-1,0)    chunk(0,0)     chunk(1,0)
    +----------+  +----------+  +----------+
    |          |  |          |  |          |
    |  -16..-1 |  |  0..15   |  |  16..31  |
    |          |  |    @     |  |          |
    +----------+  +----------+  +----------+

    Chaque chunk = 16x16 tuiles

    Dans chunk(0,0) :
    +--+--+--+--+--+-- ... --+
    |0,0|1,0|2,0|           |15,0|  <- localY = 0
    +--+--+--+--+--+-- ... --+
    |0,1|1,1|2,1|           |     |  <- localY = 1
    +--+--+--+--+--+-- ... --+
    ...
    |0,15|                  |15,15| <- localY = 15
    +--+--+--+--+--+-- ... --+
      ^                        ^
    localX=0               localX=15
```

## Fichiers crees dans ce chapitre

```
src/core/
  Tile.h     <- TileType enum + isWalkable + tileToChar + charToTile
  Utils.h    <- Constantes + floorDiv + positiveMod
```

Aucun `.cpp` n'est necessaire : tout est `inline` dans les headers.

## Points cles a retenir

1. `enum class` pour la securite de type.
2. `inline` pour les petites fonctions dans les headers.
3. `floorDiv` et `positiveMod` pour gerer les coordonnees negatives.
4. Les constantes globales (`CHUNK_SIZE`, `VIEW_WIDTH`...) centralisent la configuration.

[<- Chapitre precedent](04-architecture.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](06-entites.md)
