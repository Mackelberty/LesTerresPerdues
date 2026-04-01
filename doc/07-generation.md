# Chapitre 7 - Generation procedurale

[<- Chapitre precedent](06-entites.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](08-monde.md)

## Objectif

Generer un monde infini de maniere **deterministe** : la meme graine (seed)
produit toujours le meme monde. Cela permet de ne sauvegarder que les
modifications, pas le monde entier.

## Le principe de la generation procedurale

```
Graine (seed) + Coordonnees (x, y)
        |
        v
   Fonction de hash
        |
        v
   Valeur pseudo-aleatoire
        |
        v
   Type de terrain / Entites
```

**L'idee cle :** au lieu de stocker le monde en memoire, on le **recalcule**
a la demande. La fonction de hash garantit que les memes coordonnees
produisent toujours le meme resultat.

## Etape 1 : La fonction de hash

Un hash transforme des coordonnees (x, y) en un nombre pseudo-aleatoire.

```cpp
unsigned int ProceduralGenerator::hash(int x, int y,
                                        unsigned int extraSeed) const {
    unsigned int h = seed ^ (extraSeed * 374761393u);
    h += x * 668265263u;
    h += y * 2654435761u;
    h ^= h >> 13;
    h *= 1274126177u;
    h ^= h >> 16;
    return h;
}
```

**Comment ca marche :**
1. On melange la graine du monde (`seed`) avec un parametre supplementaire.
2. On incorpore les coordonnees `x` et `y` avec des multiplications par de grands nombres premiers.
3. On "brasse" le resultat avec des decalages de bits (`>>`) et des XOR (`^`).

**Proprietes essentielles :**
- **Deterministe** : `hash(5, 3, 0)` retourne toujours la meme valeur pour une meme graine.
- **Distribution uniforme** : les valeurs sont reparties uniformement.
- **Pas de motif visible** : des coordonnees proches donnent des resultats tres differents.

### Conversion en valeur [0, 1)

```cpp
float ProceduralGenerator::noise(int x, int y,
                                  unsigned int extraSeed) const {
    return (float)(hash(x, y, extraSeed) & 0xFFFF) / 65536.0f;
}
```

`& 0xFFFF` garde les 16 bits de poids faible (0 a 65535).
Divise par 65536, on obtient un nombre entre 0.0 et 0.99999.

## Etape 2 : Le bruit lisse (smooth noise)

Le bruit brut est trop chaotique : chaque tuile aurait un terrain aleatoire.
Pour obtenir des **biomes continus** (des zones de foret, des lacs, des chaines
de montagnes), on utilise l'**interpolation bilineaire**.

### Principe

```
    gridSize = 10 (un point de grille toutes les 10 tuiles)

    A --------- B        Valeurs connues aux coins :
    |           |           A = noise(0, 0)
    |     P     |           B = noise(1, 0)
    |           |           C = noise(0, 1)
    C --------- D           D = noise(1, 1)

    P est interpole entre A, B, C, D
    selon sa position relative dans le carre.
```

### Implementation

```cpp
float ProceduralGenerator::smoothNoise(int x, int y, int gridSize,
                                        unsigned int extraSeed) const {
    // Coordonnees de la grille (coin haut-gauche)
    int gx = floorDiv(x, gridSize);
    int gy = floorDiv(y, gridSize);

    // Position relative dans la cellule [0, 1)
    float fx = (float)positiveMod(x, gridSize) / (float)gridSize;
    float fy = (float)positiveMod(y, gridSize) / (float)gridSize;

    // Valeurs aux 4 coins
    float a = noise(gx,     gy,     extraSeed);  // haut-gauche
    float b = noise(gx + 1, gy,     extraSeed);  // haut-droit
    float c = noise(gx,     gy + 1, extraSeed);  // bas-gauche
    float d = noise(gx + 1, gy + 1, extraSeed);  // bas-droit

    // Interpolation bilineaire
    float top    = a + (b - a) * fx;    // interpolation horizontale (haut)
    float bottom = c + (d - c) * fx;    // interpolation horizontale (bas)
    return top + (bottom - top) * fy;   // interpolation verticale
}
```

### Visualisation de l'interpolation

```
    fx = 0.0       fx = 0.5       fx = 1.0
    A=0.2 --------.------------ B=0.8
    |              |              |
    |         top = 0.5          |
    |              |              |
    fy=0.5  ------P=0.55---------
    |              |              |
    |       bottom = 0.6         |
    |              |              |
    C=0.3 --------.------------ D=0.9

    P = top + (bottom - top) * fy
      = 0.5 + (0.6 - 0.5) * 0.5
      = 0.55
```

**Resultat :** les valeurs changent progressivement d'une case a l'autre,
creant des zones de transition douces.

## Etape 3 : Generation du terrain

On utilise **deux couches** de bruit lisse pour determiner le terrain :

