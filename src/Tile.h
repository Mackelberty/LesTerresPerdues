#ifndef TILE_H
#define TILE_H

// ============================================================
// Types de terrain du monde
// ============================================================

/**
 * @brief Types de terrain possibles dans le monde.
 *
 * Chaque type de terrain a un caractère d'affichage et une propriété
 * de traversabilité. Les montagnes et l'eau bloquent le passage.
 */
enum class TileType {
    GRASS,      // Herbe - terrain de base, traversable
    FOREST,     // Forêt - traversable, peut contenir des ressources
    MOUNTAIN,   // Montagne - infranchissable
    WATER,      // Eau - infranchissable
    SAND        // Sable - traversable, terrain désertique
};

/**
 * @brief Vérifie si un type de terrain est traversable par le joueur.
 * @param type Le type de terrain à vérifier.
 * @return true si le terrain est traversable, false sinon.
 */
inline bool isWalkable(TileType type) {
    return type != TileType::MOUNTAIN && type != TileType::WATER;
}

/**
 * @brief Retourne le caractère d'affichage pour un type de terrain.
 * @param type Le type de terrain.
 * @return Le caractère représentant ce terrain dans le terminal.
 */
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

/**
 * @brief Convertit un caractère en type de terrain (pour le chargement).
 * @param c Le caractère représentant un terrain.
 * @return Le type de terrain correspondant.
 */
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
