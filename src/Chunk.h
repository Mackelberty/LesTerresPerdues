#ifndef CHUNK_H
#define CHUNK_H

#include "Tile.h"
#include "Utils.h"
#include <vector>

class Entity;  // Déclaration anticipée (définie dans Entity.h)

// ============================================================
// Chunk : un morceau du monde (16x16 tuiles)
// ============================================================

/**
 * @brief Un morceau du monde de taille CHUNK_SIZE x CHUNK_SIZE.
 *
 * Le monde infini est divisé en chunks. Chaque chunk contient :
 * - Une grille de tuiles (le terrain)
 * - Une liste d'entités (monstres, objets, PNJ...)
 *
 * Les chunks sont chargés et déchargés dynamiquement autour du joueur.
 * Un chunk est "modifié" quand une entité est ajoutée/retirée ou qu'une
 * tuile est changée. Seuls les chunks modifiés sont sauvegardés sur disque.
 *
 * Coordonnées :
 * - (chunkX, chunkY) : position du chunk dans la grille mondiale
 * - (lx, ly) : coordonnées locales dans le chunk [0, CHUNK_SIZE)
 * - Coordonnée mondiale = chunkX * CHUNK_SIZE + lx
 */
class Chunk {
private:
    int chunkX;     // Coordonnée X du chunk dans la grille mondiale
    int chunkY;     // Coordonnée Y du chunk dans la grille mondiale

    TileType tiles[CHUNK_SIZE][CHUNK_SIZE];  // Grille de terrain [y][x]

    // Le chunk est PROPRIÉTAIRE de ses entités (les libère dans le destructeur)
    std::vector<Entity*> entities;

    bool modified;  // true si le chunk a été modifié depuis la dernière sauvegarde

public:
    Chunk(int cx, int cy);

    /**
     * @brief Destructeur - libère la mémoire de toutes les entités.
     *
     * Le chunk possède ses entités via des pointeurs bruts (new/delete).
     * Quand le chunk est détruit, toutes ses entités sont supprimées.
     * C'est la gestion de mémoire "Rule of Three" en action.
     */
    ~Chunk();

    // Interdire la copie (le chunk possède des pointeurs)
    // Si on copiait un chunk, deux chunks possèderaient les mêmes entités
    // et le destructeur les supprimerait deux fois (double free).
    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;

    // Accesseurs
    int getChunkX() const;
    int getChunkY() const;
    bool isModified() const;

    /**
     * @brief Accède à une tuile par ses coordonnées locales.
     * @param lx Coordonnée locale X [0, CHUNK_SIZE).
     * @param ly Coordonnée locale Y [0, CHUNK_SIZE).
     * @return Le type de terrain à cette position.
     */
    TileType getTile(int lx, int ly) const;
    void setTile(int lx, int ly, TileType type);

    /**
     * @brief Ajoute une entité au chunk (transfert de propriété).
     * Après cet appel, le chunk est responsable de la mémoire de l'entité.
     */
    void addEntity(Entity* entity);

    /**
     * @brief Retire une entité sans la supprimer de la mémoire.
     * L'appelant récupère la propriété du pointeur.
     */
    Entity* removeEntity(Entity* entity);

    /**
     * @brief Supprime une entité du chunk ET libère sa mémoire.
     */
    void deleteEntity(Entity* entity);

    const std::vector<Entity*>& getEntities() const;
    std::vector<Entity*>& getEntities();

    /**
     * @brief Cherche une entité vivante à une position mondiale donnée.
     * @return L'entité trouvée, ou nullptr si aucune.
     */
    Entity* getEntityAt(int worldX, int worldY) const;

    void setModified(bool mod);
};

#endif // CHUNK_H
