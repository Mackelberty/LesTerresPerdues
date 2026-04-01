# Chapitre 6 - Les entites du jeu

[<- Chapitre precedent](05-terrain.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](07-generation.md)

## Objectif

Construire la hierarchie de classes des entites : joueur, monstres, animaux, PNJ et objets.
C'est le coeur de la programmation orientee objet du projet.

## La classe de base : Entity

Toutes les "choses" dans le monde (joueur, monstre, objet...) partagent des
proprietes communes : une position, un nom, un symbole d'affichage.

Creez `src/core/Entity.h` :

```cpp
#ifndef ENTITY_H
#define ENTITY_H

#include <string>

enum class EntityType {
    PLAYER, MONSTER, ANIMAL, NPC, ITEM
};

class Entity {
protected:                          // accessible dans les classes filles
    int posX, posY;
    char symbol;                    // caractere affiche : '@', 'M', '?', '!'...
    std::string name;
    EntityType type;
    bool alive;

public:
    Entity(int x, int y, char sym, const std::string& nom, EntityType t);
    virtual ~Entity();              // destructeur VIRTUEL (obligatoire)

    // Accesseurs
    int getX() const;
    int getY() const;
    char getSymbol() const;
    const std::string& getName() const;
    EntityType getType() const;
    bool isAlive() const;

    // Modificateurs
    void setPosition(int x, int y);
    void kill();

    // Methodes virtuelles pures (chaque sous-classe les implemente)
    virtual std::string serialize() const = 0;
    virtual std::string getDescription() const = 0;
};

#endif
```

Et `src/core/Entity.cpp` :

```cpp
#include "Entity.h"

Entity::Entity(int x, int y, char sym, const std::string& nom, EntityType t)
    : posX(x), posY(y), symbol(sym), name(nom), type(t), alive(true) {
}

Entity::~Entity() {}

int Entity::getX() const { return posX; }
int Entity::getY() const { return posY; }
char Entity::getSymbol() const { return symbol; }
const std::string& Entity::getName() const { return name; }
EntityType Entity::getType() const { return type; }
bool Entity::isAlive() const { return alive; }

void Entity::setPosition(int x, int y) { posX = x; posY = y; }
void Entity::kill() { alive = false; }
```

### Pourquoi `virtual ~Entity()` ?

Imaginez ce code :
```cpp
Entity* e = new Monster(10, 5, "Slime");
delete e;  // appelle ~Entity() ou ~Monster() ?
```

- **Sans** `virtual` : seul `~Entity()` est appele -> fuite memoire si `Monster`
  a alloue de la memoire dans son constructeur.
- **Avec** `virtual` : le bon destructeur `~Monster()` est appele, puis `~Entity()`.

**Regle :** toute classe qui sera utilisee via un pointeur vers sa classe mere
doit avoir un **destructeur virtuel**.

### Pourquoi `= 0` pour serialize() ?

`= 0` signifie "methode virtuelle pure". La classe `Entity` ne sait pas
comment se serialiser (chaque sous-classe a un format different).
Toute classe fille est **obligee** de fournir sa propre implementation.

## Le joueur (Player)

Creez `src/core/Player.h` :

```cpp
#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "Inventory.h"

class Player : public Entity {
private:
    int hp;
    int maxHp;
    int baseAttack;
    int weaponBonus;      // bonus cumule des armes ramassees
    Inventory inventory;

public:
    Player(int x, int y);
    ~Player() override;

    int getHP() const;
    int getMaxHP() const;
    int getTotalAttack() const;    // baseAttack + weaponBonus
    const Inventory& getInventory() const;

    void takeDamage(int amount);
    void heal(int amount);
    void pickupItem(const InventoryItem& item);
    bool useItem(int index);       // utiliser un objet de l'inventaire
    bool hasWon() const;

    // Pour le chargement de sauvegarde
    void loadState(int x, int y, int hp, int maxHp,
                   int baseAtk, int wpnBonus);

    std::string serialize() const override;
    std::string getDescription() const override;
};

#endif
```

**Points importants dans `Player.cpp` :**

