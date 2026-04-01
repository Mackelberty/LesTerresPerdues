#include "Entity.h"

// ============================================================
// Implémentation de la classe Entity
// ============================================================

Entity::Entity(int x, int y, char sym, const std::string& nom, EntityType t)
    : posX(x), posY(y), symbol(sym), name(nom), type(t), alive(true) {
}

Entity::~Entity() {
    // Destructeur virtuel - les classes dérivées libèrent leurs propres ressources
}

int Entity::getX() const { return posX; }
int Entity::getY() const { return posY; }
char Entity::getSymbol() const { return symbol; }
std::string Entity::getName() const { return name; }
EntityType Entity::getType() const { return type; }
bool Entity::isAlive() const { return alive; }

void Entity::setPosition(int x, int y) {
    posX = x;
    posY = y;
}

void Entity::kill() {
    alive = false;
}

std::string Entity::getDescription() const {
    return name;
}
