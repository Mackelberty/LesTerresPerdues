# Chapitre 12 - Sauvegarde et chargement

[<- Chapitre precedent](11-boucle-de-jeu.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](13-mode-graphique.md)

## Objectif

Persister l'etat du jeu sur le disque : graine du monde, position et stats du joueur,
chunks modifies. Le joueur peut quitter et reprendre sa partie plus tard.

## Structure des fichiers de sauvegarde

```
saves/
  default/
    seed.sav             <- graine du monde (1 nombre)
    player.sav           <- etat complet du joueur
    chunks/
      chunk_0_0.sav      <- chunks modifies uniquement
      chunk_1_-2.sav
      chunk_-3_5.sav
```

**Principe cle :** on ne sauvegarde que ce qui ne peut pas etre recalcule.
- La graine suffit a regenerer le monde entier.
- Seuls les chunks **modifies** sont sauvegardes (monstre tue, objet ramasse).
- Les chunks non modifies sont regeneres a la volee depuis la graine.

## La classe SaveManager

Toutes les methodes sont `static` : pas besoin de creer un objet SaveManager.

```cpp
class SaveManager {
public:
    // Sauvegarde
    static void saveSeed(unsigned int seed, const std::string& path);
    static void savePlayer(const Player& player, const std::string& path);
    static void saveChunk(const Chunk* chunk, const std::string& path);

    // Chargement
    static unsigned int loadSeed(const std::string& path);
    static bool loadPlayer(Player& player, const std::string& path);
    static Chunk* loadChunk(int cx, int cy, const std::string& path);

    // Utilitaires
    static bool saveExists(const std::string& path);
    static void createSaveDirectories(const std::string& path);
};
```

## Sauvegarder la graine

Le fichier le plus simple : un seul nombre.

```cpp
void SaveManager::saveSeed(unsigned int seed, const std::string& path) {
    createSaveDirectories(path);
    std::ofstream file(path + "/seed.sav");
    file << seed << "\n";
}

unsigned int SaveManager::loadSeed(const std::string& path) {
    std::ifstream file(path + "/seed.sav");
    unsigned int seed = 0;
    file >> seed;
    return seed;
}
```

## Sauvegarder le joueur

Format du fichier `player.sav` :

```
10 25                  <- position (x, y)
85 100                 <- PV actuels, PV max
5 4                    <- attaque de base, bonus d'arme
3                      <- nombre d'objets dans l'inventaire
POTION 10 Potion de soin    <- type, valeur, nom
ARTIFACT 0 Amulette ancienne
WEAPON 2 Epee en fer
```

### Implementation

```cpp
void SaveManager::savePlayer(const Player& player,
                              const std::string& path) {
    std::ofstream file(path + "/player.sav");

    file << player.getX() << " " << player.getY() << "\n";
    file << player.getHP() << " " << player.getMaxHP() << "\n";
    file << player.getBaseAttack() << " " << player.getWeaponBonus() << "\n";

    // Deleguer la serialisation de l'inventaire
    file << player.getInventory().serialize();
}
```

### Chargement

```cpp
bool SaveManager::loadPlayer(Player& player, const std::string& path) {
    std::ifstream file(path + "/player.sav");
    if (!file.is_open()) return false;

    int x, y, hp, maxHp, baseAtk, wpnBonus;
    file >> x >> y >> hp >> maxHp >> baseAtk >> wpnBonus;

    player.loadState(x, y, hp, maxHp, baseAtk, wpnBonus);

    // Charger l'inventaire
    int count;
    file >> count;
    file.ignore();   // ignorer le \n apres le nombre

    std::vector<std::string> lines;
    for (int i = 0; i < count; i++) {
        std::string line;
        std::getline(file, line);
        lines.push_back(line);
    }
    player.getInventoryMut().deserialize(lines);

    return true;
}
```

**Note sur `file.ignore()` :** apres `file >> count`, le curseur de lecture
est juste apres le nombre, mais **avant** le retour a la ligne.
`file.ignore()` saute ce `\n` pour que le prochain `getline` lise la bonne ligne.

## Sauvegarder un chunk

Format du fichier `chunk_X_Y.sav` :

```
..TT..^^........    <- 16 lignes de 16 caracteres (terrain)
..T...^^........
.TT....^........
................
.......M........    (les entites ne sont PAS dans le terrain)
................
...?............
................
................
................
......!.........
................
................
................
..........:.....
................
3                   <- nombre d'entites
MONSTER 5 4 15 15 3 4 POTION Slime     <- entites serialisees
NPC 3 6 1 15 Sage|Bienvenue, voyageur.
ITEM 6 10 POTION 10 Potion de soin
```

### Implementation