```cpp
Player::Player(int x, int y)
    : Entity(x, y, '@', "Joueur", EntityType::PLAYER),
      hp(100), maxHp(100), baseAttack(5), weaponBonus(0) {
}

int Player::getTotalAttack() const {
    return baseAttack + weaponBonus;
}

void Player::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        kill();           // marque l'entite comme morte
    }
}

void Player::pickupItem(const InventoryItem& item) {
    if (item.type == ItemType::WEAPON) {
        weaponBonus += item.value;  // les armes augmentent l'attaque directement
    }
    inventory.addItem(item);        // tout va dans l'inventaire
}

bool Player::useItem(int index) {
    // Seuls les potions et la nourriture sont consommables
    const auto& items = inventory.getItems();
    if (index < 0 || index >= (int)items.size()) return false;

    if (items[index].type == ItemType::POTION ||
        items[index].type == ItemType::FOOD) {
        heal(items[index].value);
        inventory.removeItem(index);
        return true;
    }
    return false;  // artefacts et armes ne sont pas consommables
}

bool Player::hasWon() const {
    return inventory.countArtifacts() >= ARTIFACTS_TO_WIN;
}
```

## Les creatures : Creature (base abstraite)

`Creature` est la classe de base pour les entites qui se deplacent et ont des PV.

```cpp
// Creature.h
class Creature : public Entity {
protected:
    int hp, maxHp;
    int attackPower;

public:
    Creature(int x, int y, char sym, const std::string& nom,
             EntityType type, int health, int attack);
    ~Creature() override;

    // Methode virtuelle pure : chaque creature decide comment bouger
    virtual void getNextMove(int playerX, int playerY,
                             int& dx, int& dy) = 0;

    void takeDamage(int amount);
    int getHP() const;
    int getAttackPower() const;
};
```

### Monster : se rapproche du joueur

```cpp
// Monster.h
class Monster : public Creature {
private:
    int detectionRange;   // distance max de detection du joueur
    ItemType dropType;    // objet lache a la mort

public:
    Monster(int x, int y, const std::string& nom,
            int health, int attack, int range, ItemType drop);
    ~Monster() override;

    void getNextMove(int playerX, int playerY,
                     int& dx, int& dy) override;

    ItemType getDropType() const;
    std::string serialize() const override;
    std::string getDescription() const override;
};
```

**L'algorithme de deplacement du monstre :**

```cpp
void Monster::getNextMove(int playerX, int playerY,
                           int& dx, int& dy) {
    dx = 0;
    dy = 0;

    // Calculer la distance de Manhattan
    int distX = playerX - posX;
    int distY = playerY - posY;
    int distance = abs(distX) + abs(distY);

    // Trop loin ? Ne bouge pas
    if (distance > detectionRange) return;

    // Deja adjacent ? Ne bouge pas (va attaquer)
    if (distance <= 1) return;

    // Se rapprocher sur l'axe le plus eloigne
    if (abs(distX) >= abs(distY)) {
        dx = (distX > 0) ? 1 : -1;
    } else {
        dy = (distY > 0) ? 1 : -1;
    }
}
```

**Comment ca marche :**
1. Calcule la distance entre le monstre et le joueur.
2. Si le joueur est hors du rayon de detection -> immobile.
3. Si le joueur est adjacent (distance 1) -> immobile (le combat se fait autrement).
4. Sinon, avance d'une case sur l'axe ou la distance est la plus grande.

### Animal : fuit le joueur

```cpp
void Animal::getNextMove(int playerX, int playerY,
                          int& dx, int& dy) {
    dx = 0;
    dy = 0;

    int distX = playerX - posX;
    int distY = playerY - posY;
    int distance = abs(distX) + abs(distY);

    // Trop loin ? Ne bouge pas
    if (distance > fleeRange) return;

    // Fuir dans la direction OPPOSEE au joueur
    if (abs(distX) >= abs(distY)) {
        dx = (distX > 0) ? -1 : 1;   // inverser la direction !
    } else {
        dy = (distY > 0) ? -1 : 1;
    }
}
```

**La seule difference avec Monster** : les signes sont inverses.
Au lieu d'aller VERS le joueur, l'animal va DANS LA DIRECTION OPPOSEE.

### Types de monstres et d'animaux

Le constructeur de `Monster` configure le symbole et les stats selon le nom :

```cpp
Monster::Monster(int x, int y, const std::string& nom,
                  int health, int attack, int range, ItemType drop)
    : Creature(x, y, 'M', nom, EntityType::MONSTER, health, attack),
      detectionRange(range), dropType(drop)
{
    if (nom == "Dragon")     symbol = 'D';
    else if (nom == "Loup")  symbol = 'W';
    else                     symbol = 'M';  // Slime par defaut
}
```

