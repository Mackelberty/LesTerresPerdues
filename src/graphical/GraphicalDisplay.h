#ifndef GRAPHICAL_DISPLAY_H
#define GRAPHICAL_DISPLAY_H

#include "IDisplay.h"
#include "Tile.h"
#include "SpriteManager.h"
#include <SFML/Graphics.hpp>
#include <string>

// ============================================================
// Affichage en mode graphique (SFML 3.x)
// ============================================================

/**
 * @brief Affichage du jeu dans une fenetre graphique avec SFML.
 *
 * Deux modes de rendu possibles :
 * - Avec sprites : utilise des feuilles de sprites (tilesets) selon
 *   le theme choisi (medieval ou sci-fi).
 * - Sans sprites (fallback) : dessine des carres colores avec des
 *   caracteres par-dessus, comme dans la version precedente.
 *
 * Un HUD en bas de la fenetre montre les stats du joueur.
 *
 * Cette classe possede la fenetre SFML (sf::RenderWindow).
 * Le GraphicalInputManager recoit une reference vers cette fenetre.
 */
class GraphicalDisplay : public IDisplay {
private:
    static const int TILE_PX = 20;  // Taille d'une tuile en pixels

    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded;

    int windowWidth;
    int windowHeight;

    SpriteManager sprites;  // Gestionnaire de sprites pour le theme

    bool loadFont();
    sf::Color getTileColor(TileType type) const;
    sf::Color getEntityColor(char symbol) const;
    void drawSymbol(int screenX, int screenY, char symbol, sf::Color color);
    void drawHUD(const Player& player, const std::string& message);
    void drawLegend(int hudY);

public:
    GraphicalDisplay();

    void init() override;
    void render(const World& world, const Player& player,
                const std::string& message) override;
    int showInventory(const Player& player) override;
    int showMainMenu() override;

    /**
     * @brief Affiche le menu de selection du theme graphique.
     * @return Le theme choisi par le joueur.
     */
    GameTheme showThemeMenu();

    /**
     * @brief Charge les sprites du theme choisi.
     * @param theme Le theme a utiliser.
     */
    void loadTheme(GameTheme theme);

    sf::RenderWindow& getWindow();
};

#endif // GRAPHICAL_DISPLAY_H
