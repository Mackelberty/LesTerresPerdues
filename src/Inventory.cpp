#include "Inventory.h"
#include <sstream>

// ============================================================
// Implémentation de l'inventaire
// ============================================================

Inventory::Inventory() {}
Inventory::~Inventory() {}

void Inventory::addItem(const InventoryItem& item) {
    items.push_back(item);
}

void Inventory::removeItem(int index) {
    if (index >= 0 && index < (int)items.size()) {
        items.erase(items.begin() + index);
    }
}

int Inventory::getSize() const {
    return (int)items.size();
}

const InventoryItem& Inventory::getItem(int index) const {
    return items[index];
}

const std::vector<InventoryItem>& Inventory::getItems() const {
    return items;
}

int Inventory::countArtifacts() const {
    int count = 0;
    for (const InventoryItem& item : items) {
        if (item.type == ItemType::ARTIFACT) {
            count++;
        }
    }
    return count;
}

std::string Inventory::serialize() const {
    // Première ligne : nombre d'objets
    std::string result = std::to_string(items.size()) + "\n";

    // Une ligne par objet : TYPE valeur nom
    for (const InventoryItem& item : items) {
        result += itemTypeToString(item.type) + " "
                + std::to_string(item.value) + " "
                + item.name + "\n";
    }
    return result;
}

void Inventory::deserialize(const std::vector<std::string>& lines) {
    items.clear();

    for (const std::string& line : lines) {
        std::istringstream iss(line);
        std::string typeStr;
        int value;
        std::string name;

        if (iss >> typeStr >> value) {
            // Lire le reste de la ligne comme nom (peut contenir des espaces)
            std::getline(iss, name);
            if (!name.empty() && name[0] == ' ') {
                name = name.substr(1);
            }

            InventoryItem item;
            item.type = stringToItemType(typeStr);
            item.name = name;
            item.value = value;
            items.push_back(item);
        }
    }
}
