#include "Item.h"

// ============================================================
// Implémentation de la classe Item
// ============================================================

Item::Item(int x, int y, ItemType t, const std::string& nom, int val)
    : Entity(x, y, itemSymbol(t), nom, EntityType::ITEM),
      itemType(t), value(val) {
}

Item::~Item() {}

ItemType Item::getItemType() const { return itemType; }
int Item::getValue() const { return value; }

InventoryItem Item::toInventoryItem() const {
    InventoryItem inv;
    inv.type = itemType;
    inv.name = name;
    inv.value = value;
    return inv;
}

std::string Item::serialize() const {
    // Format : ITEM posX posY TYPE valeur nom
    return "ITEM " + std::to_string(posX) + " " + std::to_string(posY) + " "
         + itemTypeToString(itemType) + " " + std::to_string(value) + " " + name;
}

std::string Item::getDescription() const {
    switch (itemType) {
        case ItemType::POTION:
            return name + " (restaure " + std::to_string(value) + " PV)";
        case ItemType::FOOD:
            return name + " (restaure " + std::to_string(value) + " PV)";
        case ItemType::ARTIFACT:
            return name + " (artefact ancien)";
        case ItemType::WEAPON:
            return name + " (+" + std::to_string(value) + " attaque)";
        default:
            return name;
    }
}
