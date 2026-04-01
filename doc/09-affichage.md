# Chapitre 9 - L'affichage (interface + mode texte)

[<- Chapitre precedent](08-monde.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](10-entrees.md)

## Objectif

Creer l'interface abstraite d'affichage et sa premiere implementation (terminal).
Le jeu pourra etre rendu dans le terminal avec des caracteres ASCII et des couleurs.

## L'interface IDisplay

L'interface definit le **contrat** que tout systeme d'affichage doit respecter.
La classe `Game` utilise uniquement cette interface, jamais les classes concretes.

Creez `src/core/IDisplay.h` :

```cpp
#ifndef IDISPLAY_H
#define IDISPLAY_H

#include <string>

// Declarations anticipees (forward declarations)
// On declare que ces classes existent, sans inclure leurs headers.
// Cela evite les dependances circulaires.
class World;
class Player;

class IDisplay {
public:
    virtual ~IDisplay() {}

    // Initialiser le systeme d'affichage
    virtual void init() = 0;

    // Dessiner l'etat du jeu (monde + joueur + message)
    virtual void render(const World& world, const Player& player,
                        const std::string& message) = 0;

    // Afficher l'inventaire et retourner l'index choisi (-1 si annule)
    virtual int showInventory(const Player& player) = 0;

    // Afficher le menu principal et retourner le choix (1, 2 ou 3)
    virtual int showMainMenu() = 0;
};

#endif
```

### Pourquoi des declarations anticipees ?

```cpp
class World;   // "cette classe existe, je ne detaille pas maintenant"
class Player;
```

Cela evite d'inclure `World.h` et `Player.h` dans l'interface.
Comme les parametres sont des **references** (`const World&`), le compilateur
n'a pas besoin de connaitre la taille de ces classes ici.

Les `.cpp` qui implementent `IDisplay` incluront les headers complets.

## L'affichage terminal : TextDisplay

### Initialisation (couleurs ANSI sur Windows)

```cpp
void TextDisplay::init() {
#ifdef _WIN32
    // Sur Windows, les codes ANSI ne sont pas actives par defaut
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    SetConsoleOutputCP(65001);  // UTF-8
#endif
}
```

### Nettoyage de l'ecran

```cpp
void TextDisplay::clearScreen() const {
    std::cout << "\033[2J\033[H";
}
```

`\033[2J` efface tout l'ecran. `\033[H` place le curseur en haut a gauche.
Ce sont des **codes d'echappement ANSI**, un standard reconnu par la plupart
des terminaux modernes.

### Couleurs ANSI

Les codes ANSI permettent de colorer le texte dans le terminal :

```cpp
std::string TextDisplay::getColorCode(char symbol) const {
    switch (symbol) {
        case 'T':                       return "\033[32m";   // vert
        case '~':                       return "\033[34m";   // bleu
        case '^':                       return "\033[90m";   // gris
        case ':':                       return "\033[33m";   // jaune
        case '@':                       return "\033[95m";   // magenta
        case 'M': case 'W': case 'D':  return "\033[31m";   // rouge
        case 'r': case 'C': case 'a':  return "\033[33m";   // jaune
        case '?':                       return "\033[36m";   // cyan
        case '!': case '%':
        case '/': case '*':             return "\033[93m";   // jaune vif
        default:                        return "\033[0m";    // reset
    }
}
```

**Format d'un code ANSI :** `\033[XXm` ou `XX` est le numero de couleur.

| Code | Couleur |
|------|---------|
| 0    | Reset (couleur par defaut) |
| 31   | Rouge |
| 32   | Vert |
| 33   | Jaune |
| 34   | Bleu |
| 36   | Cyan |
| 90   | Gris |
| 93   | Jaune vif |
| 95   | Magenta vif |

### Le rendu principal

```cpp
void TextDisplay::render(const World& world, const Player& player,
                          const std::string& message) {
    clearScreen();

    int halfW = VIEW_WIDTH / 2;    // 20
    int halfH = VIEW_HEIGHT / 2;   // 10
    int px = player.getX();
    int py = player.getY();

    // Dessiner la carte centree sur le joueur
    for (int dy = -halfH; dy <= halfH; dy++) {
        for (int dx = -halfW; dx <= halfW; dx++) {
            int wx = px + dx;   // coordonnee monde
            int wy = py + dy;

            char c;

            if (dx == 0 && dy == 0) {
                // Le joueur est toujours au centre
                c = '@';
            } else {
                Entity* entity = world.getEntityAt(wx, wy);
                if (entity != nullptr && entity->isAlive()) {
                    c = entity->getSymbol();
                } else {
                    c = tileToChar(world.getTile(wx, wy));
                }
            }

            std::cout << getColorCode(c) << c << "\033[0m";
        }
        std::cout << "\n";
    }

    // HUD (barre de vie, stats, message)
    drawHUD(player, message);
}
```

