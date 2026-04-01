#include "Chunk.h"
#include "Entity.h"
#include <algorithm>

// ============================================================
// Implémentation de la classe Chunk
// ============================================================

Chunk::Chunk(int cx, int cy)
    : chunkX(cx), chunkY(cy), modified(false) {
    // Initialiser toutes les tuiles à GRASS par défaut
    for (int y = 0; y < CHUNK_SIZE; y++) {
        for (int x = 0; x < CHUNK_SIZE; x++) {
            tiles[y][x] = TileType::GRASS;
        }
    }
}

Chunk::~Chunk() {
    // Le chunk est propriétaire de ses entités : on les libère ici
    for (Entity* entity : entities) {
        delete entity;
    }
    entities.clear();
}

int Chunk::getChunkX() const { return chunkX; }
int Chunk::getChunkY() const { return chunkY; }
bool Chunk::isModified() const { return modified; }

TileType Chunk::getTile(int lx, int ly) const {
    if (lx < 0 || lx >= CHUNK_SIZE || ly < 0 || ly >= CHUNK_SIZE) {
        return TileType::GRASS;  // Valeur par défaut si hors limites
    }
    return tiles[ly][lx];
}

void Chunk::setTile(int lx, int ly, TileType type) {
    if (lx >= 0 && lx < CHUNK_SIZE && ly >= 0 && ly < CHUNK_SIZE) {
        tiles[ly][lx] = type;
        modified = true;
    }
}

void Chunk::addEntity(Entity* entity) {
    entities.push_back(entity);
    modified = true;
}

Entity* Chunk::removeEntity(Entity* entity) {
    auto it = std::find(entities.begin(), entities.end(), entity);
    if (it != entities.end()) {
        entities.erase(it);
        modified = true;
        return entity;  // L'appelant récupère la propriété
    }
    return nullptr;
}

void Chunk::deleteEntity(Entity* entity) {
    auto it = std::find(entities.begin(), entities.end(), entity);
    if (it != entities.end()) {
        delete *it;         // Libérer la mémoire
        entities.erase(it); // Retirer le pointeur de la liste
        modified = true;
    }
}

const std::vector<Entity*>& Chunk::getEntities() const { return entities; }
std::vector<Entity*>& Chunk::getEntities() { return entities; }

Entity* Chunk::getEntityAt(int worldX, int worldY) const {
    for (Entity* entity : entities) {
        if (entity->getX() == worldX &&
            entity->getY() == worldY &&
            entity->isAlive()) {
            return entity;
        }
    }
    return nullptr;
}

void Chunk::setModified(bool mod) { modified = mod; }
