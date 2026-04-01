#include "World.h"
#include "Chunk.h"
#include "Entity.h"
#include "Creature.h"
#include "SaveManager.h"
#include "Utils.h"
#include <cmath>

// ============================================================
// Implémentation du monde infini
// ============================================================

World::World(unsigned int seed, const std::string& path)
    : generator(seed), savePath(path) {
}

World::~World() {
    // Libérer tous les chunks en mémoire
    for (auto& pair : chunks) {
        delete pair.second;
    }
    chunks.clear();
}

const ProceduralGenerator& World::getGenerator() const { return generator; }

void World::loadChunk(int cx, int cy) {
    auto key = std::make_pair(cx, cy);

    // Ne pas recharger un chunk déjà en mémoire
    if (chunks.find(key) != chunks.end()) return;

    // Essayer de charger depuis la sauvegarde (chunk modifié précédemment)
    Chunk* chunk = SaveManager::loadChunk(cx, cy, savePath);

    if (chunk == nullptr) {
        // Pas de sauvegarde : générer le chunk procéduralement
        chunk = generator.generateChunk(cx, cy);
    }

    chunks[key] = chunk;
}

void World::unloadChunk(int cx, int cy) {
    auto key = std::make_pair(cx, cy);
    auto it = chunks.find(key);
    if (it == chunks.end()) return;

    // Sauvegarder le chunk s'il a été modifié par le joueur
    if (it->second->isModified()) {
        SaveManager::saveChunk(it->second, savePath);
    }

    delete it->second;
    chunks.erase(it);
}

void World::updateChunkLoading(int playerX, int playerY) {
    // Calculer le chunk dans lequel se trouve le joueur
    int pcx = floorDiv(playerX, CHUNK_SIZE);
    int pcy = floorDiv(playerY, CHUNK_SIZE);

    // Charger les chunks dans le rayon de chargement
    for (int dy = -LOAD_RADIUS; dy <= LOAD_RADIUS; dy++) {
        for (int dx = -LOAD_RADIUS; dx <= LOAD_RADIUS; dx++) {
            loadChunk(pcx + dx, pcy + dy);
        }
    }

    // Identifier les chunks trop éloignés à décharger
    // (on ne peut pas modifier la map pendant l'itération)
    std::vector<std::pair<int,int>> toUnload;
    for (const auto& pair : chunks) {
        int cx = pair.first.first;
        int cy = pair.first.second;
        if (abs(cx - pcx) > UNLOAD_RADIUS || abs(cy - pcy) > UNLOAD_RADIUS) {
            toUnload.push_back(pair.first);
        }
    }

    for (const auto& key : toUnload) {
        unloadChunk(key.first, key.second);
    }
}

TileType World::getTile(int worldX, int worldY) const {
    int cx = floorDiv(worldX, CHUNK_SIZE);
    int cy = floorDiv(worldY, CHUNK_SIZE);
    auto it = chunks.find(std::make_pair(cx, cy));

    if (it == chunks.end()) return TileType::GRASS;

    int lx = positiveMod(worldX, CHUNK_SIZE);
    int ly = positiveMod(worldY, CHUNK_SIZE);
    return it->second->getTile(lx, ly);
}

Entity* World::getEntityAt(int worldX, int worldY) const {
    int cx = floorDiv(worldX, CHUNK_SIZE);
    int cy = floorDiv(worldY, CHUNK_SIZE);
    auto it = chunks.find(std::make_pair(cx, cy));

    if (it == chunks.end()) return nullptr;
    return it->second->getEntityAt(worldX, worldY);
}

void World::removeEntity(Entity* entity) {
    int cx = floorDiv(entity->getX(), CHUNK_SIZE);
    int cy = floorDiv(entity->getY(), CHUNK_SIZE);
    auto it = chunks.find(std::make_pair(cx, cy));

    if (it != chunks.end()) {
        it->second->deleteEntity(entity);
    }
}

void World::updateCreatures(int playerX, int playerY) {
    for (auto& pair : chunks) {
        Chunk* chunk = pair.second;

        for (Entity* entity : chunk->getEntities()) {
            if (!entity->isAlive()) continue;

            // Seules les créatures (monstres et animaux) se déplacent
            if (entity->getType() != EntityType::MONSTER &&
                entity->getType() != EntityType::ANIMAL) {
                continue;
            }

            Creature* creature = dynamic_cast<Creature*>(entity);
            if (creature == nullptr) continue;

            int dx = 0, dy = 0;
            creature->getNextMove(playerX, playerY, dx, dy);

            if (dx == 0 && dy == 0) continue;

            int newX = creature->getX() + dx;
            int newY = creature->getY() + dy;

            // Ne pas se déplacer sur le joueur
            if (newX == playerX && newY == playerY) continue;

            // Vérifier que la destination est libre et traversable
            if (isWalkable(getTile(newX, newY)) &&
                getEntityAt(newX, newY) == nullptr) {
                creature->setPosition(newX, newY);
                chunk->setModified(true);
            }
        }
    }
}

std::vector<Entity*> World::getMonstersAdjacentTo(int x, int y) const {
    std::vector<Entity*> result;

    // Vérifier les 4 directions (haut, bas, gauche, droite)
    int directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    for (int i = 0; i < 4; i++) {
        Entity* entity = getEntityAt(x + directions[i][0], y + directions[i][1]);
        if (entity != nullptr &&
            entity->getType() == EntityType::MONSTER &&
            entity->isAlive()) {
            result.push_back(entity);
        }
    }

    return result;
}

void World::saveAllChunks() {
    for (auto& pair : chunks) {
        if (pair.second->isModified()) {
            SaveManager::saveChunk(pair.second, savePath);
        }
    }
}
