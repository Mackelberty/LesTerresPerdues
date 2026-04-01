#include "SpriteManager.h"
#include <filesystem>
#include <iostream>

// ============================================================
// Implementation du gestionnaire de sprites
// ============================================================

SpriteManager::SpriteManager() : loaded(false) {}

bool SpriteManager::isLoaded() const { return loaded; }

// ------------------------------------------------------------
// Recherche du dossier assets/
// ------------------------------------------------------------

std::string SpriteManager::findAssetsPath() {
    // Essayer plusieurs chemins relatifs selon l'endroit ou
    // l'executable est lance (racine du projet, build/, build/Debug/)
    std::vector<std::string> candidates = {
        "assets/",
        "../assets/",
        "../../assets/",
        "../../../assets/"
    };

    for (const std::string& path : candidates) {
        if (std::filesystem::exists(path + "themes/")) {
            return path;
        }
    }

    std::cerr << "[SpriteManager] Dossier assets/ introuvable.\n";
    return "";
}

// ------------------------------------------------------------
// Configuration du theme medieval (DawnLike 16x16)
// ------------------------------------------------------------

void SpriteManager::setupMedievalTheme() {
    basePath = findAssetsPath() + "themes/medieval/";
    spriteMap.clear();

    const int T = 16;  // Taille d'une tuile DawnLike

    // --- Terrain ---
    // Ground0.png : 8 colonnes x 7 lignes de tuiles de terrain
    spriteMap[SpriteId::TERRAIN_GRASS]    = {"Ground0.png",  2, 1, T};
    spriteMap[SpriteId::TERRAIN_SAND]     = {"Ground0.png",  6, 1, T};

    // Floor.png : 21 colonnes x 39 lignes de sols/murs
    // Ligne 1, col 4 = sol vert (herbe) ; col 7 = sol bleu (eau)
    spriteMap[SpriteId::TERRAIN_WATER]    = {"Floor.png",    4, 3, T};

    // Tree0.png : 12 colonnes x 36 lignes d'arbres
    spriteMap[SpriteId::TERRAIN_FOREST]   = {"Tree0.png",    1, 3, T};

    // Hill0.png : 16 colonnes x 18 lignes de collines
    spriteMap[SpriteId::TERRAIN_MOUNTAIN] = {"Hill0.png",    2, 1, T};

    // --- Joueur ---
    // Player0.png : 8 colonnes x 15 lignes, sprites par paires
    spriteMap[SpriteId::PLAYER]           = {"Player0.png",  0, 0, T};

    // --- Monstres ---
    spriteMap[SpriteId::MONSTER_SLIME]    = {"Slime0.png",   0, 0, T};
    spriteMap[SpriteId::MONSTER_WOLF]     = {"Dog0.png",     0, 2, T};
    spriteMap[SpriteId::MONSTER_DRAGON]   = {"Reptile0.png", 0, 8, T};

    // --- Animaux ---
    spriteMap[SpriteId::ANIMAL_RABBIT]    = {"Rodent0.png",     0, 0, T};
    spriteMap[SpriteId::ANIMAL_DEER]      = {"Quadraped0.png",  0, 3, T};
    spriteMap[SpriteId::ANIMAL_OTHER]     = {"Quadraped0.png",  0, 0, T};

    // --- PNJ ---
    spriteMap[SpriteId::NPC]              = {"Humanoid0.png",   0, 4, T};

    // --- Objets ---
    spriteMap[SpriteId::ITEM_POTION]      = {"Potion.png",   0, 0, T};
    spriteMap[SpriteId::ITEM_FOOD]        = {"Food.png",     0, 0, T};
    spriteMap[SpriteId::ITEM_ARTIFACT]    = {"Amulet.png",   0, 0, T};
    spriteMap[SpriteId::ITEM_WEAPON]      = {"ShortWep.png", 0, 1, T};
}

// ------------------------------------------------------------
// Configuration du theme sci-fi (Kenney 1-Bit Colored 16x16)
// ------------------------------------------------------------

void SpriteManager::setupScifiTheme() {
    basePath = findAssetsPath() + "themes/scifi/";
    spriteMap.clear();

    const int T = 16;  // Taille d'une tuile Kenney
    // tileset.png : 49 colonnes x 22 lignes, toutes les tuiles

    // --- Terrain ---
    // Tuiles de terrain sci-fi selectionnees dans la feuille Kenney
    spriteMap[SpriteId::TERRAIN_GRASS]    = {"tileset.png",  13, 4, T};
    spriteMap[SpriteId::TERRAIN_FOREST]   = {"tileset.png",   1, 0, T};
    spriteMap[SpriteId::TERRAIN_MOUNTAIN] = {"tileset.png",  11, 5, T};
    spriteMap[SpriteId::TERRAIN_WATER]    = {"tileset.png",  12, 2, T};
    spriteMap[SpriteId::TERRAIN_SAND]     = {"tileset.png",  13, 5, T};

    // --- Personnages ---
    spriteMap[SpriteId::PLAYER]           = {"tileset.png",  25, 5, T};
    spriteMap[SpriteId::MONSTER_SLIME]    = {"tileset.png",  27, 5, T};
    spriteMap[SpriteId::MONSTER_WOLF]     = {"tileset.png",  24, 7, T};
    spriteMap[SpriteId::MONSTER_DRAGON]   = {"tileset.png",  26, 7, T};
    spriteMap[SpriteId::ANIMAL_RABBIT]    = {"tileset.png",  29, 5, T};
    spriteMap[SpriteId::ANIMAL_DEER]      = {"tileset.png",  28, 5, T};
    spriteMap[SpriteId::ANIMAL_OTHER]     = {"tileset.png",  30, 5, T};
    spriteMap[SpriteId::NPC]              = {"tileset.png",  25, 7, T};

    // --- Objets ---
    spriteMap[SpriteId::ITEM_POTION]      = {"tileset.png",  41, 16, T};
    spriteMap[SpriteId::ITEM_FOOD]        = {"tileset.png",  33, 17, T};
    spriteMap[SpriteId::ITEM_ARTIFACT]    = {"tileset.png",  37,  9, T};
    spriteMap[SpriteId::ITEM_WEAPON]      = {"tileset.png",  38,  6, T};
}

