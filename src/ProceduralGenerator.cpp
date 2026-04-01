#include "ProceduralGenerator.h"
#include "Chunk.h"
#include "Monster.h"
#include "Animal.h"
#include "NPC.h"
#include "Item.h"
#include "Utils.h"

// ============================================================
// Implémentation du générateur procédural
// ============================================================

ProceduralGenerator::ProceduralGenerator(unsigned int s) : seed(s) {}

unsigned int ProceduralGenerator::getSeed() const { return seed; }

unsigned int ProceduralGenerator::hash(int x, int y, unsigned int extraSeed) const {
    // Fonction de hachage inspirée des "integer hash functions" classiques.
    // On décale les coordonnées de 100000 pour éviter les problèmes autour de 0.
    unsigned int h = seed ^ extraSeed;
    h ^= (unsigned int)(x + 100000) * 374761393u;
    h ^= (unsigned int)(y + 100000) * 668265263u;
    h ^= (h >> 13);
    h *= 1274126177u;
    h ^= (h >> 16);
    return h;
}

float ProceduralGenerator::noise(int x, int y, unsigned int extraSeed) const {
    // Convertir le hash en valeur flottante entre 0.0 et 1.0
    return (float)(hash(x, y, extraSeed) & 0xFFFF) / 65535.0f;
}

float ProceduralGenerator::smoothNoise(int x, int y, int gridSize,
                                        unsigned int extraSeed) const {
    // Coordonnées de la cellule dans la grille grossière
    // floorDiv est nécessaire pour les coordonnées négatives
    int gx = floorDiv(x, gridSize);
    int gy = floorDiv(y, gridSize);

    // Valeurs de bruit aux quatre coins de la cellule
    float c00 = noise(gx,     gy,     extraSeed);  // Coin haut-gauche
    float c10 = noise(gx + 1, gy,     extraSeed);  // Coin haut-droit
    float c01 = noise(gx,     gy + 1, extraSeed);  // Coin bas-gauche
    float c11 = noise(gx + 1, gy + 1, extraSeed);  // Coin bas-droit

    // Position relative dans la cellule [0.0, 1.0)
    float fx = (float)(x - gx * gridSize) / (float)gridSize;
    float fy = (float)(y - gy * gridSize) / (float)gridSize;

    // Interpolation bilinéaire : mélange des 4 coins
    float top    = c00 + (c10 - c00) * fx;     // Interpolation sur le bord haut
    float bottom = c01 + (c11 - c01) * fx;     // Interpolation sur le bord bas
    return top + (bottom - top) * fy;           // Interpolation verticale
}

