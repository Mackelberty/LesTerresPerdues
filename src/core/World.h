#ifndef WORLD_H
#define WORLD_H

#include "ProceduralGenerator.h"
#include "Tile.h"
#include <map>
#include <utility>
#include <vector>
#include <string>

class Chunk;
class Entity;

// ============================================================
// Gestionnaire du monde infini
// ============================================================

/**
 * @brief Gestionnaire du monde infini par chunks.
 *
 * Le monde est divisé en chunks de CHUNK_SIZE x CHUNK_SIZE tuiles.
 * Seuls les chunks proches du joueur sont chargés en mémoire.
 * Quand le joueur se déplace, de nouveaux chunks sont chargés
 * et les chunks éloignés sont déchargés (et sauvegardés si modifiés).
 *
 * Le World est propriétaire de tous les chunks chargés.
 */
class World {
private:
    // Chunks chargés, indexés par (chunkX, chunkY)
    std::map<std::pair<int,int>, Chunk*> chunks;

    ProceduralGenerator generator;
    std::string savePath;   // Chemin du dossier de sauvegarde

    /**
     * @brief Charge ou génère un chunk à la position donnée.
     * Tente d'abord de charger depuis la sauvegarde (SaveManager),
     * puis génère via le ProceduralGenerator si pas de sauvegarde.
     */
    void loadChunk(int cx, int cy);

    /**
     * @brief Décharge un chunk (sauvegarde si modifié, puis libère la mémoire).
     */
    void unloadChunk(int cx, int cy);

public:
    World(unsigned int seed, const std::string& savePath);

    /**
     * @brief Destructeur - libère tous les chunks chargés.
     */
    ~World();

    // Interdire la copie
    World(const World&) = delete;
    World& operator=(const World&) = delete;

    const ProceduralGenerator& getGenerator() const;

    /**
     * @brief Met à jour les chunks chargés autour du joueur.
     *
     * Charge les chunks dans un rayon de LOAD_RADIUS et décharge
     * ceux au-delà de UNLOAD_RADIUS.
     */
    void updateChunkLoading(int playerX, int playerY);

    /**
     * @brief Retourne le type de terrain à une position mondiale.
     */
    TileType getTile(int worldX, int worldY) const;

    /**
     * @brief Cherche une entité vivante à une position mondiale.
     * @return L'entité, ou nullptr si rien à cette position.
     */
    Entity* getEntityAt(int worldX, int worldY) const;

    /**
     * @brief Supprime une entité du monde et libère sa mémoire.
     */
    void removeEntity(Entity* entity);

    /**
     * @brief Met à jour toutes les créatures dans les chunks chargés.
     * Les monstres se rapprochent du joueur, les animaux fuient.
     */
    void updateCreatures(int playerX, int playerY);

    /**
     * @brief Retourne les monstres adjacents (distance 1) à une position.
     */
    std::vector<Entity*> getMonstersAdjacentTo(int x, int y) const;

    /**
     * @brief Sauvegarde tous les chunks modifiés sur le disque.
     */
    void saveAllChunks();
};

#endif // WORLD_H
