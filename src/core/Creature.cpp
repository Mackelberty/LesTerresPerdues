#include "Creature.h"

// ============================================================
// Implémentation de la classe Creature
// ============================================================

Creature::Creature(int x, int y, char sym, const std::string& nom,
                   EntityType t, int maxHp, int atk)
    : Entity(x, y, sym, nom, t),
      hp(maxHp), maxHp(maxHp), attackPower(atk) {
}

Creature::~Creature() {}

int Creature::getHP() const { return hp; }
int Creature::getMaxHP() const { return maxHp; }
int Creature::getAttackPower() const { return attackPower; }

void Creature::takeDamage(int damage) {
    hp -= damage;
    if (hp <= 0) {
        hp = 0;
        kill();  // Marquer la créature comme morte
    }
}
