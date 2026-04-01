# Chapitre 11 - La boucle de jeu

[<- Chapitre precedent](10-entrees.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](12-sauvegarde.md)

## Objectif

Assembler tous les composants dans la classe `Game` : boucle principale,
deplacement, combat, interactions, condition de victoire.

## La classe Game

`Game` est le chef d'orchestre du jeu. Il possede le monde et le joueur,
et utilise (sans posseder) l'affichage et les entrees.

```cpp
class Game {
private:
    World* world;
    Player* player;
    IDisplay* display;           // NON possede (vient de main())
    IInputManager* inputManager; // NON possede
    std::string savePath;
    std::string message;         // message affiche ce tour
    bool running;
    bool gameOver;

    // Interdire la copie
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void newGame();
    bool loadGame();
    void handleMove(int dx, int dy);
    void handleCombat(Monster* monster);
    void handleNPCInteraction(NPC* npc);
    void handleItemPickup(Item* item);
    void updateWorld();
    void saveGame();

public:
    Game(IDisplay* disp, IInputManager* input);
    ~Game();
    void run();
};
```

## La boucle principale

```mermaid
flowchart TD
    A[Demarrer] --> B[Afficher menu principal]
    B -->|1. Nouvelle partie| C[newGame]
    B -->|2. Charger| D[loadGame]
    B -->|3. Quitter| E[Fin]
    C --> F[Boucle de jeu]
    D --> F
    F --> G[Charger chunks autour du joueur]
    G --> H[Afficher le monde]
    H --> I[Verifier victoire]
    I -->|Gagne!| J[Afficher victoire]
    J --> B
    I -->|Continue| K[Attendre action joueur]
    K --> L{Quelle action?}
    L -->|Deplacement| M[handleMove]
    L -->|Inventaire| N[showInventory]
    L -->|Sauvegarde| O[saveGame]
    L -->|Quitter| B
    M --> P[Verifier mort du joueur]
    P -->|Mort| Q[Game Over]
    Q --> B
    P -->|Vivant| F
    N --> F
    O --> F
```

### Implementation

```cpp
void Game::run() {
    display->init();

    while (running) {
        int choice = display->showMainMenu();

        switch (choice) {
            case 1: newGame(); break;
            case 2:
                if (!loadGame()) continue;  // pas de sauvegarde
                break;
            case 3: running = false; continue;
        }

        // --- Boucle de jeu ---
        message = "Bienvenue dans les Terres Perdues !";
        gameOver = false;

        while (running && !gameOver) {
            // Charger/decharger les chunks
            world->updateChunkLoading(player->getX(), player->getY());

            // Afficher
            display->render(*world, *player, message);
            message = "";

            // Victoire ?
            if (player->hasWon()) {
                message = "VICTOIRE ! Vous avez trouve les 5 artefacts !";
                display->render(*world, *player, message);
                inputManager->getAction();  // attendre une touche
                gameOver = true;
                continue;
            }

            // Lire l'action du joueur
            Action action = inputManager->getAction();

            switch (action) {
                case Action::MOVE_UP:    handleMove(0, -1);  break;
                case Action::MOVE_DOWN:  handleMove(0, 1);   break;
                case Action::MOVE_LEFT:  handleMove(-1, 0);  break;
                case Action::MOVE_RIGHT: handleMove(1, 0);   break;
                case Action::INVENTORY: {
                    int idx = display->showInventory(*player);
                    if (idx >= 0 && player->useItem(idx)) {
                        message = "Objet utilise.";
                    }
                    break;
                }
                case Action::SAVE:
                    saveGame();
                    message = "Partie sauvegardee !";
                    break;
                case Action::QUIT:
                    gameOver = true;
                    break;
                default: break;
            }

            // Mort ?
            if (!player->isAlive()) {
                message = "GAME OVER - Vous etes mort...";
                display->render(*world, *player, message);
                inputManager->getAction();
                gameOver = true;
            }
        }

        // Nettoyage entre les parties
        delete world;  world = nullptr;
        delete player; player = nullptr;
    }
}
```

## Nouvelle partie

```cpp
void Game::newGame() {
    unsigned int seed = (unsigned int)time(nullptr);

    world = new World(seed, savePath);
    player = new Player(0, 0);

    // Trouver un point de depart traversable
    for (int radius = 0; radius < 100; radius++) {
        for (int dy = -radius; dy <= radius; dy++) {
            for (int dx = -radius; dx <= radius; dx++) {
                if (isWalkable(world->getTile(dx, dy))) {
                    player->setPosition(dx, dy);
                    return;
                }
            }
        }
    }
}
```

**Pourquoi chercher un point traversable ?**
Le joueur pourrait apparaitre dans l'eau ou sur une montagne.
On cherche la case traversable la plus proche de (0, 0) en spirale.

## Gestion du deplacement

```cpp
void Game::handleMove(int dx, int dy) {
    int newX = player->getX() + dx;
    int newY = player->getY() + dy;

    // 1. Verifier le terrain
    TileType tile = world->getTile(newX, newY);
    if (!isWalkable(tile)) {
        message = "Impossible d'avancer !";
        return;
    }

    // 2. Verifier s'il y a une entite
    Entity* entity = world->getEntityAt(newX, newY);

    if (entity != nullptr && entity->isAlive()) {
        switch (entity->getType()) {
            case EntityType::MONSTER:
                handleCombat(dynamic_cast<Monster*>(entity));
                break;
            case EntityType::ANIMAL:
                // Les animaux fuient, on prend leur place
                player->setPosition(newX, newY);
                break;
            case EntityType::NPC:
                handleNPCInteraction(dynamic_cast<NPC*>(entity));
                break;
            case EntityType::ITEM:
                handleItemPickup(dynamic_cast<Item*>(entity));
                player->setPosition(newX, newY);
                break;
            default: break;
        }
    } else {
        // Case libre : deplacer le joueur
        player->setPosition(newX, newY);
    }

    // 3. Fin du tour : mettre a jour les creatures
    updateWorld();
}
```

