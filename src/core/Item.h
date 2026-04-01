#ifndef ITEM_H
#define ITEM_H

#include "Entity.h"
#include <string>

// ============================================================
// Objets ramassables dans le monde
// ============================================================

/**
 * @brief Types d'objets ramassables dans le jeu.
 */
enum class ItemType {
    POTION,     // Potion - restaure beaucoup de PV
    FOOD,       // Nourriture - restaure quelques PV
    ARTIFACT,   // Artefact ancien - objectif principal du jeu
    WEAPON      // Arme - augmente la puissance d'attaque
};

/**
 * @brief Représentation simplifiée d'un objet dans l'inventaire.
 *
 * Quand un objet est ramassé dans le monde (classe Item), il est
 * converti en InventoryItem pour être stocké dans l'inventaire.
 * Cette structure légère évite de conserver toute la hiérarchie Entity.
 */
struct InventoryItem {
    ItemType type;
    std::string name;
    int value;      // PV restaurés (potions/nourriture) ou bonus d'attaque (armes)
};

/**
 * @brief Objet ramassable placé dans le monde.
 *
 * Hérite d'Entity pour posséder une position dans le monde.
 * Quand le joueur marche dessus, l'objet est converti en InventoryItem
 * et ajouté à l'inventaire, puis supprimé du monde.
 */
class Item : public Entity {
private:
    ItemType itemType;
    int value;

public:
    Item(int x, int y, ItemType t, const std::string& nom, int val);
    ~Item() override;

    ItemType getItemType() const;
    int getValue() const;

    /**
     * @brief Convertit l'objet du monde en objet d'inventaire.
     * @return L'objet sous forme simplifiée pour l'inventaire.
     */
    InventoryItem toInventoryItem() const;

    std::string serialize() const override;
    std::string getDescription() const override;
};

// --- Fonctions utilitaires pour les objets ---

/**
 * @brief Retourne le caractère d'affichage pour un type d'objet.
 */
inline char itemSymbol(ItemType type) {
    switch (type) {
        case ItemType::POTION:   return '!';
        case ItemType::FOOD:     return '%';
        case ItemType::ARTIFACT: return '*';
        case ItemType::WEAPON:   return '/';
        default:                 return '?';
    }
}

/**
 * @brief Convertit un type d'objet en chaîne (pour la sauvegarde).
 */
inline std::string itemTypeToString(ItemType type) {
    switch (type) {
        case ItemType::POTION:   return "POTION";
        case ItemType::FOOD:     return "FOOD";
        case ItemType::ARTIFACT: return "ARTIFACT";
        case ItemType::WEAPON:   return "WEAPON";
        default:                 return "UNKNOWN";
    }
}

/**
 * @brief Convertit une chaîne en type d'objet (pour le chargement).
 */
inline ItemType stringToItemType(const std::string& s) {
    if (s == "POTION")   return ItemType::POTION;
    if (s == "FOOD")     return ItemType::FOOD;
    if (s == "ARTIFACT") return ItemType::ARTIFACT;
    if (s == "WEAPON")   return ItemType::WEAPON;
    return ItemType::FOOD;  // Valeur par défaut
}

#endif // ITEM_H
