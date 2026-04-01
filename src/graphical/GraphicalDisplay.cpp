#include "GraphicalDisplay.h"
#include "World.h"
#include "Player.h"
#include "Entity.h"
#include "Tile.h"
#include "Utils.h"
#include <vector>
#include <string>

// ============================================================
// Implémentation de l'affichage graphique SFML 3.x
// ============================================================

GraphicalDisplay::GraphicalDisplay()
    : fontLoaded(false), windowWidth(0), windowHeight(0) {
}

bool GraphicalDisplay::loadFont() {
    // Essayer plusieurs chemins de polices courants selon l'OS
    std::vector<std::string> paths = {
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/cour.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/TTF/DejaVuSansMono.ttf",
        "/System/Library/Fonts/Menlo.ttc",
        "/System/Library/Fonts/Monaco.dfont"
    };

    for (const std::string& path : paths) {
        if (font.openFromFile(path)) {
            return true;
        }
    }
    return false;
}

void GraphicalDisplay::init() {
    windowWidth = VIEW_WIDTH * TILE_PX;
    windowHeight = (VIEW_HEIGHT + 5) * TILE_PX;  // +5 lignes pour le HUD

    window.create(sf::VideoMode(sf::Vector2u(windowWidth, windowHeight)),
                  "Les Terres Perdues",
                  sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(30);

    fontLoaded = loadFont();
}

sf::Color GraphicalDisplay::getTileColor(TileType type) const {
    switch (type) {
        case TileType::GRASS:    return sf::Color(60, 140, 60);
        case TileType::FOREST:   return sf::Color(20, 80, 20);
        case TileType::MOUNTAIN: return sf::Color(120, 110, 100);
        case TileType::WATER:    return sf::Color(40, 80, 180);
        case TileType::SAND:     return sf::Color(200, 180, 100);
        default:                 return sf::Color(50, 50, 50);
    }
}

sf::Color GraphicalDisplay::getEntityColor(char symbol) const {
    switch (symbol) {
        case '@':                       return sf::Color(220, 100, 255);
        case 'M': case 'D': case 'W':  return sf::Color(220, 50, 50);
        case 'r': case 'C': case 'a':  return sf::Color(200, 170, 50);
        case '?':                       return sf::Color(50, 220, 220);
        case '!': case '%':
        case '/': case '*':             return sf::Color(255, 230, 50);
        default:                        return sf::Color::White;
    }
}

void GraphicalDisplay::drawSymbol(int screenX, int screenY,
                                   char symbol, sf::Color color) {
    if (!fontLoaded) {
        // Pas de police : dessiner un carré coloré
        sf::RectangleShape shape(sf::Vector2f(
            sf::Vector2(TILE_PX - 4, TILE_PX - 4)));
        shape.setPosition(sf::Vector2f(
            (float)screenX + 2, (float)screenY + 2));
        shape.setFillColor(color);
        window.draw(shape);
        return;
    }

    sf::Text text(font, std::string(1, symbol), TILE_PX - 4);
    text.setFillColor(color);

    // Centrer dans la tuile
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition(sf::Vector2f(
        screenX + (TILE_PX - bounds.size.x) / 2.0f - bounds.position.x,
        screenY + (TILE_PX - bounds.size.y) / 2.0f - bounds.position.y - 2
    ));
    window.draw(text);
}

void GraphicalDisplay::drawHUD(const Player& player,
                                const std::string& message) {
    int hudY = VIEW_HEIGHT * TILE_PX;

    // Fond du HUD
    sf::RectangleShape hudBg(sf::Vector2f((float)windowWidth, 5.0f * TILE_PX));
    hudBg.setPosition(sf::Vector2f(0, (float)hudY));
    hudBg.setFillColor(sf::Color(20, 20, 30));
    window.draw(hudBg);

    // Barre de vie - fond
    int barWidth = 200;
    int barHeight = 16;
    int barX = 10;
    int barY = hudY + 10;

    sf::RectangleShape barBg(sf::Vector2f((float)barWidth, (float)barHeight));
    barBg.setPosition(sf::Vector2f((float)barX, (float)barY));
    barBg.setFillColor(sf::Color(60, 20, 20));
    window.draw(barBg);

    // Barre de vie - remplissage
    int filled = 0;
    if (player.getMaxHP() > 0) {
        filled = (player.getHP() * barWidth) / player.getMaxHP();
    }
    sf::RectangleShape barFill(sf::Vector2f((float)filled, (float)barHeight));
    barFill.setPosition(sf::Vector2f((float)barX, (float)barY));
    barFill.setFillColor(sf::Color(200, 50, 50));
    window.draw(barFill);

    if (fontLoaded) {
        // Texte stats
        sf::Text hpText(font,
            "PV: " + std::to_string(player.getHP())
            + "/" + std::to_string(player.getMaxHP())
            + "   ATQ: " + std::to_string(player.getTotalAttack())
            + "   Artefacts: "
            + std::to_string(player.getInventory().countArtifacts())
            + "/" + std::to_string(ARTIFACTS_TO_WIN),
            14);
        hpText.setFillColor(sf::Color::White);
        hpText.setPosition(sf::Vector2f(
            (float)(barX + barWidth + 15), (float)(barY - 2)));
        window.draw(hpText);

        // Message
        if (!message.empty()) {
            sf::Text msgText(font, message, 13);
            msgText.setFillColor(sf::Color(255, 255, 150));
            msgText.setPosition(sf::Vector2f(
                10.0f, (float)(barY + barHeight + 8)));
            window.draw(msgText);
        }

        // Controles
        sf::Text ctrlText(font,
            "[ZQSD/Fleches] Deplacer  [I] Inventaire  "
            "[F5] Sauvegarder  [Echap] Quitter", 11);
        ctrlText.setFillColor(sf::Color(150, 150, 150));
        ctrlText.setPosition(sf::Vector2f(
            10.0f, (float)(hudY + 5 * TILE_PX - 18)));
        window.draw(ctrlText);
    }
}

void GraphicalDisplay::render(const World& world, const Player& player,
                               const std::string& message) {
    window.clear(sf::Color::Black);

    int halfW = VIEW_WIDTH / 2;
    int halfH = VIEW_HEIGHT / 2;
    int px = player.getX();
    int py = player.getY();

    sf::RectangleShape tile(sf::Vector2f(TILE_PX, TILE_PX));

    for (int dy = -halfH; dy <= halfH; dy++) {
        for (int dx = -halfW; dx <= halfW; dx++) {
            int wx = px + dx;
            int wy = py + dy;
            int screenX = (dx + halfW) * TILE_PX;
            int screenY = (dy + halfH) * TILE_PX;

            // Tuile de terrain
            tile.setPosition(sf::Vector2f((float)screenX, (float)screenY));
            tile.setFillColor(getTileColor(world.getTile(wx, wy)));
            window.draw(tile);

            // Entité ou joueur
            if (dx == 0 && dy == 0) {
                drawSymbol(screenX, screenY, '@', getEntityColor('@'));
            } else {
                Entity* entity = world.getEntityAt(wx, wy);
                if (entity != nullptr && entity->isAlive()) {
                    char sym = entity->getSymbol();
                    drawSymbol(screenX, screenY, sym, getEntityColor(sym));
                }
            }
        }
    }

    drawHUD(player, message);
    window.display();
}

int GraphicalDisplay::showInventory(const Player& player) {
    const std::vector<InventoryItem>& items = player.getInventory().getItems();

    while (window.isOpen()) {
        window.clear(sf::Color(20, 20, 40));

        if (fontLoaded) {
            sf::Text title(font, "=== Inventaire ===", 28);
            title.setFillColor(sf::Color::White);
            title.setStyle(sf::Text::Bold);
            title.setPosition(sf::Vector2f(
                windowWidth / 2.0f - title.getGlobalBounds().size.x / 2.0f, 30));
            window.draw(title);

            if (items.empty()) {
                sf::Text empty(font, "(vide)", 20);
                empty.setFillColor(sf::Color(150, 150, 150));
                empty.setPosition(sf::Vector2f(windowWidth / 2.0f - 30.0f, 100));
                window.draw(empty);
            } else {
                for (int i = 0; i < (int)items.size(); i++) {
                    std::string label = std::to_string(i + 1) + ". ";
                    switch (items[i].type) {
                        case ItemType::POTION:   label += "[Potion] "; break;
                        case ItemType::FOOD:     label += "[Nourriture] "; break;
                        case ItemType::ARTIFACT: label += "[Artefact] "; break;
                        case ItemType::WEAPON:   label += "[Arme] "; break;
                    }
                    label += items[i].name;
                    if (items[i].type == ItemType::POTION ||
                        items[i].type == ItemType::FOOD) {
                        label += " (+" + std::to_string(items[i].value) + " PV)";
                    }

                    sf::Text itemText(font, label, 18);
                    itemText.setFillColor(sf::Color(220, 220, 180));
                    itemText.setPosition(sf::Vector2f(60, 90.0f + i * 30.0f));
                    window.draw(itemText);
                }
            }

            sf::Text hint(font, "[1-9] Utiliser   [Autre] Retour", 14);
            hint.setFillColor(sf::Color(120, 120, 120));
            hint.setPosition(sf::Vector2f(60, (float)(windowHeight - 40)));
            window.draw(hint);
        }

        window.display();

        // Attendre une touche
        auto event = window.waitEvent();
        if (!event.has_value()) continue;

        if (event->is<sf::Event::Closed>()) return -1;

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code >= sf::Keyboard::Key::Num1 &&
                key->code <= sf::Keyboard::Key::Num9) {
                return (int)key->code - (int)sf::Keyboard::Key::Num1;
            }
            return -1;  // Toute autre touche = retour
        }
    }
    return -1;
}

