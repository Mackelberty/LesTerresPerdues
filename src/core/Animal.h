#ifndef ANIMAL_H
#define ANIMAL_H

#include "Creature.h"

// ============================================================
// Animaux passifs
// ============================================================

/**
 * @brief Animal passif qui fuit le joueur quand il s'approche.
 *
 * Les animaux sont des créatures non hostiles. Quand le joueur
 * s'approche trop près, ils s'éloignent dans la direction opposée.
 * Ils n'attaquent jamais (puissance d'attaque = 0).
 *
 * Types d'animaux :
 * - Lapin (r) : rapide à fuir, peu de PV
 * - Cerf  (C) : plus résistant, fuit aussi
 */
class Animal : public Creature {
private:
    int fleeRange;  // Distance à laquelle l'animal commence à fuir

public:
    Animal(int x, int y, const std::string& nom, int maxHp, int fleeR);
    ~Animal() override;

    void getNextMove(int playerX, int playerY, int& dx, int& dy) override;
    std::string serialize() const override;
    std::string getDescription() const override;
};

#endif // ANIMAL_H
