#ifndef GRAPHICAL_DISPLAY_H
#define GRAPHICAL_DISPLAY_H

#include "IDisplay.h"
#include "Tile.h"
#include <SFML/Graphics.hpp>
#include <string>

// ============================================================
// Affichage en mode graphique (SFML 3.x)
// ============================================================

/**
 * @brief Affichage du jeu dans une fenêtre graphique avec SFML.
 *
 * Chaque tuile est représentée par un carré coloré de TILE_PX pixels.
 * Les entités sont affichées comme des caractères par-dessus les tuiles.
 * Un HUD en bas de la fenêtre montre les stats du joueur.
 *
 * Cette classe possède la fenêtre SFML (sf::RenderWindow).
 * Le GraphicalInputManager reçoit une référence vers cette fenêtre.
 */
class GraphicalDisplay : public IDisplay {
private:
    static const int TILE_PX = 20;  // Taille d'une tuile en pixels

    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded;

    int windowWidth;
    int windowHeight;

    bool loadFont();
    sf::Color getTileColor(TileType type) const;
    sf::Color getEntityColor(char symbol) const;
    void drawSymbol(int screenX, int screenY, char symbol, sf::Color color);
    void drawHUD(const Player& player, const std::string& message);

public:
    GraphicalDisplay();

    void init() override;
    void render(const World& world, const Player& player,
                const std::string& message) override;
    int showInventory(const Player& player) override;
    int showMainMenu() override;

    sf::RenderWindow& getWindow();
};

#endif // GRAPHICAL_DISPLAY_H
