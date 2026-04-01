#ifndef SPRITE_MANAGER_H
#define SPRITE_MANAGER_H

#include "Tile.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <map>
#include <vector>

// ============================================================
// Gestionnaire de sprites pour les themes graphiques
// ============================================================

/**
 * @brief Theme visuel du jeu.
 */
enum class GameTheme {
    MEDIEVAL,   // Tileset DawnLike (fantasy medieval)
    SCIFI       // Tileset Kenney 1-Bit (science-fiction)
};

/**
 * @brief Identifiants de tous les sprites utilises dans le jeu.
 */
enum class SpriteId {
    // Terrain
    TERRAIN_GRASS,
    TERRAIN_FOREST,
    TERRAIN_MOUNTAIN,
    TERRAIN_WATER,
    TERRAIN_SAND,
    // Joueur
    PLAYER,
    // Monstres
    MONSTER_SLIME,
    MONSTER_WOLF,
    MONSTER_DRAGON,
    // Animaux
    ANIMAL_RABBIT,
    ANIMAL_DEER,
    ANIMAL_OTHER,
    // PNJ
    NPC,
    // Objets
    ITEM_POTION,
    ITEM_FOOD,
    ITEM_ARTIFACT,
    ITEM_WEAPON,

    COUNT  // Nombre total de sprites
};

/**
 * @brief Position d'un sprite dans une feuille de sprites (spritesheet).
 *
 * Chaque feuille est une grille reguliere de tuiles.
 * On repere un sprite par son fichier source et ses coordonnees
 * en nombre de tuiles (pas en pixels).
 */
struct SpriteLocation {
    std::string sheetFile;  // Nom du fichier PNG (relatif au dossier du theme)
    int tileX;              // Colonne dans la grille
    int tileY;              // Ligne dans la grille
    int tileSize;           // Taille d'une tuile en pixels (16 par defaut)
};

/**
 * @brief Charge et dessine les sprites selon le theme choisi.
 *
 * Le SpriteManager connait la position de chaque sprite dans
 * les feuilles de sprites. Il charge les textures SFML et
 * fournit une methode simple pour dessiner un sprite a l'ecran.
 *
 * Exemple d'utilisation :
 * @code
 *   SpriteManager sprites;
 *   sprites.loadTheme(GameTheme::MEDIEVAL);
 *   sprites.drawSprite(window, SpriteId::PLAYER, 100, 100, 20);
 * @endcode
 */
class SpriteManager {
private:
    std::string basePath;                           // Chemin vers le dossier du theme
    std::map<std::string, sf::Texture> sheets;      // Textures chargees (par fichier)
    std::map<SpriteId, SpriteLocation> spriteMap;   // Position de chaque sprite
    bool loaded;

    /** @brief Recherche le dossier assets/ dans les chemins possibles. */
    static std::string findAssetsPath();

    /** @brief Configure les positions des sprites pour le theme medieval. */
    void setupMedievalTheme();

    /** @brief Configure les positions des sprites pour le theme sci-fi. */
    void setupScifiTheme();

    /** @brief Charge une feuille de sprites depuis un fichier. */
    bool loadSheet(const std::string& filename);

public:
    SpriteManager();

    /**
     * @brief Charge toutes les textures du theme choisi.
     * @param theme Le theme a charger.
     * @return true si le chargement a reussi.
     */
    bool loadTheme(GameTheme theme);

    /**
     * @brief Dessine un sprite a une position donnee.
     * @param window Fenetre SFML de destination.
     * @param id Identifiant du sprite a dessiner.
     * @param x Position X en pixels a l'ecran.
     * @param y Position Y en pixels a l'ecran.
     * @param targetSize Taille souhaitee en pixels (le sprite sera redimensionne).
     */
    void drawSprite(sf::RenderWindow& window, SpriteId id,
                    float x, float y, float targetSize) const;

    /** @brief Indique si un theme a ete charge avec succes. */
    bool isLoaded() const;

    // --- Conversion depuis les types du jeu ---

    /** @brief Retourne le SpriteId correspondant a un type de terrain. */
    static SpriteId spriteForTile(TileType type);

    /** @brief Retourne le SpriteId correspondant au symbole d'une entite. */
    static SpriteId spriteForEntity(char symbol);
};

#endif // SPRITE_MANAGER_H
