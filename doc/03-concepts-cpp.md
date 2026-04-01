# Chapitre 3 - Concepts C++ essentiels

[<- Chapitre precedent](02-environnement.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](04-architecture.md)

Ce chapitre rappelle les concepts C++ utilises dans le projet.
Si vous les maitrisez deja, passez directement au chapitre 4.

## 1. Classes et objets

Une **classe** est un modele qui regroupe des donnees (attributs) et des
comportements (methodes). Un **objet** est une instance concrete d'une classe.

```cpp
class Player {
private:
    int hp;          // attribut prive : accessible seulement dans la classe
    std::string name;

public:
    Player(int health, const std::string& nom)  // constructeur
        : hp(health), name(nom) {}              // liste d'initialisation

    int getHP() const { return hp; }            // accesseur (getter)
    void takeDamage(int dmg) { hp -= dmg; }     // methode qui modifie l'etat
};
```

**Points cles :**
- `private` : seule la classe elle-meme peut acceder a ces membres.
- `public` : accessible depuis l'exterieur.
- `const` apres une methode : promet de ne pas modifier l'objet.
- La liste d'initialisation (`: hp(health), name(nom)`) est la maniere
  recommandee d'initialiser les attributs dans le constructeur.

## 2. Heritage

L'**heritage** permet de creer une nouvelle classe a partir d'une classe existante.
La classe fille **herite** des attributs et methodes de la classe mere.

```cpp
class Entity {                      // Classe mere (base)
protected:
    int posX, posY;                 // protected : accessible dans les classes filles
    std::string name;
public:
    Entity(int x, int y, const std::string& nom)
        : posX(x), posY(y), name(nom) {}
    virtual ~Entity() {}            // destructeur virtuel (IMPORTANT)
};

class Player : public Entity {      // Classe fille
private:
    int hp;
public:
    Player(int x, int y, int health)
        : Entity(x, y, "Joueur"),   // appel au constructeur de la classe mere
          hp(health) {}
};
```

**Pourquoi `virtual ~Entity()` ?**
Quand on manipule un objet via un pointeur vers la classe mere (`Entity*`),
le destructeur virtuel garantit que le bon destructeur (celui de la classe fille)
est appele. Sans `virtual`, seul le destructeur de `Entity` serait appele,
et la memoire de `Player` ne serait pas correctement liberee.

## 3. Polymorphisme et methodes virtuelles

Le **polymorphisme** permet de traiter differents types d'objets de maniere
uniforme via une interface commune.

```cpp
class Creature : public Entity {
public:
    // Methode virtuelle PURE (= 0) : pas d'implementation ici.
    // Toute classe fille DOIT l'implementer.
    virtual void getNextMove(int playerX, int playerY,
                             int& dx, int& dy) = 0;
};

class Monster : public Creature {
public:
    // Implementation : le monstre se rapproche du joueur
    void getNextMove(int playerX, int playerY,
                     int& dx, int& dy) override {
        dx = (playerX > posX) ? 1 : (playerX < posX) ? -1 : 0;
        dy = (playerY > posY) ? 1 : (playerY < posY) ? -1 : 0;
    }
};

class Animal : public Creature {
public:
    // Implementation : l'animal fuit le joueur
    void getNextMove(int playerX, int playerY,
                     int& dx, int& dy) override {
        dx = (playerX > posX) ? -1 : (playerX < posX) ? 1 : 0;
        dy = (playerY > posY) ? -1 : (playerY < posY) ? 1 : 0;
    }
};
```

**L'interet :** on peut ecrire du code generique qui fonctionne avec
n'importe quel type de creature, sans savoir lequel :

```cpp
void deplacerCreature(Creature* c, int px, int py) {
    int dx, dy;
    c->getNextMove(px, py, dx, dy);  // appelle Monster ou Animal selon le type reel
    // ... deplacer la creature
}
```

## 4. Classes abstraites et interfaces

Une **classe abstraite** contient au moins une methode virtuelle pure (`= 0`).
On ne peut pas creer d'objet de cette classe directement.

Une **interface** est une classe abstraite qui ne contient QUE des methodes
virtuelles pures (pas de donnees). Elle definit un "contrat" :

```cpp
class IDisplay {
public:
    virtual ~IDisplay() {}
    virtual void init() = 0;
    virtual void render(const World& world, const Player& player,
                        const std::string& message) = 0;
    virtual int showInventory(const Player& player) = 0;
    virtual int showMainMenu() = 0;
};
```

**Toute classe qui herite de `IDisplay` DOIT implementer ces 4 methodes.**
Cela nous permet d'avoir un affichage texte ET un affichage graphique
qui respectent le meme contrat.

## 5. Gestion de la memoire

En C++, quand on cree un objet avec `new`, il vit sur le **tas** (heap)
et persiste jusqu'a ce qu'on appelle `delete`.

