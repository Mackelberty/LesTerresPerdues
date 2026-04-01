#ifndef DISPLAY_H
#define DISPLAY_H

#include <string>

class World;
class Player;

// ============================================================
// Affichage terminal du jeu
// ============================================================

/**
 * @brief Gestionnaire d'affichage terminal.
 *
 * Affiche le monde visible autour du joueur, l'interface utilisateur
 * (PV, attaque, artefacts) et les messages de jeu.
 * Utilise des codes d'échappement ANSI pour les couleurs.
 */
class Display {
private:
    /**
     * @brief Efface l'écran du terminal avec un code ANSI.
     */
    void clearScreen() const;

    /**
     * @brief Retourne le code couleur ANSI pour un caractère donné.
     * @param c Le caractère à colorier.
     * @return La séquence ANSI correspondante.
     */
    std::string getColorCode(char c) const;

public:
    Display();

    /**
     * @brief Initialise le terminal (active les codes ANSI sur Windows).
     */
    void init() const;

    /**
     * @brief Affiche le monde centré sur le joueur avec l'interface.
     * @param world Le monde à afficher.
     * @param player Le joueur (centre de la vue).
     * @param message Message à afficher au joueur (combat, ramassage, etc.).
     */
    void render(const World& world, const Player& player,
                const std::string& message) const;

    /**
     * @brief Affiche l'écran d'inventaire et attend un choix.
     * @param player Le joueur dont on affiche l'inventaire.
     * @return L'index de l'objet choisi (0-8), ou -1 si annulé.
     */
    int showInventory(const Player& player) const;

    /**
     * @brief Affiche le menu principal et attend un choix.
     * @return 1=Nouvelle partie, 2=Charger, 3=Quitter.
     */
    int showMainMenu() const;
};

#endif // DISPLAY_H