## Le systeme de combat

```mermaid
sequenceDiagram
    participant J as Joueur
    participant M as Monstre

    J->>M: Attaque (degats = totalAttack)
    alt Monstre mort
        M-->>J: Lache un objet
        Note over M: Supprime du monde
    else Monstre vivant
        M->>J: Contre-attaque (degats = attackPower)
    end
```

### Implementation

```cpp
void Game::handleCombat(Monster* monster) {
    // Le joueur frappe
    int damage = player->getTotalAttack();
    monster->takeDamage(damage);
    message = "Vous attaquez " + monster->getName()
            + " (-" + std::to_string(damage) + " PV)";

    if (!monster->isAlive()) {
        // Le monstre est mort : lacher un objet
        message += " - " + monster->getName() + " est vaincu !";

        // Creer l'objet a la position du monstre
        ItemType drop = monster->getDropType();
        std::string itemName;
        int itemValue;
        switch (drop) {
            case ItemType::POTION:
                itemName = "Potion de soin";
                itemValue = 10;
                break;
            case ItemType::FOOD:
                itemName = "Viande";
                itemValue = 5;
                break;
            case ItemType::WEAPON:
                itemName = "Epee";
                itemValue = 2;
                break;
            default:
                itemName = "Objet";
                itemValue = 1;
                break;
        }

        Item* item = new Item(monster->getX(), monster->getY(),
                              drop, itemName, itemValue);
        world->addEntityToChunk(item);

        // Supprimer le monstre
        world->removeEntity(monster);

    } else {
        // Le monstre contre-attaque
        int monsterDamage = monster->getAttackPower();
        player->takeDamage(monsterDamage);
        message += " - " + monster->getName()
                + " riposte (-" + std::to_string(monsterDamage) + " PV)";
    }
}
```

## Interactions avec les PNJ

```cpp
void Game::handleNPCInteraction(NPC* npc) {
    message = npc->getName() + " : \"" + npc->getDialogue() + "\"";

    if (npc->canHealPlayer()) {
        int before = player->getHP();
        player->heal(npc->getHealAmount());
        int healed = player->getHP() - before;
        if (healed > 0) {
            message += " (+" + std::to_string(healed) + " PV)";
        }
    }
}
```

## Ramassage d'objets

```cpp
void Game::handleItemPickup(Item* item) {
    InventoryItem invItem = item->toInventoryItem();
    player->pickupItem(invItem);

    if (invItem.type == ItemType::WEAPON) {
        message = "Vous ramassez " + invItem.name
                + " (+" + std::to_string(invItem.value) + " ATQ)";
    } else if (invItem.type == ItemType::ARTIFACT) {
        message = "Vous trouvez " + invItem.name + " !";
    } else {
        message = "Vous ramassez " + invItem.name;
    }

    world->removeEntity(item);
}
```

## Mise a jour de fin de tour

Apres chaque deplacement du joueur, les creatures bougent et les monstres
adjacents attaquent :

```cpp
void Game::updateWorld() {
    // 1. Deplacer toutes les creatures
    world->updateCreatures(player->getX(), player->getY());

    // 2. Les monstres adjacents attaquent le joueur
    auto monsters = world->getMonstersAdjacentTo(
        player->getX(), player->getY());

    for (Entity* e : monsters) {
        Monster* m = dynamic_cast<Monster*>(e);
        if (m != nullptr && m->isAlive()) {
            int dmg = m->getAttackPower();
            player->takeDamage(dmg);
            message += " " + m->getName()
                    + " attaque ! (-" + std::to_string(dmg) + " PV)";
        }
    }
}
```

**Sequence d'un tour complet :**

```
1. Joueur appuie sur une touche
2. handleMove() : deplacement ou interaction
3. updateWorld() :
   a. Toutes les creatures bougent (getNextMove)
   b. Les monstres a cote du joueur attaquent
4. Verifier si le joueur est mort
5. Retour a l'etape 1
```

## L'injection de dependances dans main()

`Game` ne cree pas lui-meme l'affichage et les entrees.
C'est `main()` qui les cree et les **injecte** dans `Game` :

```cpp
int main() {
    IDisplay* display = new TextDisplay();
    IInputManager* input = new TextInputManager();

    Game game(display, input);   // injection
    game.run();

    delete display;
    delete input;
    return 0;
}
```

**Avantage :** pour passer en mode graphique, on change seulement `main()` :

```cpp
IDisplay* display = new GraphicalDisplay();
IInputManager* input = new GraphicalInputManager(window);
// Game ne change pas du tout !
```

## Fichiers crees dans ce chapitre

```
src/core/
  Game.h / Game.cpp
src/
  main.cpp   (mis a jour)
```

## Points cles a retenir

1. La **boucle de jeu** : render -> input -> process -> update -> repeat.
2. **`handleMove()`** gere deplacement, collision, combat, ramassage en un seul endroit.
3. Le **combat** est au tour par tour : le joueur frappe, le monstre riposte.
4. **`updateWorld()`** deplace les creatures et declenche les attaques automatiques.
5. L'**injection de dependances** (`Game` recoit `IDisplay*`) decouple la logique de l'affichage.

[<- Chapitre precedent](10-entrees.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](12-sauvegarde.md)
