# Chapitre 4 - Architecture du jeu

[<- Chapitre precedent](03-concepts-cpp.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](05-terrain.md)

## Vue d'ensemble

Le jeu est organise en **trois couches** independantes :

```
    +-----------------------+
    |       main.cpp        |  <- Point d'entree, cree les composants
    +-----------+-----------+
                |
    +-----------v-----------+
    |     core/ (logique)   |  <- Le "cerveau" du jeu
    |  Game, World, Entity  |     Ne connait PAS l'affichage
    +---+---------------+---+
        |               |
        v               v
  +-----+-----+  +-----+-----+
  | text/      |  | graphical/|  <- Les "yeux" et "oreilles" du jeu
  | Terminal   |  | SFML      |
  +-----------+  +-----------+
```

**Principe fondamental :** le dossier `core/` ne sait pas comment le jeu est
affiche. Il utilise des **interfaces** (`IDisplay`, `IInputManager`) que les
dossiers `text/` et `graphical/` implementent concretement.

## Diagramme de classes UML - Entites

```mermaid
classDiagram
    class Entity {
        <<abstract>>
        #int posX
        #int posY
        #char symbol
        #string name
        #EntityType type
        #bool alive
        +getX() int
        +getY() int
        +getSymbol() char
        +getName() string
        +isAlive() bool
        +kill() void
        +serialize() string*
        +getDescription() string*
    }

    class Player {
        -int hp
        -int maxHp
        -int baseAttack
        -int weaponBonus
        -Inventory inventory
        +takeDamage(int) void
        +heal(int) void
        +pickupItem(InventoryItem) void
        +useItem(int) bool
        +getTotalAttack() int
        +hasWon() bool
    }

    class Creature {
        <<abstract>>
        #int hp
        #int maxHp
        #int attackPower
        +getNextMove(px, py, dx, dy) void*
        +takeDamage(int) void
        +getAttackPower() int
    }

    class Monster {
        -int detectionRange
        -ItemType dropType
        +getNextMove() void
        +getDropType() ItemType
    }

    class Animal {
        -int fleeRange
        +getNextMove() void
    }

    class NPC {
        -string dialogue
        -bool canHeal
        -int healAmount
        +getDialogue() string
        +canHealPlayer() bool
    }

    class Item {
        -ItemType itemType
        -int value
        +toInventoryItem() InventoryItem
    }

    Entity <|-- Player
    Entity <|-- Creature
    Entity <|-- NPC
    Entity <|-- Item
    Creature <|-- Monster
    Creature <|-- Animal
```

**Lecture du diagramme :**
- Les fleches `<|--` signifient "herite de" (de bas en haut).
- `<<abstract>>` indique qu'on ne peut pas creer d'instance directement.
- `#` = protected, `-` = private, `+` = public.
- `*` apres le type de retour = methode virtuelle pure.

## Diagramme de classes UML - Affichage

```mermaid
classDiagram
    class IDisplay {
        <<interface>>
        +init() void*
        +render(World, Player, string) void*
        +showInventory(Player) int*
        +showMainMenu() int*
    }

    class IInputManager {
        <<interface>>
        +getAction() Action*
    }

    class TextDisplay {
        -clearScreen() void
        -getColorCode(char) string
    }

    class GraphicalDisplay {
        -sf::RenderWindow window
        -sf::Font font
        -SpriteManager sprites
        +showThemeMenu() GameTheme
        +loadTheme(GameTheme) void
        +getWindow() RenderWindow&
    }

    class TextInputManager {
    }

    class GraphicalInputManager {
        -sf::RenderWindow& window
    }

    IDisplay <|.. TextDisplay
    IDisplay <|.. GraphicalDisplay
    IInputManager <|.. TextInputManager
    IInputManager <|.. GraphicalInputManager
```

**La fleche pointillee `<|..`** signifie "implemente l'interface".

## Diagramme de classes UML - Monde

```mermaid
classDiagram
    class Game {
        -World* world
        -Player* player
        -IDisplay* display
        -IInputManager* inputManager
        -string message
        -bool running
        +run() void
        -handleMove(dx, dy) void
        -handleCombat(Monster*) void
        -updateWorld() void
        -saveGame() void
    }

    class World {
        -map~pair, Chunk*~ chunks
        -ProceduralGenerator generator
        +getTile(x, y) TileType
        +getEntityAt(x, y) Entity*
        +updateChunkLoading(px, py) void
        +updateCreatures(px, py) void
    }

    class Chunk {
        -int chunkX, chunkY
        -TileType tiles[16][16]
        -vector~Entity*~ entities
        -bool modified
        +addEntity(Entity*) void
        +removeEntity(Entity*) void
        +getEntityAt(x, y) Entity*
    }

    class ProceduralGenerator {
        -unsigned int seed
        +generateChunk(cx, cy) Chunk*
        -hash(x, y, seed) unsigned int
        -smoothNoise(x, y, grid, seed) float
    }

    Game --> World : possede
    Game --> Player : possede
    Game --> IDisplay : utilise
    Game --> IInputManager : utilise
    World --> Chunk : possede *
    World --> ProceduralGenerator : utilise
    Chunk --> Entity : possede *
```

