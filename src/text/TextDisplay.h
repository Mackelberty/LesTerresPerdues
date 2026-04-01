#ifndef TEXT_DISPLAY_H
#define TEXT_DISPLAY_H

#include "IDisplay.h"
#include <string>

// ============================================================
// Affichage en mode terminal (texte)
// ============================================================

/**
 * @brief Affichage du jeu dans le terminal avec des caractères ASCII/UTF-8.
 *
 * Utilise des codes d'échappement ANSI pour les couleurs.
 * Fonctionne sur Windows (Terminal moderne) et Linux/Mac.
 */
class TextDisplay : public IDisplay {
private:
    void clearScreen() const;
    std::string getColorCode(char c) const;

public:
    TextDisplay();

    void init() override;
    void render(const World& world, const Player& player,
                const std::string& message) override;
    int showInventory(const Player& player) override;
    int showMainMenu() override;
};

#endif // TEXT_DISPLAY_H
