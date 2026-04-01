#include "GraphicalInputManager.h"

// ============================================================
// Implémentation de la lecture d'événements SFML 3.x
// ============================================================

GraphicalInputManager::GraphicalInputManager(sf::RenderWindow& win)
    : window(win) {
}

Action GraphicalInputManager::getAction() {
    while (window.isOpen()) {
        // waitEvent retourne un std::optional<sf::Event> en SFML 3
        auto event = window.waitEvent();
        if (!event.has_value()) continue;

        // Fermeture de la fenêtre
        if (event->is<sf::Event::Closed>()) {
            return Action::QUIT;
        }

        // Touche pressée
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            switch (key->code) {
                // ZQSD (disposition française)
                case sf::Keyboard::Key::Z:     return Action::MOVE_UP;
                case sf::Keyboard::Key::S:     return Action::MOVE_DOWN;
                case sf::Keyboard::Key::Q:     return Action::MOVE_LEFT;
                case sf::Keyboard::Key::D:     return Action::MOVE_RIGHT;

                // Flèches directionnelles
                case sf::Keyboard::Key::Up:    return Action::MOVE_UP;
                case sf::Keyboard::Key::Down:  return Action::MOVE_DOWN;
                case sf::Keyboard::Key::Left:  return Action::MOVE_LEFT;
                case sf::Keyboard::Key::Right: return Action::MOVE_RIGHT;

                // Actions
                case sf::Keyboard::Key::I:      return Action::INVENTORY;
                case sf::Keyboard::Key::F5:     return Action::SAVE;
                case sf::Keyboard::Key::Escape: return Action::QUIT;

                default: break;
            }
        }
    }

    return Action::QUIT;
}
