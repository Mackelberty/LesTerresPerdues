#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <vector>
#include <string>

// ============================================================
// Inventaire du joueur
// ============================================================

/**
 * @brief Inventaire du joueur.
 *
 * Stocke les objets ramassés sous forme d'InventoryItem.
 * Les armes ne sont pas stockées ici (elles sont appliquées
 * directement comme bonus d'attaque dans Player).
 */
class Inventory {
private:
    std::vector<InventoryItem> items;

public:
    Inventory();
    ~Inventory();

    void addItem(const InventoryItem& item);
    void removeItem(int index);

    int getSize() const;
    const InventoryItem& getItem(int index) const;
    const std::vector<InventoryItem>& getItems() const;

    /**
     * @brief Compte le nombre d'artefacts dans l'inventaire.
     * @return Le nombre d'artefacts collectés.
     */
    int countArtifacts() const;

    /**
     * @brief Sérialise l'inventaire pour la sauvegarde.
     * @return Chaîne multi-lignes avec le contenu de l'inventaire.
     */
    std::string serialize() const;

    /**
     * @brief Charge l'inventaire depuis des lignes de sauvegarde.
     * @param lines Lignes au format "TYPE valeur nom".
     */
    void deserialize(const std::vector<std::string>& lines);
};

#endif // INVENTORY_H