```cpp
Chunk* ProceduralGenerator::generateChunk(int cx, int cy) const {
    Chunk* chunk = new Chunk(cx, cy);

    for (int ly = 0; ly < CHUNK_SIZE; ly++) {
        for (int lx = 0; lx < CHUNK_SIZE; lx++) {
            // Coordonnees monde
            int wx = cx * CHUNK_SIZE + lx;
            int wy = cy * CHUNK_SIZE + ly;

            // Couche 1 : elevation (gridSize = 10)
            float elevation = smoothNoise(wx, wy, 10, 0);

            // Couche 2 : humidite (gridSize = 12, graine differente)
            float moisture = smoothNoise(wx, wy, 12, 99999);

            // Decision du terrain
            TileType tile;
            if (elevation < 0.25f) {
                tile = TileType::WATER;       // basse altitude -> eau
            } else if (elevation > 0.75f) {
                tile = TileType::MOUNTAIN;    // haute altitude -> montagne
            } else if (moisture > 0.6f) {
                tile = TileType::FOREST;      // humide -> foret
            } else if (moisture < 0.3f) {
                tile = TileType::SAND;        // sec -> desert
            } else {
                tile = TileType::GRASS;       // par defaut -> herbe
            }

            chunk->setTile(lx, ly, tile);
        }
    }

    // ... generation des entites (voir ci-dessous)
    return chunk;
}
```

### Schema des biomes

```
          Elevation
    basse                 haute
     |                      |
     v                      v
    EAU    HERBE/FORET/SABLE    MONTAGNE
     |          |               |
     |    +-----+-----+        |
     |    |           |        |
     |  humide     sec         |
     |    |           |        |
     |  FORET      SABLE      |
     |                         |
```

## Etape 4 : Generation des entites

Chaque chunk contient 0 a 4 entites, placees deterministiquement :

```cpp
// Nombre d'entites dans ce chunk (0 a 4)
unsigned int countHash = hash(cx, cy, 12345);
int entityCount = countHash % 5;

for (int i = 0; i < entityCount; i++) {
    // Position dans le chunk
    unsigned int posHash = hash(cx * 100 + i, cy * 100 + i, 54321);
    int lx = posHash % CHUNK_SIZE;
    int ly = (posHash / CHUNK_SIZE) % CHUNK_SIZE;
    int wx = cx * CHUNK_SIZE + lx;
    int wy = cy * CHUNK_SIZE + ly;

    // Verifier que la case est traversable et libre
    if (!isWalkable(chunk->getTile(lx, ly))) continue;
    if (chunk->getEntityAt(wx, wy) != nullptr) continue;

    // Type d'entite (0-100)
    unsigned int typeHash = hash(cx + i * 7, cy + i * 13, 11111);
    int roll = typeHash % 100;

    if (roll < 30) {
        // 30% : monstre
        // Sous-type determine par un autre hash
    } else if (roll < 50) {
        // 20% : animal
    } else if (roll < 60) {
        // 10% : PNJ
    } else if (roll < 80) {
        // 20% : objet (potion, nourriture, arme)
    }
    // 20% : rien (case vide)
}
```

### Artefacts rares

Les artefacts sont l'objectif du jeu. Ils sont rares (environ 1 chunk sur 8) :

```cpp
unsigned int artHash = hash(cx * 3, cy * 3, 77777);
if (artHash % 8 == 0) {
    // Placer un artefact dans ce chunk
    int ax = (artHash / 8) % CHUNK_SIZE;
    int ay = (artHash / 128) % CHUNK_SIZE;
    // ... creer un Item de type ARTIFACT
}
```

## Pourquoi c'est deterministe ?

La cle de tout le systeme : `hash(x, y, seed)` retourne **toujours** la meme
valeur pour les memes parametres.

```
seed = 42

hash(0, 0, 42)   -> toujours 3847291023
hash(1, 0, 42)   -> toujours 1629384756
hash(0, 0, 42)   -> toujours 3847291023  (identique au premier appel)
```

**Consequence :** on peut generer le chunk (5, 3), le decharger de la memoire,
puis le regenerer plus tard -> on obtient **exactement** le meme terrain.

C'est pour cela qu'on ne sauvegarde que les chunks **modifies** (ou une entite
a ete tuee, un objet ramasse, etc.). Les chunks non modifies sont regeneres.

## Fichiers crees dans ce chapitre

```
src/core/
  ProceduralGenerator.h / ProceduralGenerator.cpp
```

Ajoutez `src/core/ProceduralGenerator.cpp` dans `CMakeLists.txt`.

## Points cles a retenir

1. Une **fonction de hash** transforme des coordonnees en valeurs pseudo-aleatoires.
2. L'**interpolation bilineaire** lisse le bruit pour creer des zones coherentes.
3. **Deux couches** de bruit (elevation + humidite) produisent des biomes varies.
4. La generation est **deterministe** : meme graine = meme monde.
5. Les entites sont generees par hash du chunk, pas par `rand()`.

[<- Chapitre precedent](06-entites.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](08-monde.md)
