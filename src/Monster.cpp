#include "Monster.h"
#include <cstdlib>

// ============================================================
// Implémentation de la classe Monster
// ============================================================

Monster::Monster(int x, int y, const std::string& nom, int maxHp, int atk,
                 int range, ItemType drop)
    : Creature(x, y, 'M', nom, EntityType::MONSTER, maxHp, atk),
      detectionRange(range), dropType(drop) {

    // Chaque type de monstre a son propre symbole
    if (nom == "Dragon") {
        symbol = 'D';
    } else if (nom == "Loup") {
        symbol = 'W';
    } else {
        symbol = 'M';  // Slime par défaut
    }
}

Monster::~Monster() {}

ItemType Monster::getDropType() const { return dropType; }

void Monster::getNextMove(int playerX, int playerY, int& dx, int& dy) {
    dx = 0;
    dy = 0;

    // Distance de Manhattan entre le monstre et le joueur
    int distX = playerX - posX;
    int distY = playerY - posY;
    int distance = abs(distX) + abs(distY);

    // Se déplacer vers le joueur seulement s'il est à portée de détection
    // et pas déjà adjacent (distance > 1)
    if (distance <= detectionRange && distance > 1) {
        // Se rapprocher sur l'axe le plus éloigné
        if (abs(distX) >= abs(distY)) {
            dx = (distX > 0) ? 1 : -1;
        } else {
            dy = (distY > 0) ? 1 : -1;
        }
    }
    // Si trop loin ou déjà adjacent : le monstre reste immobile
}

std::string Monster::serialize() const {
    // Format : MONSTER posX posY hp maxHp attaque portée drop nom
    return "MONSTER " + std::to_string(posX) + " " + std::to_string(posY) + " "
         + std::to_string(hp) + " " + std::to_string(maxHp) + " "
         + std::to_string(attackPower) + " " + std::to_string(detectionRange) + " "
         + itemTypeToString(dropType) + " " + name;
}

std::string Monster::getDescription() const {
    return name + " (PV: " + std::to_string(hp) + "/" + std::to_string(maxHp)
         + ", ATQ: " + std::to_string(attackPower) + ")";
}
