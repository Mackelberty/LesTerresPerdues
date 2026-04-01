#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "Inventory.h"

// ============================================================
// Le joueur
// ============================================================

/**
 * @brief Le joueur contrôlé par l'utilisateur.
 *
 * Le joueur possède des points de vie, une puissance d'attaque
 * (base + bonus d'armes) et un inventaire. Il peut se déplacer,
 * combattre des monstres et ramasser des objets.
 */
class Player : public Entity {
private:
    int hp;             // Points de vie actuels
    int maxHp;          // Points de vie maximum
    int baseAttack;     // Attaque de base (sans arme)
    int weaponBonus;    // Bonus d'attaque cumulé des armes ramassées
    Inventory inventory;

public:
    Player(int x, int y);
    ~Player() override;

    // Accesseurs
    int getHP() const;
    int getMaxHP() const;
    int getTotalAttack() const;
    Inventory& getInventory();
    const Inventory& getInventory() const;

    /**
     * @brief Inflige des dégâts au joueur.
     * Si les PV tombent à 0, le joueur est marqué comme mort.
     * @param damage Quantité de dégâts.
     */
    void takeDamage(int damage);

    /**
     * @brief Soigne le joueur (sans dépasser le maximum).
     * @param amount Quantité de PV à restaurer.
     */
    void heal(int amount);

    /**
     * @brief Ajoute un objet à l'inventaire.
     * Les armes sont directement appliquées comme bonus d'attaque
     * et ne sont pas stockées dans l'inventaire.
     * @param item L'objet à ajouter.
     */
    void pickupItem(const InventoryItem& item);

    /**
     * @brief Utilise un objet de l'inventaire (potions, nourriture).
     * Les artefacts ne peuvent pas être utilisés.
     * @param index L'index de l'objet dans l'inventaire.
     * @return true si l'objet a été consommé, false sinon.
     */
    bool useItem(int index);

    /**
     * @brief Vérifie si le joueur a collecté assez d'artefacts pour gagner.
     * @return true si le nombre d'artefacts atteint ARTIFACTS_TO_WIN.
     */
    bool hasWon() const;

    /**
     * @brief Charge l'état du joueur depuis des valeurs sauvegardées.
     *
     * Utilisé par le SaveManager pour restaurer l'état complet du joueur
     * lors du chargement d'une partie.
     */
    void loadState(int px, int py, int hp, int maxHp, int baseAtk, int weaponBns);

    std::string serialize() const override;
    std::string getDescription() const override;
};

#endif // PLAYER_H
