#include "Player.h"
#include "Utils.h"

// ============================================================
// Implémentation de la classe Player
// ============================================================

Player::Player(int x, int y)
    : Entity(x, y, '@', "Joueur", EntityType::PLAYER),
      hp(20), maxHp(20), baseAttack(5), weaponBonus(0) {
}

Player::~Player() {}

int Player::getHP() const { return hp; }
int Player::getMaxHP() const { return maxHp; }
int Player::getTotalAttack() const { return baseAttack + weaponBonus; }
Inventory& Player::getInventory() { return inventory; }
const Inventory& Player::getInventory() const { return inventory; }

void Player::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) {
        hp = 0;
    }
    if (hp <= 0) {
        kill();
    }
}

void Player::heal(int amount) {
    hp += amount;
    if (hp > maxHp) {
        hp = maxHp;
    }
}

void Player::pickupItem(const InventoryItem& item) {
    if (item.type == ItemType::WEAPON) {
        // Les armes augmentent directement l'attaque du joueur
        weaponBonus += item.value;
    } else {
        // Les autres objets vont dans l'inventaire
        inventory.addItem(item);
    }
}

bool Player::useItem(int index) {
    if (index < 0 || index >= inventory.getSize()) {
        return false;
    }

    const InventoryItem& item = inventory.getItem(index);

    // Seules les potions et la nourriture peuvent être utilisées
    if (item.type == ItemType::POTION || item.type == ItemType::FOOD) {
        heal(item.value);
        inventory.removeItem(index);
        return true;
    }

    // Les artefacts ne se consomment pas
    return false;
}

bool Player::hasWon() const {
    return inventory.countArtifacts() >= ARTIFACTS_TO_WIN;
}

void Player::loadState(int px, int py, int newHp, int newMaxHp,
                       int baseAtk, int weaponBns) {
    posX = px;
    posY = py;
    hp = newHp;
    maxHp = newMaxHp;
    baseAttack = baseAtk;
    weaponBonus = weaponBns;
    alive = (hp > 0);
}

std::string Player::serialize() const {
    // Format sur plusieurs lignes pour la lisibilité du fichier de sauvegarde
    std::string result;
    result += std::to_string(posX) + " " + std::to_string(posY) + "\n";
    result += std::to_string(hp) + " " + std::to_string(maxHp) + "\n";
    result += std::to_string(baseAttack) + " " + std::to_string(weaponBonus) + "\n";
    result += inventory.serialize();
    return result;
}

std::string Player::getDescription() const {
    return "Joueur - PV: " + std::to_string(hp) + "/" + std::to_string(maxHp)
         + " ATQ: " + std::to_string(getTotalAttack());
}
