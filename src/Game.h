#ifndef GAME_H
#define GAME_H

#include "World.h"
#include "Player.h"
#include "Display.h"
#include "InputManager.h"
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
 * Gère le cycle : afficher -> lire entrée -> traiter -> mettre à jour.
 */
class Game {
private:
    World* world;           // Le monde (alloué dynamiquement)
    Player* player;         // Le joueur (alloué dynamiquement)
    Display display;        // Gestionnaire d'affichage
    std::string savePath;   // Chemin de sauvegarde
    std::string message;    // Message affiché au joueur ce tour
    bool running;           // Le programme tourne encore
    bool gameOver;          // La partie en cours est terminée

    /**
     * @brief Traite un déplacement du joueur et les interactions résultantes.
     * @param dx Déplacement en X (-1, 0 ou 1).
     * @param dy Déplacement en Y (-1, 0 ou 1).
     */
    void handleMove(int dx, int dy);

    /**
     * @brief Gère un combat entre le joueur et un monstre.
     */
    void handleCombat(Monster* monster);

    /**
     * @brief Gère l'interaction avec un PNJ (dialogue, soin).
     */
    void handleNPCInteraction(NPC* npc);

    /**
     * @brief Gère le ramassage d'un objet par le joueur.
     */
    void handleItemPickup(Item* item);

    /**
     * @brief Met à jour le monde (déplacement des créatures, attaques).
     */
    void updateWorld();

    /**
     * @brief Sauvegarde la partie complète (joueur + monde).
     */
    void saveGame();

public:
    Game();
    ~Game();

    // Interdire la copie
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    /**
     * @brief Lance le jeu : affiche le menu puis entre dans la boucle de jeu.
     */
    void run();

    /**
     * @brief Crée une nouvelle partie avec un monde frais.
     */
    void newGame();

    /**
     * @brief Charge une partie depuis la sauvegarde.
     * @return true si le chargement a réussi.
     */
    bool loadGame();
};

#endif // GAME_H
