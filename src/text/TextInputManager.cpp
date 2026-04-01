#include "TextInputManager.h"

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <cstdio>
#endif

// ============================================================
// Implémentation de la lecture clavier terminal
// ============================================================

Action TextInputManager::getAction() {
#ifdef _WIN32
    int ch = _getch();

    if (ch == 0xE0 || ch == 0x00) {
        int arrow = _getch();
        switch (arrow) {
            case 72: return Action::MOVE_UP;
            case 80: return Action::MOVE_DOWN;
            case 75: return Action::MOVE_LEFT;
            case 77: return Action::MOVE_RIGHT;
            case 63: return Action::SAVE;       // F5
            default: return Action::NONE;
        }
    }

    switch (ch) {
        case 'z': case 'Z': return Action::MOVE_UP;
        case 's': case 'S': return Action::MOVE_DOWN;
        case 'q': case 'Q': return Action::MOVE_LEFT;
        case 'd': case 'D': return Action::MOVE_RIGHT;
        case 'i': case 'I': return Action::INVENTORY;
        case 27:            return Action::QUIT;
        default:            return Action::NONE;
    }

#else
    struct termios oldAttr, newAttr;
    tcgetattr(STDIN_FILENO, &oldAttr);
    newAttr = oldAttr;
    newAttr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newAttr);

    int ch = getchar();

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
        return Action::QUIT;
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
