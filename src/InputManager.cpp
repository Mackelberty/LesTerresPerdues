#include "InputManager.h"

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <cstdio>
#endif

// ============================================================
// Implémentation de la lecture clavier (multiplateforme)
// ============================================================

Action InputManager::getAction() {
#ifdef _WIN32
    // --- Version Windows ---
    int ch = _getch();

    // Les touches fléchées envoient un préfixe (0xE0 ou 0x00) puis un code
    if (ch == 0xE0 || ch == 0x00) {
        int arrow = _getch();
        switch (arrow) {
            case 72: return Action::MOVE_UP;      // Flèche haut
            case 80: return Action::MOVE_DOWN;     // Flèche bas
            case 75: return Action::MOVE_LEFT;     // Flèche gauche
            case 77: return Action::MOVE_RIGHT;    // Flèche droite
            case 63: return Action::SAVE;          // F5
            default: return Action::NONE;
        }
    }

    switch (ch) {
        case 'z': case 'Z': return Action::MOVE_UP;
        case 's': case 'S': return Action::MOVE_DOWN;
        case 'q': case 'Q': return Action::MOVE_LEFT;
        case 'd': case 'D': return Action::MOVE_RIGHT;
        case 'i': case 'I': return Action::INVENTORY;
        case 27:            return Action::QUIT;       // Échap
        default:            return Action::NONE;
    }

#else
    // --- Version Linux/Mac ---
    // Passer le terminal en mode "raw" pour lire touche par touche
    struct termios oldAttr, newAttr;
    tcgetattr(STDIN_FILENO, &oldAttr);
    newAttr = oldAttr;
    newAttr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newAttr);

    int ch = getchar();

    // Séquences d'échappement pour les flèches : ESC [ A/B/C/D
    if (ch == 27) {
        int next = getchar();
        if (next == '[') {
            int arrow = getchar();
            tcsetattr(STDIN_FILENO, TCSANOW, &oldAttr);
            switch (arrow) {
                case 'A': return Action::MOVE_UP;
                case 'B': return Action::MOVE_DOWN;
                case 'D': return Action::MOVE_LEFT;
                case 'C': return Action::MOVE_RIGHT;
                default:  return Action::NONE;
            }
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldAttr);
        return Action::QUIT;  // Échap seul
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldAttr);

    switch (ch) {
        case 'z': case 'Z': return Action::MOVE_UP;
        case 's': case 'S': return Action::MOVE_DOWN;
        case 'q': case 'Q': return Action::MOVE_LEFT;
        case 'd': case 'D': return Action::MOVE_RIGHT;
        case 'i': case 'I': return Action::INVENTORY;
        default:            return Action::NONE;
    }
#endif
}