| Monstre | Symbole | PV | Attaque | Detection | Drop |
|---------|---------|-----|---------|-----------|------|
| Slime   | M       | 15  | 3       | 4         | Potion (10 PV) |
| Loup    | W       | 25  | 6       | 6         | Nourriture (5 PV) |
| Dragon  | D       | 50  | 12      | 8         | Arme (+2 ATQ) |

| Animal  | Symbole | PV | Fuite |
|---------|---------|-----|-------|
| Lapin   | r       | 3   | 5     |
| Cerf    | C       | 6   | 6     |

## PNJ (NPC)

Les PNJ sont statiques (ne bougent pas). Certains peuvent soigner le joueur.

```cpp
class NPC : public Entity {
private:
    std::string dialogue;
    bool canHeal;
    int healAmount;

public:
    NPC(int x, int y, const std::string& nom,
        const std::string& dial, bool heal, int amount);

    // Pas de getNextMove() : les PNJ ne bougent pas
};
```

## Objets (Item)

Un `Item` est une entite placee dans le monde. Quand le joueur marche dessus,
l'objet est converti en `InventoryItem` (version simplifiee) et ajoute a l'inventaire.

```cpp
// Structure legere pour l'inventaire
struct InventoryItem {
    ItemType type;
    std::string name;
    int value;      // PV restaures (potion/food) ou bonus d'attaque (weapon)
};

class Item : public Entity {
private:
    ItemType itemType;
    int value;
public:
    InventoryItem toInventoryItem() const;  // conversion
};
```

### Symboles des objets

```cpp
inline char itemSymbol(ItemType type) {
    switch (type) {
        case ItemType::POTION:   return '!';
        case ItemType::FOOD:     return '%';
        case ItemType::ARTIFACT: return '*';
        case ItemType::WEAPON:   return '/';
    }
}
```

## Inventaire (Inventory)

L'inventaire est un simple `vector<InventoryItem>` avec des methodes utilitaires :

```cpp
class Inventory {
private:
    std::vector<InventoryItem> items;

public:
    void addItem(const InventoryItem& item);
    void removeItem(int index);
    int countArtifacts() const;   // compte les items de type ARTIFACT
    const std::vector<InventoryItem>& getItems() const;

    std::string serialize() const;
    void deserialize(const std::vector<std::string>& lines);
};
```

## Diagramme recapitulatif

```
Entity (posX, posY, symbol, name, alive)
  |
  |-- Player (hp, maxHp, attack, weaponBonus, inventory)
  |     Symbole: @
  |     Se deplace selon l'input du joueur
  |
  |-- Creature (hp, attackPower)  [abstraite]
  |     |
  |     |-- Monster (detectionRange, dropType)
  |     |     Symboles: M (Slime), W (Loup), D (Dragon)
  |     |     Comportement: se rapproche du joueur
  |     |
  |     |-- Animal (fleeRange)
  |           Symboles: r (Lapin), C (Cerf)
  |           Comportement: fuit le joueur
  |
  |-- NPC (dialogue, canHeal, healAmount)
  |     Symbole: ?
  |     Comportement: immobile, peut soigner
  |
  |-- Item (itemType, value)
        Symboles: ! (Potion), % (Nourriture), * (Artefact), / (Arme)
        Comportement: immobile, ramassable
```

## Fichiers crees dans ce chapitre

```
src/core/
  Entity.h / Entity.cpp
  Player.h / Player.cpp
  Creature.h / Creature.cpp
  Monster.h / Monster.cpp
  Animal.h / Animal.cpp
  NPC.h / NPC.cpp
  Item.h / Item.cpp
  Inventory.h / Inventory.cpp
```

N'oubliez pas d'ajouter tous les `.cpp` dans `CMakeLists.txt` !

## Points cles a retenir

1. **Heritage** : on factorise le code commun dans les classes parentes.
2. **Methodes virtuelles pures** (`= 0`) : les classes filles DOIVENT les implementer.
3. **`override`** : marque explicitement qu'on reimplemente une methode virtuelle.
4. **`protected`** : les attributs sont accessibles dans les classes filles mais pas de l'exterieur.
5. Le meme code (`getNextMove()`) produit des comportements differents selon la classe.

[<- Chapitre precedent](05-terrain.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](07-generation.md)
