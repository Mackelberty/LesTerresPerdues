#include "SaveManager.h"
#include "Chunk.h"
#include "Player.h"
#include "Entity.h"
#include "Monster.h"
#include "Animal.h"
#include "NPC.h"
#include "Item.h"
#include "Utils.h"
#include <fstream>
#include <sstream>
#include <vector>

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(path) _mkdir((path).c_str())
#else
    #include <sys/stat.h>
    #define MKDIR(path) mkdir((path).c_str(), 0755)
#endif

// ============================================================
// Implémentation du SaveManager
// ============================================================

void SaveManager::createSaveDirectories(const std::string& savePath) {
    // Créer les dossiers un par un (pas de création récursive en C++ standard)
    MKDIR(std::string("saves"));
    MKDIR(savePath);
    MKDIR(savePath + "/chunks");
}

/**
 * @brief Construit le nom de fichier pour un chunk.
 */
static std::string chunkFilename(int cx, int cy, const std::string& savePath) {
    return savePath + "/chunks/chunk_" + std::to_string(cx)
         + "_" + std::to_string(cy) + ".sav";
}

// -----------------------------------------------------------
// Sauvegarde / chargement d'un chunk
// -----------------------------------------------------------

void SaveManager::saveChunk(Chunk* chunk, const std::string& savePath) {
    createSaveDirectories(savePath);

    std::string filename = chunkFilename(chunk->getChunkX(),
                                          chunk->getChunkY(), savePath);
    std::ofstream file(filename);
    if (!file.is_open()) return;

    // Écrire le terrain (CHUNK_SIZE lignes de CHUNK_SIZE caractères)
    for (int y = 0; y < CHUNK_SIZE; y++) {
        for (int x = 0; x < CHUNK_SIZE; x++) {
            file << tileToChar(chunk->getTile(x, y));
        }
        file << "\n";
    }

    // Compter les entités vivantes
    int aliveCount = 0;
    for (Entity* e : chunk->getEntities()) {
        if (e->isAlive()) aliveCount++;
    }

    // Écrire les entités (une par ligne, format défini par serialize())
    file << aliveCount << "\n";
    for (Entity* entity : chunk->getEntities()) {
        if (entity->isAlive()) {
            file << entity->serialize() << "\n";
        }
    }

    file.close();
    chunk->setModified(false);
}

Chunk* SaveManager::loadChunk(int cx, int cy, const std::string& savePath) {
    std::string filename = chunkFilename(cx, cy, savePath);
    std::ifstream file(filename);
    if (!file.is_open()) return nullptr;  // Pas de sauvegarde pour ce chunk

    Chunk* chunk = new Chunk(cx, cy);

    // Lire le terrain
    for (int y = 0; y < CHUNK_SIZE; y++) {
        std::string line;
        if (!std::getline(file, line)) {
            delete chunk;
            return nullptr;  // Fichier corrompu
        }
        for (int x = 0; x < CHUNK_SIZE && x < (int)line.size(); x++) {
            chunk->setTile(x, y, charToTile(line[x]));
        }
    }

    // Lire les entités
    int entityCount = 0;
    file >> entityCount;
    file.ignore();  // Ignorer le retour à la ligne après le nombre

    for (int i = 0; i < entityCount; i++) {
        std::string line;
        if (!std::getline(file, line)) break;

        std::istringstream iss(line);
        std::string entityType;
        iss >> entityType;

        if (entityType == "MONSTER") {
            int px, py, hp, maxHp, atk, range;
            std::string dropStr, name;
            iss >> px >> py >> hp >> maxHp >> atk >> range >> dropStr;
            std::getline(iss, name);
            if (!name.empty() && name[0] == ' ') name = name.substr(1);

            Monster* m = new Monster(px, py, name, maxHp, atk, range,
                                     stringToItemType(dropStr));
            // Restaurer les PV actuels (le monstre a peut-être été blessé)
            int damage = maxHp - hp;
            if (damage > 0) m->takeDamage(damage);
            chunk->addEntity(m);

        } else if (entityType == "ANIMAL") {
            int px, py, hp, maxHp, fleeR;
            std::string name;
            iss >> px >> py >> hp >> maxHp >> fleeR;
            std::getline(iss, name);
            if (!name.empty() && name[0] == ' ') name = name.substr(1);

            Animal* a = new Animal(px, py, name, maxHp, fleeR);
            int damage = maxHp - hp;
            if (damage > 0) a->takeDamage(damage);
            chunk->addEntity(a);

        } else if (entityType == "NPC") {
            int px, py, healAmount;
            std::string healStr, rest;
            iss >> px >> py >> healStr >> healAmount;
            std::getline(iss, rest);
            if (!rest.empty() && rest[0] == ' ') rest = rest.substr(1);

            // Séparer nom et dialogue avec le caractère '|'
            size_t sep = rest.find('|');
            std::string name = (sep != std::string::npos) ? rest.substr(0, sep) : rest;
            std::string dialogue = (sep != std::string::npos) ? rest.substr(sep + 1) : "";

            chunk->addEntity(new NPC(px, py, name, dialogue,
                                     healStr == "1", healAmount));

        } else if (entityType == "ITEM") {
            int px, py, value;
            std::string typeStr, name;
            iss >> px >> py >> typeStr >> value;
            std::getline(iss, name);
            if (!name.empty() && name[0] == ' ') name = name.substr(1);

            chunk->addEntity(new Item(px, py, stringToItemType(typeStr),
                                      name, value));
        }
    }

    // Le chunk chargé depuis une sauvegarde n'est pas "modifié"
    chunk->setModified(false);
    file.close();
    return chunk;
}

// -----------------------------------------------------------
// Sauvegarde / chargement du joueur
// -----------------------------------------------------------

void SaveManager::savePlayer(const Player& player, const std::string& savePath) {
    createSaveDirectories(savePath);

    std::string filename = savePath + "/player.sav";
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << player.serialize();
    file.close();
}

bool SaveManager::loadPlayer(Player& player, const std::string& savePath) {
    std::string filename = savePath + "/player.sav";
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    int px, py, hp, maxHp, baseAttack, weaponBonus;
    file >> px >> py;
    file >> hp >> maxHp;
    file >> baseAttack >> weaponBonus;

    // Restaurer l'état du joueur
    player.loadState(px, py, hp, maxHp, baseAttack, weaponBonus);

    // Charger l'inventaire
    int itemCount;
    file >> itemCount;
    file.ignore();

    std::vector<std::string> itemLines;
    for (int i = 0; i < itemCount; i++) {
        std::string line;
        if (std::getline(file, line)) {
            itemLines.push_back(line);
        }
    }
    player.getInventory().deserialize(itemLines);

    file.close();
    return true;
}

// -----------------------------------------------------------
// Sauvegarde / chargement de la graine
// -----------------------------------------------------------

void SaveManager::saveSeed(unsigned int seed, const std::string& savePath) {
    createSaveDirectories(savePath);

    std::string filename = savePath + "/seed.sav";
    std::ofstream file(filename);
    if (!file.is_open()) return;

    file << seed << "\n";
    file.close();
}

unsigned int SaveManager::loadSeed(const std::string& savePath) {
    std::string filename = savePath + "/seed.sav";
    std::ifstream file(filename);
    if (!file.is_open()) return 0;

    unsigned int seed = 0;
    file >> seed;
    file.close();
    return seed;
}

// -----------------------------------------------------------
// Utilitaires
// -----------------------------------------------------------

bool SaveManager::saveExists(const std::string& savePath) {
    std::ifstream file(savePath + "/player.sav");
    return file.is_open();
}
