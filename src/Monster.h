#ifndef MONSTER_H
#define MONSTER_H

#include "Creature.h"
#include "Item.h"

// ============================================================
// Monstres hostiles
// ============================================================

/**
 * @brief Monstre hostile qui se déplace vers le joueur et l'attaque.
 *
 * Les monstres ont une portée de détection : quand le joueur est à
 * portée, ils se déplacent vers lui. Si le joueur entre sur leur case,
 * un combat s'engage. Les monstres adjacents au joueur l'attaquent
 * automatiquement à chaque tour.
 *
 * Types de monstres :
 * - Slime (M) : faible, lâche des potions
 * - Loup  (W) : moyen, lâche de la nourriture
 * - Dragon (D) : puissant, lâche des armes
 */
class Monster : public Creature {
private:
    int detectionRange;     // Distance (Manhattan) de détection du joueur
    ItemType dropType;      // Type d'objet lâché à la mort

public:
    Monster(int x, int y, const std::string& nom, int maxHp, int atk,
            int range, ItemType drop);
    ~Monster() override;

    ItemType getDropType() const;

    void getNextMove(int playerX, int playerY, int& dx, int& dy) override;
    std::string serialize() const override;
    std::string getDescription() const override;
};

#endif // MONSTER_H
