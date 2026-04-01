# Chapitre 8 - Le monde infini par chunks

[<- Chapitre precedent](07-generation.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](09-affichage.md)

## Objectif

Gerer un monde infini en ne gardant en memoire que les chunks proches du joueur.
Les chunks lointains sont decharges (et sauvegardes si modifies), les chunks
proches sont charges (depuis une sauvegarde ou generes a la volee).

## Le chunk : unite de base du monde

Un chunk est une grille de 16x16 tuiles qui contient aussi les entites presentes.

```cpp
class Chunk {
private:
    int chunkX, chunkY;                          // coordonnees du chunk
    TileType tiles[CHUNK_SIZE][CHUNK_SIZE];      // grille de terrain [y][x]
    std::vector<Entity*> entities;                // entites dans ce chunk
    bool modified;                                // a-t-il ete modifie ?

public:
    Chunk(int cx, int cy);
    ~Chunk();                                    // libere toutes les entites

    // Interdire la copie (possede des pointeurs)
    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;

    // Terrain
    TileType getTile(int localX, int localY) const;
    void setTile(int localX, int localY, TileType type);

    // Entites
    void addEntity(Entity* entity);
    void removeEntity(Entity* entity);
    Entity* getEntityAt(int worldX, int worldY) const;
    std::vector<Entity*>& getEntities();

    // Etat
    bool isModified() const;
    void setModified(bool m);
};
```

### Destructeur : liberation des entites

```cpp
Chunk::~Chunk() {
    for (Entity* entity : entities) {
        delete entity;   // le chunk possede ses entites
    }
}
```

**Le chunk est proprietaire de ses entites.** Quand un chunk est detruit
(decharge de la memoire), toutes ses entites sont detruites avec lui.

### Recherche d'une entite

```cpp
Entity* Chunk::getEntityAt(int worldX, int worldY) const {
    for (Entity* entity : entities) {
        if (entity->isAlive() &&
            entity->getX() == worldX &&
            entity->getY() == worldY) {
            return entity;
        }
    }
    return nullptr;   // aucune entite a cette position
}
```

C'est une recherche lineaire : on parcourt toutes les entites du chunk.
Avec 0 a 5 entites par chunk, c'est largement suffisant.

### Le drapeau `modified`

Un chunk est marque comme "modifie" quand :
- Une entite est ajoutee ou supprimee
- Le joueur tue un monstre ou ramasse un objet
- Une creature se deplace

**Seuls les chunks modifies sont sauvegardes sur le disque.**
Les chunks non modifies peuvent etre regeneres depuis la graine.

## Le monde : gestionnaire de chunks

La classe `World` gere un dictionnaire de chunks indexes par leurs coordonnees.

```cpp
class World {
private:
    std::map<std::pair<int,int>, Chunk*> chunks;
    ProceduralGenerator generator;
    std::string savePath;

public:
    World(unsigned int seed, const std::string& path);
    ~World();

    // Interdire la copie
    World(const World&) = delete;
    World& operator=(const World&) = delete;

    // Acces au terrain et aux entites
    TileType getTile(int worldX, int worldY) const;
    Entity* getEntityAt(int worldX, int worldY) const;

    // Gestion dynamique des chunks
    void updateChunkLoading(int playerX, int playerY);

    // Mise a jour des creatures
    void updateCreatures(int playerX, int playerY);
    std::vector<Entity*> getMonstersAdjacentTo(int x, int y);

    // Suppression d'entites
    void removeEntity(Entity* entity);
};
```

### Pourquoi `std::map<std::pair<int,int>, Chunk*>` ?