### Schema du viewport

```
    Le joueur (@) est TOUJOURS au centre de l'ecran.
    La camera suit le joueur.

    Monde (infini) :
    .......T..TTT.....^^^^^^.....
    ....r..TT..T.....^^^^^......
    ......TTT........^^^^.......
    .......T....@....^^^........    <- joueur en (50, 30)
    ..........M..........:::....
    ~~~~~~...........::::::::...
    ~~~~~~...........::::::.....

    Ecran (41x21 = VIEW_WIDTH x VIEW_HEIGHT) :
    On affiche les cases de (50-20, 30-10) a (50+20, 30+10)
    soit de (30, 20) a (70, 40) en coordonnees monde.
```

### La barre de vie

```cpp
void TextDisplay::drawHUD(const Player& player,
                           const std::string& message) const {
    // Barre de vie de 20 caracteres
    int barLength = 20;
    int filled = 0;
    if (player.getMaxHP() > 0) {
        filled = (player.getHP() * barLength) / player.getMaxHP();
    }

    std::cout << "\n";
    std::cout << "PV [";
    std::cout << "\033[31m";   // rouge
    for (int i = 0; i < barLength; i++) {
        std::cout << (i < filled ? '#' : '-');
    }
    std::cout << "\033[0m";
    std::cout << "] " << player.getHP() << "/" << player.getMaxHP();

    std::cout << "   ATQ: " << player.getTotalAttack();
    std::cout << "   Artefacts: "
              << player.getInventory().countArtifacts()
              << "/" << ARTIFACTS_TO_WIN;
    std::cout << "\n";

    if (!message.empty()) {
        std::cout << "\033[93m" << message << "\033[0m\n";
    }

    std::cout << "[ZQSD] Deplacer  [I] Inventaire  "
              << "[F5] Sauvegarder  [Echap] Quitter\n";
}
```

### Le menu principal

```cpp
int TextDisplay::showMainMenu() {
    clearScreen();
    std::cout << "================================================\n";
    std::cout << "         LES TERRES PERDUES\n";
    std::cout << "================================================\n\n";
    std::cout << "  Un monde infini vous attend...\n\n";
    std::cout << "  1. Nouvelle partie\n";
    std::cout << "  2. Charger la sauvegarde\n";
    std::cout << "  3. Quitter\n\n";
    std::cout << "  Votre choix [1/2/3] : ";

    std::string input;
    std::getline(std::cin, input);

    if (!input.empty()) {
        if (input[0] == '1') return 1;
        if (input[0] == '2') return 2;
        if (input[0] == '3') return 3;
    }
    return 3;  // par defaut : quitter
}
```

### L'inventaire

```cpp
int TextDisplay::showInventory(const Player& player) {
    clearScreen();
    const auto& items = player.getInventory().getItems();

    std::cout << "=== Inventaire ===\n\n";

    if (items.empty()) {
        std::cout << "(vide)\n";
    } else {
        for (int i = 0; i < (int)items.size(); i++) {
            std::cout << "  " << (i + 1) << ". ";
            // ... afficher le type et le nom de l'objet
        }
    }

    std::cout << "\n[1-9] Utiliser   [Autre] Retour\n";

    // Lire le choix
    std::string input;
    std::getline(std::cin, input);

    if (!input.empty() && input[0] >= '1' && input[0] <= '9') {
        return input[0] - '1';   // index 0-based
    }
    return -1;  // annule
}
```

## Fichiers crees dans ce chapitre

```
src/core/
  IDisplay.h              <- Interface abstraite
src/text/
  TextDisplay.h / .cpp    <- Implementation terminal
```

## Points cles a retenir

1. L'**interface** `IDisplay` definit un contrat sans implementation.
2. Les **declarations anticipees** (`class World;`) evitent les inclusions circulaires.
3. Les **codes ANSI** permettent de colorer le texte dans le terminal.
4. Le **viewport** est centre sur le joueur (coordonnees relatives).
5. Le HUD affiche les stats du joueur sous la carte.

[<- Chapitre precedent](08-monde.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](10-entrees.md)
