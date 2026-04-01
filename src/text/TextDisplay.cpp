#include "TextDisplay.h"
#include "World.h"
#include "Player.h"
#include "Chunk.h"
#include "Entity.h"
#include "Utils.h"
#include <iostream>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <cstdio>
#endif

// ============================================================
// Implémentation de l'affichage terminal
// ============================================================

TextDisplay::TextDisplay() {}

void TextDisplay::init() {
#ifdef _WIN32
    // Activer les codes ANSI sur le terminal Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleOutputCP(65001);
#endif
}

void TextDisplay::clearScreen() const {
    std::cout << "\033[2J\033[H";
}

std::string TextDisplay::getColorCode(char c) const {
    switch (c) {
        case 'T':                       return "\033[32m";   // Vert - foret
        case '~':                       return "\033[34m";   // Bleu - eau
        case '^':                       return "\033[90m";   // Gris - montagne
        case ':':                       return "\033[33m";   // Jaune - sable
        case '@':                       return "\033[95m";   // Magenta vif - joueur
        case 'M': case 'D': case 'W':  return "\033[31m";   // Rouge - monstres
        case '?':                       return "\033[36m";   // Cyan - PNJ
        case '!': case '*':
        case '%': case '/':             return "\033[93m";   // Jaune vif - objets
        case 'r': case 'C': case 'a':  return "\033[33m";   // Jaune - animaux
        default:                        return "\033[0m";
    }
}

void TextDisplay::render(const World& world, const Player& player,
                         const std::string& message) {
    clearScreen();

    int halfW = VIEW_WIDTH / 2;
    int halfH = VIEW_HEIGHT / 2;
    int px = player.getX();
    int py = player.getY();

    std::cout << "\033[1m  === Les Terres Perdues (Terminal) ===\033[0m\n\n";

    for (int dy = -halfH; dy <= halfH; dy++) {
        std::cout << "  ";
        for (int dx = -halfW; dx <= halfW; dx++) {
            int wx = px + dx;
            int wy = py + dy;
            char displayChar;

            if (dx == 0 && dy == 0) {
                displayChar = '@';
            } else {
                Entity* entity = world.getEntityAt(wx, wy);
                if (entity != nullptr && entity->isAlive()) {
                    displayChar = entity->getSymbol();
                } else {
                    displayChar = tileToChar(world.getTile(wx, wy));
                }
            }

            std::cout << getColorCode(displayChar) << displayChar << "\033[0m";
        }
        std::cout << "\n";
    }

    // Barre de vie
    std::cout << "\n  PV: ";
    int barLength = 20;
    int filled = 0;
    if (player.getMaxHP() > 0) {
        filled = (player.getHP() * barLength) / player.getMaxHP();
    }
    std::cout << "\033[31m";
    for (int i = 0; i < barLength; i++) {
        std::cout << (i < filled ? "#" : "-");
    }
    std::cout << "\033[0m " << player.getHP() << "/" << player.getMaxHP();
    std::cout << "  ATQ: " << player.getTotalAttack();
    std::cout << "  Artefacts: " << player.getInventory().countArtifacts()
              << "/" << ARTIFACTS_TO_WIN << "\n";

    if (!message.empty()) {
        std::cout << "\n  \033[1m" << message << "\033[0m\n";
    }

    std::cout << "\n  [Z/Q/S/D] Deplacer  [I] Inventaire  [F5] Sauvegarder  [Echap] Quitter\n";
}

int TextDisplay::showInventory(const Player& player) {
    clearScreen();
    const std::vector<InventoryItem>& items = player.getInventory().getItems();

    std::cout << "\033[1m  === Inventaire ===\033[0m\n\n";

    if (items.empty()) {
        std::cout << "  (vide)\n";
    } else {
        for (int i = 0; i < (int)items.size(); i++) {
            std::cout << "  " << (i + 1) << ". ";
            switch (items[i].type) {
                case ItemType::POTION:   std::cout << "[Potion] "; break;
                case ItemType::FOOD:     std::cout << "[Nourriture] "; break;
                case ItemType::ARTIFACT: std::cout << "[Artefact] "; break;
                case ItemType::WEAPON:   std::cout << "[Arme] "; break;
            }
            std::cout << items[i].name;
            if (items[i].type == ItemType::POTION || items[i].type == ItemType::FOOD) {
                std::cout << " (+" << items[i].value << " PV)";
            }
            std::cout << "\n";
        }
    }

    std::cout << "\n  [1-9] Utiliser un objet  [Autre touche] Retour\n";

#ifdef _WIN32
    char c = _getch();
#else
    struct termios oldAttr, newAttr;
    tcgetattr(STDIN_FILENO, &oldAttr);
    newAttr = oldAttr;
    newAttr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newAttr);
    char c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldAttr);
#endif

    if (c >= '1' && c <= '9') return (c - '1');
    return -1;
}

int TextDisplay::showMainMenu() {
    clearScreen();
    std::cout << "\033[1m\n";
    std::cout << "    ================================================\n";
    std::cout << "              LES TERRES PERDUES\n";
    std::cout << "    ================================================\n";
    std::cout << "\033[0m\n";
    std::cout << "    Un monde infini vous attend...\n\n";
    std::cout << "    1. Nouvelle partie\n";
    std::cout << "    2. Charger la sauvegarde\n";
    std::cout << "    3. Quitter\n";
    std::cout << "\n    Votre choix : ";

#ifdef _WIN32
    char c = _getch();
#else
    struct termios oldAttr, newAttr;
    tcgetattr(STDIN_FILENO, &oldAttr);
    newAttr = oldAttr;
    newAttr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newAttr);
    char c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldAttr);
#endif

    std::cout << c << "\n";
    if (c == '1') return 1;
    if (c == '2') return 2;
    if (c == '3') return 3;
    return 0;
}