```cpp
Entity* monstre = new Monster(10, 5, "Slime");  // allocation

// ... utilisation du monstre ...

delete monstre;  // liberation : OBLIGATOIRE, sinon fuite memoire
```

**Regle d'or : celui qui fait `new` est responsable du `delete`.**

Dans notre projet, la chaine de possession est claire :

```
main()  possede  Game
Game    possede  World, Player
World   possede  Chunk* (via map)
Chunk   possede  Entity* (via vector)
```

Chaque destructeur libere ce qu'il possede :

```cpp
Chunk::~Chunk() {
    for (Entity* entity : entities) {
        delete entity;             // le chunk libere ses entites
    }
}

World::~World() {
    for (auto& pair : chunks) {
        delete pair.second;         // le monde libere ses chunks
    }
}
```

## 6. Empecher la copie

Quand une classe possede des pointeurs (avec `new`/`delete`), la copier
creerait deux objets qui pointent vers la meme memoire -> double `delete` -> crash.

```cpp
class Chunk {
public:
    // Interdire la copie
    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;
};
```

`= delete` dit au compilateur : "cette operation est interdite". Toute tentative
de copier un Chunk provoquera une erreur de compilation.

## 7. Enums fortement types (`enum class`)

Un `enum class` definit un ensemble de valeurs nommees, avec une securite de type :

```cpp
enum class TileType {
    GRASS,      // = 0
    FOREST,     // = 1
    MOUNTAIN,   // = 2
    WATER,      // = 3
    SAND        // = 4
};

TileType t = TileType::GRASS;   // OK
int n = TileType::GRASS;        // ERREUR : pas de conversion implicite
```

Contrairement a un `enum` classique, `enum class` empeche les melanges
accidentels entre types differents.

## 8. Le mot-cle `const`

`const` a plusieurs usages en C++ :

```cpp
// 1. Variable constante
const int MAX_HP = 100;

// 2. Reference constante (parametre en lecture seule)
void afficher(const std::string& message);  // ne modifie pas message

// 3. Methode constante (ne modifie pas l'objet)
int getHP() const { return hp; }

// 4. Pointeur vers objet constant
const Entity* e = world.getEntityAt(x, y);  // on peut lire, pas modifier
```

## 9. Conteneurs de la bibliotheque standard (STL)

Le projet utilise principalement :

```cpp
#include <vector>     // tableau dynamique
std::vector<Entity*> entities;
entities.push_back(new Monster(...));
entities.size();      // nombre d'elements
entities[0];          // acces par index

#include <map>        // dictionnaire trie par cle
std::map<std::pair<int,int>, Chunk*> chunks;
chunks[{0, 0}] = new Chunk(0, 0);
chunks.find({1, 1});  // chercher une cle
chunks.erase({0, 0}); // supprimer une entree

#include <string>     // chaine de caracteres
std::string nom = "Dragon";
nom + " rouge";       // concatenation
std::to_string(42);   // conversion int -> string
```

## 10. Lecture et ecriture de fichiers

```cpp
#include <fstream>

// Ecrire dans un fichier
std::ofstream out("sauvegarde.txt");
out << "PV: " << 100 << "\n";
out.close();

// Lire un fichier
std::ifstream in("sauvegarde.txt");
std::string ligne;
while (std::getline(in, ligne)) {
    // traiter chaque ligne
}
in.close();
```

## 11. Compilation conditionnelle

Les directives `#ifdef` / `#endif` permettent d'inclure ou exclure du code
selon qu'un symbole est defini ou non :

```cpp
#ifdef HAS_SFML
    // Ce code n'existe QUE si HAS_SFML est defini
    #include "GraphicalDisplay.h"
#endif
```

CMake definit le symbole avec :
```cmake
target_compile_definitions(${PROJECT_NAME} PRIVATE HAS_SFML)
```

Cela permet de compiler le jeu sans SFML (mode texte uniquement)
quand la bibliotheque n'est pas installee.

## Resume

| Concept | Utilite dans le projet |
|---------|----------------------|
| Heritage | Hierarchie Entity -> Creature -> Monster/Animal |
| Polymorphisme | Un seul code pour deplacer toutes les creatures |
| Interfaces | IDisplay permet texte ET graphique |
| Gestion memoire | Chunks possedent les entites, World possede les chunks |
| `= delete` | Empecher la copie des classes qui possedent des pointeurs |
| `enum class` | Types de terrain, types d'entites, actions du joueur |
| `const` | Securiser les parametres et les methodes en lecture seule |
| STL | `vector` pour les listes, `map` pour les chunks |
| Fichiers | Sauvegarde et chargement de la progression |
| `#ifdef` | Activer SFML seulement si disponible |

[<- Chapitre precedent](02-environnement.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](04-architecture.md)
