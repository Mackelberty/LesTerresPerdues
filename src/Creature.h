#ifndef CREATURE_H
#define CREATURE_H

#include "Entity.h"

// ============================================================
// Classe de base pour les créatures vivantes
// ============================================================

/**
 * @brief Classe de base abstraite pour les créatures (monstres, animaux).
 *
 * Les créatures possèdent des points de vie et une puissance d'attaque.
 * Elles peuvent calculer leur prochain déplacement en fonction de la
 * position du joueur (se rapprocher ou fuir).
 */
class Creature : public Entity {
protected:
    int hp;             // Points de vie actuels
    int maxHp;          // Points de vie maximum
    int attackPower;    // Puissance d'attaque

public:
    Creature(int x, int y, char sym, const std::string& nom,
             EntityType t, int maxHp, int atk);
    ~Creature() override;

    int getHP() const;
    int getMaxHP() const;
    int getAttackPower() const;

    /**
     * @brief Inflige des dégâts à la créature.
     * @param damage Quantité de dégâts à infliger.
     */
    void takeDamage(int damage);

    /**
     * @brief Calcule le prochain déplacement de la créature.
     *
     * Chaque type de créature implémente sa propre logique :
     * les monstres se rapprochent du joueur, les animaux fuient.
     *
     * @param playerX Position X du joueur.
     * @param playerY Position Y du joueur.
     * @param dx [sortie] Déplacement souhaité en X (-1, 0 ou 1).
     * @param dy [sortie] Déplacement souhaité en Y (-1, 0 ou 1).
     */
    virtual void getNextMove(int playerX, int playerY, int& dx, int& dy) = 0;
};

#endif // CREATURE_H
