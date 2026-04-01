#ifndef NPC_H
#define NPC_H

#include "Entity.h"
#include <string>

// ============================================================
// Personnages non joueurs (PNJ)
// ============================================================

/**
 * @brief Personnage non joueur stationnaire.
 *
 * Les PNJ sont des entités avec lesquelles le joueur peut interagir
 * en marchant sur leur case. Ils affichent un dialogue et peuvent
 * éventuellement soigner le joueur.
 *
 * Types de PNJ :
 * - Sage : peut soigner le joueur
 * - Marchand : donne des indices sur les artefacts
 */
class NPC : public Entity {
private:
    std::string dialogue;   // Message affiché lors de l'interaction
    bool canHeal;           // true si le PNJ peut soigner le joueur
    int healAmount;         // Quantité de PV restaurés (si canHeal)

public:
    NPC(int x, int y, const std::string& nom, const std::string& msg,
        bool heal, int healAmt);
    ~NPC() override;

    std::string getDialogue() const;
    bool getCanHeal() const;
    int getHealAmount() const;

    std::string serialize() const override;
    std::string getDescription() const override;
};

#endif // NPC_H
