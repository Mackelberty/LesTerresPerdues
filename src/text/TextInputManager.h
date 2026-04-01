#ifndef TEXT_INPUT_MANAGER_H
#define TEXT_INPUT_MANAGER_H

#include "IInputManager.h"

// ============================================================
// Entrées clavier en mode terminal
// ============================================================

/**
 * @brief Lecture des touches clavier via le terminal.
 *
 * Utilise _getch() sur Windows et le mode raw termios sur Linux/Mac.
 * Supporte ZQSD (disposition française) et les flèches directionnelles.
 */
class TextInputManager : public IInputManager {
public:
    Action getAction() override;
};

#endif // TEXT_INPUT_MANAGER_H