```cpp
void SaveManager::saveChunk(const Chunk* chunk, const std::string& path) {
    std::string dir = path + "/chunks/";
    createSaveDirectories(dir);

    std::string filename = dir + "chunk_"
        + std::to_string(chunk->getChunkX()) + "_"
        + std::to_string(chunk->getChunkY()) + ".sav";

    std::ofstream file(filename);

    // Ecrire le terrain (16 lignes de 16 caracteres)
    for (int y = 0; y < CHUNK_SIZE; y++) {
        for (int x = 0; x < CHUNK_SIZE; x++) {
            file << tileToChar(chunk->getTile(x, y));
        }
        file << "\n";
    }

    // Compter les entites vivantes
    const auto& entities = chunk->getEntities();
    int aliveCount = 0;
    for (Entity* e : entities) {
        if (e->isAlive()) aliveCount++;
    }

    file << aliveCount << "\n";

    // Ecrire chaque entite
    for (Entity* e : entities) {
        if (e->isAlive()) {
            file << e->serialize() << "\n";
        }
    }
}
```

### Chargement d'un chunk

```cpp
Chunk* SaveManager::loadChunk(int cx, int cy, const std::string& path) {
    std::string filename = path + "/chunks/chunk_"
        + std::to_string(cx) + "_" + std::to_string(cy) + ".sav";

    std::ifstream file(filename);
    if (!file.is_open()) return nullptr;  // pas de sauvegarde

    Chunk* chunk = new Chunk(cx, cy);

    // Lire le terrain
    for (int y = 0; y < CHUNK_SIZE; y++) {
        std::string line;
        std::getline(file, line);
        for (int x = 0; x < CHUNK_SIZE && x < (int)line.size(); x++) {
            chunk->setTile(x, y, charToTile(line[x]));
        }
    }

    // Lire les entites
    int entityCount;
    file >> entityCount;
    file.ignore();

    for (int i = 0; i < entityCount; i++) {
        std::string line;
        std::getline(file, line);

        // Parser la ligne pour creer l'entite
        Entity* entity = parseEntityLine(line);
        if (entity != nullptr) {
            chunk->addEntity(entity);
        }
    }

    chunk->setModified(false);  // vient d'etre charge, pas modifie
    return chunk;
}
```

### Parsing d'une ligne d'entite

```cpp
Entity* SaveManager::parseEntityLine(const std::string& line) {
    std::istringstream iss(line);
    std::string type;
    iss >> type;

    if (type == "MONSTER") {
        int x, y, hp, maxHp, attack, range;
        std::string dropStr, name;
        iss >> x >> y >> hp >> maxHp >> attack >> range >> dropStr;
        std::getline(iss, name);
        // ... creer le Monster avec ces valeurs
    }
    else if (type == "ANIMAL") { ... }
    else if (type == "NPC") { ... }
    else if (type == "ITEM") { ... }

    return nullptr;
}
```

**`std::istringstream`** permet de parser une chaine comme si c'etait un fichier :
`iss >> x` lit le prochain nombre, `iss >> mot` lit le prochain mot.

## Creation des repertoires

```cpp
void SaveManager::createSaveDirectories(const std::string& path) {
#ifdef _WIN32
    _mkdir(path.c_str());
#else
    mkdir(path.c_str(), 0755);
#endif
}
```

## Flux complet de sauvegarde/chargement

### Sauvegarder (F5)

```
1. Game::saveGame()
2. SaveManager::saveSeed(seed)           -> saves/default/seed.sav
3. SaveManager::savePlayer(player)       -> saves/default/player.sav
4. Pour chaque chunk modifie :
   SaveManager::saveChunk(chunk)         -> saves/default/chunks/chunk_X_Y.sav
```

### Charger (menu "Charger")

```
1. Game::loadGame()
2. seed = SaveManager::loadSeed()        <- saves/default/seed.sav
3. world = new World(seed, path)         <- monde vide avec la bonne graine
4. SaveManager::loadPlayer(player)       <- saves/default/player.sav
5. World::updateChunkLoading() :
   a. Pour chaque chunk a charger :
      - Essayer SaveManager::loadChunk() <- depuis le disque
      - Si pas de fichier : generator.generateChunk()
                                          <- regenerer depuis la graine
```

## Fichiers crees dans ce chapitre

```
src/core/
  SaveManager.h / SaveManager.cpp
```

## Points cles a retenir

1. **Serialisation** : convertir un objet en texte pour l'ecrire dans un fichier.
2. **Deserialization** : reconstruire un objet a partir du texte lu.
3. On ne sauvegarde que les **chunks modifies** (optimisation majeure).
4. `std::istringstream` permet de parser une ligne mot par mot.
5. `file.ignore()` est necessaire apres `>>` avant un `getline()`.
6. Les repertoires sont crees avec `_mkdir` (Windows) ou `mkdir` (Unix).

[<- Chapitre precedent](11-boucle-de-jeu.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](13-mode-graphique.md)
