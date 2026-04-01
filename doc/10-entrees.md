# Chapitre 10 - La gestion des entrees

[<- Chapitre precedent](09-affichage.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](11-boucle-de-jeu.md)

## Objectif

Creer l'interface d'entrees et son implementation pour le terminal.
Le joueur pourra deplacer son personnage, ouvrir l'inventaire et sauvegarder.

## L'interface IInputManager

Creez `src/core/IInputManager.h` :

```cpp
#ifndef IINPUTMANAGER_H
#define IINPUTMANAGER_H

// Toutes les actions possibles du joueur
enum class Action {
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT,
    INVENTORY,
    SAVE,
    QUIT,
    NONE        // aucune action (touche non reconnue)
};

class IInputManager {
public:
    virtual ~IInputManager() {}

    // Attendre et retourner l'action du joueur (BLOQUANT)
    virtual Action getAction() = 0;
};

#endif
```

**Points importants :**
- `getAction()` est **bloquant** : le jeu attend que le joueur appuie sur une touche.
- L'enum `Action` est defini dans le meme fichier que l'interface,
  car il fait partie du "contrat" d'entrees.

## Implementation terminal : TextInputManager

La lecture du clavier en mode terminal est **dependante du systeme d'exploitation**.

### Le probleme

Par defaut, `std::cin` attend que l'utilisateur appuie sur Entree.
Pour un jeu, on veut reagir a chaque touche immediatement.

### Solution Windows : `_getch()`

```cpp
#ifdef _WIN32
#include <conio.h>

Action TextInputManager::getAction() {
    int ch = _getch();   // lecture immediate, sans echo

    // Touches speciales (fleches, F5) : precedees de 0 ou 0xE0
    if (ch == 0 || ch == 0xE0) {
        ch = _getch();   // lire le code de la touche
        switch (ch) {
            case 72: return Action::MOVE_UP;     // Fleche haut
            case 80: return Action::MOVE_DOWN;   // Fleche bas
            case 75: return Action::MOVE_LEFT;   // Fleche gauche
            case 77: return Action::MOVE_RIGHT;  // Fleche droite
            case 63: return Action::SAVE;        // F5
            default: return Action::NONE;
        }
    }

    // Touches normales
    switch (ch) {
        case 'z': case 'Z': return Action::MOVE_UP;
        case 's': case 'S': return Action::MOVE_DOWN;
        case 'q': case 'Q': return Action::MOVE_LEFT;
        case 'd': case 'D': return Action::MOVE_RIGHT;
        case 'i': case 'I': return Action::INVENTORY;
        case 27:             return Action::QUIT;  // Echap
        default:             return Action::NONE;
    }
}
#endif
```

### Solution Linux/Mac : `termios`

Sur Unix, on desactive le mode "canonique" du terminal pour lire
caractere par caractere, sans attendre Entree.

```cpp
#ifndef _WIN32
#include <termios.h>
#include <unistd.h>

Action TextInputManager::getAction() {
    // Sauvegarder les parametres du terminal
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;

    // Desactiver le mode canonique et l'echo
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int ch = getchar();

    // Sequences d'echappement (fleches)
    if (ch == 27) {                     // Echap ou debut de sequence
        int next = getchar();
        if (next == '[') {              // Sequence fleche
            int arrow = getchar();
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);  // restaurer
            switch (arrow) {
                case 'A': return Action::MOVE_UP;
                case 'B': return Action::MOVE_DOWN;
                case 'C': return Action::MOVE_RIGHT;
                case 'D': return Action::MOVE_LEFT;
            }
            return Action::NONE;
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return Action::QUIT;            // Echap seul = quitter
    }

    // Restaurer le terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    // Touches normales (meme switch que Windows)
    switch (ch) {
        case 'z': case 'Z': return Action::MOVE_UP;
        case 's': case 'S': return Action::MOVE_DOWN;
        case 'q': case 'Q': return Action::MOVE_LEFT;
        case 'd': case 'D': return Action::MOVE_RIGHT;
        case 'i': case 'I': return Action::INVENTORY;
        default:             return Action::NONE;
    }
}
#endif
```

### Schema des touches speciales (Windows)

```
Fleche haut :   _getch() retourne 0xE0, puis 72
Fleche bas  :   _getch() retourne 0xE0, puis 80
Fleche gauche : _getch() retourne 0xE0, puis 75
Fleche droite : _getch() retourne 0xE0, puis 77
F5 :            _getch() retourne 0,    puis 63
Echap :         _getch() retourne 27
```

### Schema des touches speciales (Linux)

```
Fleche haut :   27 ('[' 'A')  = ESC [ A
Fleche bas  :   27 ('[' 'B')  = ESC [ B
Fleche droite : 27 ('[' 'C')  = ESC [ C
Fleche gauche : 27 ('[' 'D')  = ESC [ D
Echap seul :    27 (pas de suite)
```

## Compilation conditionnelle

Le fichier `.cpp` utilise `#ifdef _WIN32` pour choisir la bonne implementation :

```cpp
#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif
```

Le meme fichier source compile sur Windows ET Linux,
en utilisant les API specifiques de chaque systeme.

## Le clavier ZQSD

Le jeu supporte deux schemas de touches :

```
   ZQSD (clavier AZERTY francais)     Fleches directionnelles

        Z (haut)                           ^
   Q (gauche) D (droite)              <    v    >
        S (bas)
```

Les deux schemas fonctionnent simultanement : le joueur choisit celui qu'il prefere.

## Fichiers crees dans ce chapitre

```
src/core/
  IInputManager.h              <- Interface + enum Action
src/text/
  TextInputManager.h / .cpp    <- Implementation terminal
```

## Points cles a retenir

1. `_getch()` (Windows) et `termios` (Linux) permettent la lecture immediate.
2. Les **touches speciales** (fleches, F5) envoient des **sequences de codes**.
3. `#ifdef _WIN32` permet d'ecrire du code portable dans un seul fichier.
4. L'interface `IInputManager` cache les differences entre les systemes.
5. Le jeu est toujours au tour par tour : il attend une touche avant de continuer.

[<- Chapitre precedent](09-affichage.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](11-boucle-de-jeu.md)
