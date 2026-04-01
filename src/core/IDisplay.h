#ifndef IDISPLAY_H
#define IDISPLAY_H

#include <string>

class World;
class Player;

// ============================================================
// Interface abstraite d'affichage
// ============================================================

/**
 * @brief Interface pour les différents modes d'affichage du jeu.
 *
 * Cette interface permet d'utiliser le polymorphisme pour basculer
 * entre l'affichage terminal (TextDisplay) et l'affichage graphique
 * (GraphicalDisplay) sans modifier le code du jeu.
 *
 * C'est un exemple concret du principe "ouvert/fermé" : on peut
 * ajouter un nouveau mode d'affichage sans toucher au code existant.
 */
class IDisplay {
public:
    virtual ~IDisplay() {}

    /**
     * @brief Initialise le système d'affichage.
     */
    virtual void init() = 0;

    /**
     * @brief Affiche le monde centré sur le joueur avec l'interface.
     * @param world Le monde à afficher.
     * @param player Le joueur (centre de la vue et stats).
     * @param message Message contextuel (combat, ramassage, etc.).
     */
    virtual void render(const World& world, const Player& player,
                        const std::string& message) = 0;

    /**
     * @brief Affiche l'inventaire et attend le choix du joueur.
     * @param player Le joueur dont on affiche l'inventaire.
     * @return L'index de l'objet choisi (0-8), ou -1 si annulé.
     */
    virtual int showInventory(const Player& player) = 0;

    /**
     * @brief Affiche le menu principal et attend le choix du joueur.
     * @return 1=Nouvelle partie, 2=Charger, 3=Quitter.
     */
    virtual int showMainMenu() = 0;
};

#endif // IDISPLAY_H
