#ifndef IINPUT_MANAGER_H
#define IINPUT_MANAGER_H

// ============================================================
// Interface abstraite de gestion des entrées
// ============================================================

/**
 * @brief Actions possibles du joueur.
 */
enum class Action {
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT,
    INVENTORY,
    SAVE,
    QUIT,
    NONE
};

/**
 * @brief Interface pour les différents modes de saisie.
 *
 * Permet de basculer entre la saisie clavier terminal (TextInputManager)
 * et la saisie via événements SFML (GraphicalInputManager).
 */
class IInputManager {
public:
    virtual ~IInputManager() {}

    /**
     * @brief Lit une entrée utilisateur et retourne l'action correspondante.
     * Cette méthode est bloquante : elle attend une action valide.
     * @return L'action choisie par le joueur.
     */
    virtual Action getAction() = 0;
};

#endif // IINPUT_MANAGER_H