Chunk* ProceduralGenerator::generateChunk(int chunkX, int chunkY) const {
    Chunk* chunk = new Chunk(chunkX, chunkY);

    // -------------------------------------------------------
    // 1. Génération du terrain
    // -------------------------------------------------------
    for (int ly = 0; ly < CHUNK_SIZE; ly++) {
        for (int lx = 0; lx < CHUNK_SIZE; lx++) {
            // Convertir les coordonnées locales en coordonnées mondiales
            int wx = chunkX * CHUNK_SIZE + lx;
            int wy = chunkY * CHUNK_SIZE + ly;

            // Deux couches de bruit pour deux propriétés du terrain
            float elevation = smoothNoise(wx, wy, 10, 0);       // Altitude
            float moisture  = smoothNoise(wx, wy, 12, 99999);   // Humidité

            // Déterminer le type de terrain selon les seuils
            TileType tile;
            if (elevation < 0.25f) {
                tile = TileType::WATER;       // Zones basses = eau
            } else if (elevation > 0.78f) {
                tile = TileType::MOUNTAIN;    // Zones hautes = montagnes
            } else if (moisture > 0.60f) {
                tile = TileType::FOREST;      // Zones humides = forêts
            } else if (moisture < 0.30f) {
                tile = TileType::SAND;        // Zones sèches = désert
            } else {
                tile = TileType::GRASS;       // Le reste = plaines
            }

            chunk->setTile(lx, ly, tile);
        }
    }

    // -------------------------------------------------------
    // 2. Génération des entités
    // -------------------------------------------------------
    // Le nombre d'entités dépend d'un hash du chunk (0 à 4)
    unsigned int chunkHash = hash(chunkX, chunkY, 12345);
    int entityCount = (chunkHash % 5);

    for (int i = 0; i < entityCount; i++) {
        // Hash unique pour chaque entité du chunk
        unsigned int eHash = hash(chunkX * 100 + i, chunkY * 100 + i, 54321);

        // Position locale dans le chunk
        int lx = eHash % CHUNK_SIZE;
        int ly = (eHash / CHUNK_SIZE) % CHUNK_SIZE;
        int wx = chunkX * CHUNK_SIZE + lx;
        int wy = chunkY * CHUNK_SIZE + ly;

        // Ne pas placer d'entité sur un terrain infranchissable
        if (!isWalkable(chunk->getTile(lx, ly))) {
            continue;
        }

        // Type d'entité déterminé par le hash (tirage sur 100)
        int typeRoll = eHash % 100;

        if (typeRoll < 30) {
            // --- Monstre (30% de chance) ---
            int monsterKind = (eHash / 100) % 3;
            if (monsterKind == 0) {
                chunk->addEntity(new Monster(wx, wy, "Slime", 8, 3, 5, ItemType::POTION));
            } else if (monsterKind == 1) {
                chunk->addEntity(new Monster(wx, wy, "Loup", 12, 5, 6, ItemType::FOOD));
            } else {
                chunk->addEntity(new Monster(wx, wy, "Dragon", 20, 8, 7, ItemType::WEAPON));
            }
        } else if (typeRoll < 50) {
            // --- Animal (20% de chance) ---
            int animalKind = (eHash / 100) % 2;
            if (animalKind == 0) {
                chunk->addEntity(new Animal(wx, wy, "Lapin", 3, 4));
            } else {
                chunk->addEntity(new Animal(wx, wy, "Cerf", 6, 5));
            }
        } else if (typeRoll < 60) {
            // --- PNJ (10% de chance) ---
            int npcKind = (eHash / 100) % 2;
            if (npcKind == 0) {
                chunk->addEntity(new NPC(wx, wy, "Sage",
                    "Bienvenue, voyageur. Je peux soigner vos blessures.",
                    true, 15));
            } else {
                chunk->addEntity(new NPC(wx, wy, "Marchand",
                    "Les artefacts anciens sont caches dans les plaines...",
                    false, 0));
            }
        } else if (typeRoll < 80) {
            // --- Objet (20% de chance) ---
            int itemKind = (eHash / 100) % 3;
            if (itemKind == 0) {
                chunk->addEntity(new Item(wx, wy, ItemType::POTION, "Potion", 10));
            } else if (itemKind == 1) {
                chunk->addEntity(new Item(wx, wy, ItemType::FOOD, "Baies", 5));
            } else {
                chunk->addEntity(new Item(wx, wy, ItemType::WEAPON, "Epee", 3));
            }
        }
        // typeRoll >= 80 : rien n'apparaît (20% de chance)
    }

    // -------------------------------------------------------
    // 3. Artefacts rares (environ 1 chunk sur 8)
    // -------------------------------------------------------
    unsigned int artifactHash = hash(chunkX, chunkY, 77777);
    if (artifactHash % 8 == 0) {
        int lx = (artifactHash / 8) % CHUNK_SIZE;
        int ly = (artifactHash / 128) % CHUNK_SIZE;
        int wx = chunkX * CHUNK_SIZE + lx;
        int wy = chunkY * CHUNK_SIZE + ly;

        if (isWalkable(chunk->getTile(lx, ly))) {
            chunk->addEntity(new Item(wx, wy, ItemType::ARTIFACT,
                                      "Artefact Ancien", 0));
        }
    }

    // Le chunk est fraîchement généré, pas encore "modifié" par le joueur
    chunk->setModified(false);

    return chunk;
}
