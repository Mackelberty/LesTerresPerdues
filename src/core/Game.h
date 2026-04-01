#ifndef GAME_H
#define GAME_H

#include "World.h"
#include "Player.h"
#include "IDisplay.h"
#include "IInputManager.h"
#include <string>

class Monster;
class NPC;
class Item;

// ============================================================
// Classe principale du jeu
// ============================================================

/**
 * @brief Classe principale gérant la boucle de jeu.
 *
 * Orchestre tous les composants : monde, joueur, affichage, entrées.
 * Grâce aux interfaces IDisplay et IInputManager, le jeu fonctionne
 * de la même manière en mode terminal ou en mode graphique.
 *
 * Le Game ne possède PAS l'affichage ni l'input (ce sont des pointeurs
 * non-propriétaires). C'est main() qui les crée et les détruit.
 */
class Game {
private:
    World* world;               // Le monde (propriété du Game)
    Player* player;             // Le joueur (propriété du Game)
    IDisplay* display;          // Affichage (NON propriétaire)
    IInputManager* inputManager; // Entrées (NON propriétaire)
    std::string savePath;
    std::string message;        // Message affiché ce tour
    bool running;
    bool gameOver;

    void handleMove(int dx, int dy);
    void handleCombat(Monster* monster);
    void handleNPCInteraction(NPC* npc);
    void handleItemPickup(Item* item);
    void updateWorld();
    void saveGame();

public:
    /**
     * @brief Constructeur.
     * @param disp Pointeur vers l'affichage (non propriétaire).
     * @param input Pointeur vers le gestionnaire d'entrées (non propriétaire).
     */
    Game(IDisplay* disp, IInputManager* input);
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void run();
    void newGame();
    bool loadGame();
};

#endif // GAME_H
