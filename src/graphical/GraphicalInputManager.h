#ifndef GRAPHICAL_INPUT_MANAGER_H
#define GRAPHICAL_INPUT_MANAGER_H

#include "IInputManager.h"
#include <SFML/Graphics.hpp>

// ============================================================
// Entrées clavier en mode graphique (SFML)
// ============================================================

/**
 * @brief Lecture des entrées via les événements SFML.
 *
 * Attend qu'une touche soit pressée dans la fenêtre SFML
 * et la convertit en action de jeu. Gère aussi la fermeture
 * de la fenêtre (bouton X = QUIT).
 *
 * Cette classe ne possède PAS la fenêtre : elle utilise une
 * référence vers la fenêtre détenue par GraphicalDisplay.
 */
class GraphicalInputManager : public IInputManager {
private:
    sf::RenderWindow& window;  // Référence vers la fenêtre SFML

public:
    /**
     * @brief Constructeur.
     * @param win Référence vers la fenêtre SFML du GraphicalDisplay.
     */
    GraphicalInputManager(sf::RenderWindow& win);

    Action getAction() override;
};

#endif // GRAPHICAL_INPUT_MANAGER_H
