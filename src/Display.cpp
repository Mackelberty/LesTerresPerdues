#include "Display.h"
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

Display::Display() {}

void Display::init() const {
#ifdef _WIN32
    // Activer le support des codes ANSI dans le terminal Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    // Configurer la console pour UTF-8
    SetConsoleOutputCP(65001);
#endif
}

void Display::clearScreen() const {
    // Code ANSI : effacer l'écran et placer le curseur en haut à gauche
    std::cout << "\033[2J\033[H";
}

std::string Display::getColorCode(char c) const {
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
        default:                        return "\033[0m";    // Couleur par defaut
    }
}

void Display::render(const World& world, const Player& player,
                     const std::string& message) const {
    clearScreen();

    int halfW = VIEW_WIDTH / 2;
    int halfH = VIEW_HEIGHT / 2;
    int px = player.getX();
    int py = player.getY();

    // --- Titre ---
    std::cout << "\033[1m  === Les Terres Perdues ===\033[0m\n\n";

    // --- Carte du monde ---
    for (int dy = -halfH; dy <= halfH; dy++) {
        std::cout << "  ";
        for (int dx = -halfW; dx <= halfW; dx++) {
            int wx = px + dx;
            int wy = py + dy;

            char displayChar;

            if (dx == 0 && dy == 0) {
                // Le joueur est toujours au centre
                displayChar = '@';
            } else {
                // Vérifier s'il y a une entité visible
                Entity* entity = world.getEntityAt(wx, wy);
                if (entity != nullptr && entity->isAlive()) {
                    displayChar = entity->getSymbol();
                } else {
                    // Sinon, afficher le terrain
                    displayChar = tileToChar(world.getTile(wx, wy));
                }
            }

            // Afficher le caractère avec sa couleur
            std::cout << getColorCode(displayChar) << displayChar << "\033[0m";
        }
        std::cout << "\n";
    }

    // --- Interface utilisateur ---
    std::cout << "\n  PV: ";

    // Barre de vie graphique
    int barLength = 20;
    int filled = 0;
    if (player.getMaxHP() > 0) {
        filled = (player.getHP() * barLength) / player.getMaxHP();
    }
    std::cout << "\033[31m";
    for (int i = 0; i < barLength; i++) {
        std::cout << (i < filled ? "#" : "-");
    }
    std::cout << "\033[0m ";
    std::cout << player.getHP() << "/" << player.getMaxHP();
    std::cout << "  ATQ: " << player.getTotalAttack();
    std::cout << "  Artefacts: " << player.getInventory().countArtifacts()
              << "/" << ARTIFACTS_TO_WIN << "\n";

    // --- Message de jeu ---
    if (!message.empty()) {
        std::cout << "\n  \033[1m" << message << "\033[0m\n";
    }

    // --- Controles ---
    std::cout << "\n  [Z/Q/S/D] Deplacer  [I] Inventaire  [F5] Sauvegarder  [Echap] Quitter\n";
}

int Display::showInventory(const Player& player) const {
    clearScreen();

    const std::vector<InventoryItem>& items = player.getInventory().getItems();

    std::cout << "\033[1m  === Inventaire ===\033[0m\n\n";

    if (items.empty()) {
        std::cout << "  (vide)\n";
    } else {
        for (int i = 0; i < (int)items.size(); i++) {
            std::cout << "  " << (i + 1) << ". ";

            // Afficher le type entre crochets
            switch (items[i].type) {
                case ItemType::POTION:   std::cout << "[Potion] "; break;
                case ItemType::FOOD:     std::cout << "[Nourriture] "; break;
                case ItemType::ARTIFACT: std::cout << "[Artefact] "; break;
                case ItemType::WEAPON:   std::cout << "[Arme] "; break;
            }

            std::cout << items[i].name;

            // Afficher l'effet pour les consommables
            if (items[i].type == ItemType::POTION || items[i].type == ItemType::FOOD) {
                std::cout << " (+" << items[i].value << " PV)";
            }
            std::cout << "\n";
        }
    }

    std::cout << "\n  [1-9] Utiliser un objet  [Autre touche] Retour\n";

    // Attendre une touche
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

    if (c >= '1' && c <= '9') {
        return (c - '1');  // Convertir '1'-'9' en index 0-8
    }
    return -1;  // Annulé
}

int Display::showMainMenu() const {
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