// ------------------------------------------------------------
// Chargement d'une feuille de sprites
// ------------------------------------------------------------

bool SpriteManager::loadSheet(const std::string& filename) {
    // Ne pas recharger si deja en memoire
    if (sheets.find(filename) != sheets.end()) {
        return true;
    }

    std::string fullPath = basePath + filename;
    sf::Texture texture;
    if (!texture.loadFromFile(fullPath)) {
        std::cerr << "[SpriteManager] Impossible de charger : " << fullPath << "\n";
        return false;
    }

    sheets[filename] = std::move(texture);
    return true;
}

// ------------------------------------------------------------
// Chargement d'un theme complet
// ------------------------------------------------------------

bool SpriteManager::loadTheme(GameTheme theme) {
    loaded = false;
    sheets.clear();

    // Configurer les positions selon le theme
    if (theme == GameTheme::MEDIEVAL) {
        setupMedievalTheme();
    } else {
        setupScifiTheme();
    }

    // Charger chaque feuille de sprites referencee
    bool allLoaded = true;
    for (const auto& pair : spriteMap) {
        if (!loadSheet(pair.second.sheetFile)) {
            allLoaded = false;
        }
    }

    if (allLoaded) {
        loaded = true;
        std::cout << "[SpriteManager] Theme charge avec succes.\n";
    } else {
        std::cerr << "[SpriteManager] Certaines textures n'ont pas pu etre chargees.\n";
    }

    return allLoaded;
}

// ------------------------------------------------------------
// Dessin d'un sprite
// ------------------------------------------------------------

void SpriteManager::drawSprite(sf::RenderWindow& window, SpriteId id,
                                float x, float y, float targetSize) const {
    auto it = spriteMap.find(id);
    if (it == spriteMap.end()) return;

    const SpriteLocation& loc = it->second;

    auto sheetIt = sheets.find(loc.sheetFile);
    if (sheetIt == sheets.end()) return;

    // Extraire le rectangle du sprite dans la feuille
    sf::IntRect rect(
        sf::Vector2i(loc.tileX * loc.tileSize, loc.tileY * loc.tileSize),
        sf::Vector2i(loc.tileSize, loc.tileSize)
    );

    sf::Sprite sprite(sheetIt->second, rect);

    // Redimensionner pour remplir la tuile a l'ecran
    float scale = targetSize / (float)loc.tileSize;
    sprite.setScale(sf::Vector2f(scale, scale));
    sprite.setPosition(sf::Vector2f(x, y));

    window.draw(sprite);
}

// ------------------------------------------------------------
// Conversion type de terrain -> SpriteId
// ------------------------------------------------------------

SpriteId SpriteManager::spriteForTile(TileType type) {
    switch (type) {
        case TileType::GRASS:    return SpriteId::TERRAIN_GRASS;
        case TileType::FOREST:   return SpriteId::TERRAIN_FOREST;
        case TileType::MOUNTAIN: return SpriteId::TERRAIN_MOUNTAIN;
        case TileType::WATER:    return SpriteId::TERRAIN_WATER;
        case TileType::SAND:     return SpriteId::TERRAIN_SAND;
        default:                 return SpriteId::TERRAIN_GRASS;
    }
}

// ------------------------------------------------------------
// Conversion symbole d'entite -> SpriteId
// ------------------------------------------------------------

SpriteId SpriteManager::spriteForEntity(char symbol) {
    switch (symbol) {
        case '@': return SpriteId::PLAYER;
        case 'M': return SpriteId::MONSTER_SLIME;
        case 'W': return SpriteId::MONSTER_WOLF;
        case 'D': return SpriteId::MONSTER_DRAGON;
        case 'r': return SpriteId::ANIMAL_RABBIT;
        case 'C': return SpriteId::ANIMAL_DEER;
        case 'a': return SpriteId::ANIMAL_OTHER;
        case '?': return SpriteId::NPC;
        case '!': return SpriteId::ITEM_POTION;
        case '%': return SpriteId::ITEM_FOOD;
        case '*': return SpriteId::ITEM_ARTIFACT;
        case '/': return SpriteId::ITEM_WEAPON;
        default:  return SpriteId::NPC;
    }
}
