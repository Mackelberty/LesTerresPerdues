#include "Animal.h"
#include <cstdlib>

// ============================================================
// Implémentation de la classe Animal
// ============================================================

Animal::Animal(int x, int y, const std::string& nom, int maxHp, int fleeR)
    : Creature(x, y, 'a', nom, EntityType::ANIMAL, maxHp, 0),
      fleeRange(fleeR) {

    // Symbole différent selon le type d'animal
    if (nom == "Cerf") {
        symbol = 'C';
    } else if (nom == "Lapin") {
        symbol = 'r';
    } else {
        symbol = 'a';
    }
}

Animal::~Animal() {}

void Animal::getNextMove(int playerX, int playerY, int& dx, int& dy) {
    dx = 0;
    dy = 0;

    // Direction OPPOSÉE au joueur (pour fuir)
    int distX = posX - playerX;
    int distY = posY - playerY;
    int distance = abs(distX) + abs(distY);

    // Fuir seulement si le joueur est assez proche
    if (distance <= fleeRange) {
        if (abs(distX) >= abs(distY)) {
            dx = (distX > 0) ? 1 : -1;
        } else {
            dy = (distY > 0) ? 1 : -1;
        }
    }
}

std::string Animal::serialize() const {
    // Format : ANIMAL posX posY hp maxHp portéeFuite nom
    return "ANIMAL " + std::to_string(posX) + " " + std::to_string(posY) + " "
         + std::to_string(hp) + " " + std::to_string(maxHp) + " "
         + std::to_string(fleeRange) + " " + name;
}

std::string Animal::getDescription() const {
    return name + " (PV: " + std::to_string(hp) + "/" + std::to_string(maxHp) + ")";
}