## Chaine de possession (ownership)

Qui possede quoi ? Qui fait `new` et qui fait `delete` ?

```
main()
  |
  |-- new TextDisplay()          -> delete dans main()
  |-- new TextInputManager()     -> delete dans main()
  |-- Game(display, input)
       |
       |-- new World(seed, path) -> delete dans Game::~Game()
       |-- new Player(x, y)     -> delete dans Game::~Game()
       |
       World
         |
         |-- new Chunk(cx, cy)   -> delete dans World::~World()
              |                     ou World::unloadChunk()
              |
              |-- new Monster()  -> delete dans Chunk::~Chunk()
              |-- new Animal()      ou Chunk::removeEntity()
              |-- new Item()
```

**Regle simple : chaque `new` a exactement un `delete` correspondant.**

## Design patterns utilises

### 1. Interface (polymorphisme d'affichage)

Le jeu ne connait pas la classe concrete d'affichage. Il travaille uniquement
avec le pointeur `IDisplay*`. C'est `main()` qui decide quelle implementation creer.

```cpp
// Dans Game : on utilise l'interface, pas la classe concrete
display->render(world, player, message);  // texte OU graphique

// Dans main() : on choisit l'implementation
if (mode == 1) {
    display = new TextDisplay();       // terminal
} else {
    display = new GraphicalDisplay();  // SFML
}
```

**Avantage :** on peut ajouter un troisieme mode d'affichage (SDL, ncurses...)
sans modifier une seule ligne dans `Game`.

### 2. Strategy (comportement des creatures)

Chaque type de creature a sa propre strategie de deplacement :

```cpp
class Creature {
    virtual void getNextMove(int px, int py, int& dx, int& dy) = 0;
};

class Monster : public Creature {
    void getNextMove(...) override { /* se rapproche du joueur */ }
};

class Animal : public Creature {
    void getNextMove(...) override { /* fuit le joueur */ }
};
```

Le `World` appelle `getNextMove()` sur chaque creature sans savoir
si c'est un monstre ou un animal.

### 3. Serialisation (sauvegarde)

Chaque entite sait se convertir en texte et se reconstruire :

```cpp
class Entity {
    virtual std::string serialize() const = 0;  // -> texte pour le fichier
};

// Monster::serialize() retourne :
// "MONSTER 10 5 20 20 8 5 POTION Slime"
```

## Flux de donnees principal

```mermaid
sequenceDiagram
    participant M as main()
    participant G as Game
    participant D as IDisplay
    participant I as IInputManager
    participant W as World

    M->>G: run()
    loop Boucle de jeu
        G->>W: updateChunkLoading(px, py)
        G->>D: render(world, player, message)
        G->>I: getAction()
        I-->>G: Action (ex: MOVE_UP)
        G->>G: handleMove(0, -1)
        G->>W: updateCreatures(px, py)
    end
```

## Organisation des fichiers

```
src/
  main.cpp                  <- Cree display + input + game, lance run()
  core/
    IDisplay.h              <- Interface d'affichage (contrat)
    IInputManager.h         <- Interface d'entrees (contrat)
    Entity.h / .cpp         <- Classe de base abstraite
    Player.h / .cpp         <- Le joueur
    Creature.h / .cpp       <- Base abstraite pour monstres/animaux
    Monster.h / .cpp        <- Monstre hostile
    Animal.h / .cpp         <- Animal passif
    NPC.h / .cpp            <- Personnage non joueur
    Item.h / .cpp           <- Objet ramassable
    Inventory.h / .cpp      <- Inventaire du joueur
    Tile.h                  <- Types de terrain + fonctions utilitaires
    Utils.h                 <- Constantes + fonctions mathematiques
    Chunk.h / .cpp          <- Unite de terrain 16x16
    ProceduralGenerator.h/.cpp <- Generation du monde
    World.h / .cpp          <- Gestionnaire de chunks
    SaveManager.h / .cpp    <- Lecture/ecriture de fichiers
    Game.h / .cpp           <- Boucle de jeu principale
  text/
    TextDisplay.h / .cpp    <- Affichage terminal (ANSI)
    TextInputManager.h/.cpp <- Clavier terminal (_getch/termios)
  graphical/
    GraphicalDisplay.h/.cpp <- Affichage SFML
    GraphicalInputManager.h/.cpp <- Evenements SFML
    SpriteManager.h / .cpp  <- Chargement des sprites par theme
```

## Resume

- Le jeu est decoupe en **trois couches** : logique, affichage texte, affichage graphique.
- Les **interfaces** (`IDisplay`, `IInputManager`) decouplent la logique de l'affichage.
- La **chaine de possession** est claire : chaque objet a un proprietaire unique.
- Les **design patterns** (Interface, Strategy, Serialisation) rendent le code extensible.
- Les **diagrammes UML** vous aident a visualiser les relations entre classes.

[<- Chapitre precedent](03-concepts-cpp.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](05-terrain.md)