- **`std::pair<int,int>`** : la cle est une paire (chunkX, chunkY).
- **`std::map`** : dictionnaire trie, acces en O(log n).
- On peut avoir des cles negatives (chunks a gauche/au-dessus de l'origine).

```cpp
// Acceder au chunk (0, 0)
chunks[{0, 0}]

// Chercher un chunk
auto it = chunks.find({cx, cy});
if (it != chunks.end()) {
    Chunk* chunk = it->second;
}
```

### Conversion coordonnees monde -> chunk

```cpp
TileType World::getTile(int worldX, int worldY) const {
    // Dans quel chunk se trouve cette tuile ?
    int cx = floorDiv(worldX, CHUNK_SIZE);
    int cy = floorDiv(worldY, CHUNK_SIZE);

    // Position locale dans le chunk
    int lx = positiveMod(worldX, CHUNK_SIZE);
    int ly = positiveMod(worldY, CHUNK_SIZE);

    // Chercher le chunk
    auto it = chunks.find({cx, cy});
    if (it == chunks.end()) {
        return TileType::GRASS;   // chunk pas charge -> herbe par defaut
    }

    return it->second->getTile(lx, ly);
}
```

## Chargement et dechargement dynamique

La methode cle du monde infini : charger les chunks proches, decharger les lointains.

```cpp
void World::updateChunkLoading(int playerX, int playerY) {
    // Chunk du joueur
    int pcx = floorDiv(playerX, CHUNK_SIZE);
    int pcy = floorDiv(playerY, CHUNK_SIZE);

    // 1. Charger les chunks proches
    for (int dy = -LOAD_RADIUS; dy <= LOAD_RADIUS; dy++) {
        for (int dx = -LOAD_RADIUS; dx <= LOAD_RADIUS; dx++) {
            int cx = pcx + dx;
            int cy = pcy + dy;

            // Deja charge ? Passer
            if (chunks.find({cx, cy}) != chunks.end()) continue;

            // Essayer de charger depuis la sauvegarde
            Chunk* chunk = SaveManager::loadChunk(cx, cy, savePath);

            if (chunk == nullptr) {
                // Pas de sauvegarde -> generer
                chunk = generator.generateChunk(cx, cy);
            }

            chunks[{cx, cy}] = chunk;
        }
    }

    // 2. Decharger les chunks lointains
    std::vector<std::pair<int,int>> toUnload;

    for (const auto& pair : chunks) {
        int cx = pair.first.first;
        int cy = pair.first.second;
        int dist = abs(cx - pcx) + abs(cy - pcy);

        if (dist > UNLOAD_RADIUS) {
            toUnload.push_back(pair.first);
        }
    }

    for (const auto& key : toUnload) {
        unloadChunk(key.first, key.second);
    }
}
```

### Schema du chargement

```
     UNLOAD_RADIUS = 3
     LOAD_RADIUS = 2

     3  3  3  3  3  3  3
     3  2  2  2  2  2  3     3 = hors rayon -> decharger
     3  2  1  1  1  2  3     2 = dans LOAD_RADIUS -> charger
     3  2  1  @  1  2  3     1 = tres proche -> charger
     3  2  1  1  1  2  3     @ = joueur
     3  2  2  2  2  2  3
     3  3  3  3  3  3  3
```

### Dechargement d'un chunk

```cpp
void World::unloadChunk(int cx, int cy) {
    auto it = chunks.find({cx, cy});
    if (it == chunks.end()) return;

    Chunk* chunk = it->second;

    // Sauvegarder si modifie
    if (chunk->isModified()) {
        SaveManager::saveChunk(chunk, savePath);
    }

    // Liberer la memoire
    delete chunk;
    chunks.erase(it);
}
```

**Flux de vie d'un chunk :**
```
1. Le joueur s'approche
2. Le chunk est genere (ou charge depuis la sauvegarde)
3. Le joueur interagit (tue un monstre, ramasse un objet)
4. Le chunk est marque comme "modified"
5. Le joueur s'eloigne
6. Le chunk est sauvegarde sur disque (car modified)
7. Le chunk est supprime de la memoire
8. Plus tard, si le joueur revient, le chunk est recharge depuis la sauvegarde
```

## Mise a jour des creatures

A chaque tour de jeu, toutes les creatures dans les chunks charges se deplacent :

```cpp
void World::updateCreatures(int playerX, int playerY) {
    for (auto& pair : chunks) {
        Chunk* chunk = pair.second;

        for (Entity* entity : chunk->getEntities()) {
            if (!entity->isAlive()) continue;
            if (entity->getType() != EntityType::MONSTER &&
                entity->getType() != EntityType::ANIMAL) continue;

            Creature* creature = dynamic_cast<Creature*>(entity);
            int dx = 0, dy = 0;
            creature->getNextMove(playerX, playerY, dx, dy);

            if (dx == 0 && dy == 0) continue;

            int newX = entity->getX() + dx;
            int newY = entity->getY() + dy;

            // Verifier : terrain traversable et pas sur le joueur
            if (!isWalkable(getTile(newX, newY))) continue;
            if (newX == playerX && newY == playerY) continue;

            entity->setPosition(newX, newY);
            chunk->setModified(true);
        }
    }
}
```

**Note :** `dynamic_cast<Creature*>(entity)` convertit un pointeur `Entity*`
en `Creature*`. Cela ne fonctionne que si l'objet pointe est reellement une
`Creature` (ou une de ses sous-classes). Sinon, il retourne `nullptr`.

## Fichiers crees dans ce chapitre

```
src/core/
  Chunk.h / Chunk.cpp
  World.h / World.cpp
```

## Points cles a retenir

1. **Chunks** : le monde est decoupe en morceaux de 16x16 tuiles.
2. **Chargement dynamique** : seuls les chunks proches du joueur sont en memoire.
3. **`std::map`** avec des cles `pair<int,int>` pour indexer les chunks.
4. **Possession** : `World` possede les `Chunk*`, `Chunk` possede les `Entity*`.
5. **`modified`** : seuls les chunks modifies sont sauvegardes.
6. **`dynamic_cast`** : pour convertir un `Entity*` en `Creature*` de facon sure.

[<- Chapitre precedent](07-generation.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](09-affichage.md)
