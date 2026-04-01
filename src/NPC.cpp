#include "NPC.h"

// ============================================================
// Implémentation de la classe NPC
// ============================================================

NPC::NPC(int x, int y, const std::string& nom, const std::string& msg,
         bool heal, int healAmt)
    : Entity(x, y, '?', nom, EntityType::NPC),
      dialogue(msg), canHeal(heal), healAmount(healAmt) {
}

NPC::~NPC() {}

std::string NPC::getDialogue() const { return dialogue; }
bool NPC::getCanHeal() const { return canHeal; }
int NPC::getHealAmount() const { return healAmount; }

std::string NPC::serialize() const {
    // Format : NPC posX posY peutSoigner montantSoin nom|dialogue
    // Le caractère '|' sépare le nom du dialogue
    std::string healStr = canHeal ? "1" : "0";
    return "NPC " + std::to_string(posX) + " " + std::to_string(posY) + " "
         + healStr + " " + std::to_string(healAmount) + " "
         + name + "|" + dialogue;
}

std::string NPC::getDescription() const {
    return name + " - " + dialogue;
}