int GraphicalDisplay::showMainMenu() {
    while (window.isOpen()) {
        window.clear(sf::Color(15, 15, 35));

        if (fontLoaded) {
            sf::Text title(font, "LES TERRES PERDUES", 36);
            title.setFillColor(sf::Color(255, 220, 100));
            title.setStyle(sf::Text::Bold);
            title.setPosition(sf::Vector2f(
                windowWidth / 2.0f - title.getGlobalBounds().size.x / 2.0f, 60));
            window.draw(title);

            sf::Text sub(font, "Un monde infini vous attend...", 16);
            sub.setFillColor(sf::Color(150, 150, 180));
            sub.setPosition(sf::Vector2f(
                windowWidth / 2.0f - sub.getGlobalBounds().size.x / 2.0f, 120));
            window.draw(sub);

            std::string options[] = {
                "1. Nouvelle partie",
                "2. Charger la sauvegarde",
                "3. Quitter"
            };
            for (int i = 0; i < 3; i++) {
                sf::Text opt(font, options[i], 22);
                opt.setFillColor(sf::Color::White);
                opt.setPosition(sf::Vector2f(windowWidth / 2.0f - 120.0f,
                                              200.0f + i * 50.0f));
                window.draw(opt);
            }
        }

        window.display();

        auto event = window.waitEvent();
        if (!event.has_value()) continue;

        if (event->is<sf::Event::Closed>()) return 3;

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Num1) return 1;
            if (key->code == sf::Keyboard::Key::Num2) return 2;
            if (key->code == sf::Keyboard::Key::Num3) return 3;
            if (key->code == sf::Keyboard::Key::Escape) return 3;
        }
    }
    return 3;
}

sf::RenderWindow& GraphicalDisplay::getWindow() {
    return window;
}
