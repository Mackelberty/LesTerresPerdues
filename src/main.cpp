#include "Game.h"
#include "TextDisplay.h"
#include "TextInputManager.h"

// Si SFML est disponible, inclure le mode graphique
#ifdef HAS_SFML
    #include "GraphicalDisplay.h"
    #include "GraphicalInputManager.h"
    #include "SpriteManager.h"
#endif

#include <iostream>
#include <string>

/**
 * @brief Point d'entree du programme.
 *
 * Propose au joueur de choisir entre le mode terminal (texte)
 * et le mode graphique (SFML, si disponible).
 * En mode graphique, propose ensuite un choix de theme visuel
 * (medieval ou sci-fi) pour charger les sprites correspondants.
 */
int main() {
    int mode = 1;  // 1 = texte par defaut

#ifdef HAS_SFML
    // Proposer le choix du mode d'affichage
    std::cout << "================================================\n";
    std::cout << "         LES TERRES PERDUES\n";
    std::cout << "================================================\n\n";
    std::cout << "  Choisissez le mode d'affichage :\n\n";
    std::cout << "    1. Terminal (texte avec couleurs ANSI)\n";
    std::cout << "    2. Graphique (fenetre SFML avec tuiles)\n";
    std::cout << "\n  Votre choix [1/2] : ";

    std::string input;
    std::getline(std::cin, input);

    if (!input.empty() && input[0] == '2') {
        mode = 2;
    }
#endif

    // Creer les composants selon le mode choisi
    IDisplay* display = nullptr;
    IInputManager* inputManager = nullptr;

    if (mode == 1) {
        // --- Mode terminal ---
        display = new TextDisplay();
        inputManager = new TextInputManager();
    }
#ifdef HAS_SFML
    else {
        // --- Mode graphique SFML ---
        GraphicalDisplay* gfxDisplay = new GraphicalDisplay();
        gfxDisplay->init();

        // Choix du theme visuel (medieval ou sci-fi)
        GameTheme theme = gfxDisplay->showThemeMenu();
        gfxDisplay->loadTheme(theme);

        display = gfxDisplay;
        inputManager = new GraphicalInputManager(gfxDisplay->getWindow());
    }
#endif

    // Lancer le jeu avec les composants choisis
    Game game(display, inputManager);
    game.run();

    // Nettoyage
    delete display;
    delete inputManager;

    return 0;
}
