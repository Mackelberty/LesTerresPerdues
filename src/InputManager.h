#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

// ============================================================
// Gestion des entrées clavier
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
 * @brief Gestionnaire des entrées clavier.
 *
 * Lit une touche du clavier et la convertit en action de jeu.
 * Supporte les touches ZQSD (disposition française) et les flèches directionnelles.
 */
class InputManager {
public:
    /**
     * @brief Lit une touche et retourne l'action correspondante.
     *
     * Cette fonction est bloquante : elle attend que le joueur
     * appuie sur une touche avant de retourner.
     *
     * @return L'action correspondant à la touche pressée.
     */
    static Action getAction();
};

#endif // INPUT_MANAGER_H
