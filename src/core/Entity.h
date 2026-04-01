#ifndef ENTITY_H
#define ENTITY_H

#include <string>

// ============================================================
// Classe de base pour toutes les entités du jeu
// ============================================================

/**
 * @brief Types d'entités dans le jeu.
 */
enum class EntityType {
    PLAYER,
    MONSTER,
    ANIMAL,
    NPC,
    ITEM
};

/**
 * @brief Classe de base abstraite pour toutes les entités du jeu.
 *
 * Chaque entité possède une position dans le monde (coordonnées globales),
 * un symbole pour l'affichage terminal, un nom et un type.
 * Les classes dérivées implémentent les comportements spécifiques
 * via les méthodes virtuelles pures.
 */
class Entity {
protected:
    int posX;           // Position X dans le monde (coordonnée globale)
    int posY;           // Position Y dans le monde (coordonnée globale)
    char symbol;        // Caractère d'affichage dans le terminal
    std::string name;   // Nom de l'entité
    EntityType type;    // Type de l'entité
    bool alive;         // Indique si l'entité est encore active

public:
    Entity(int x, int y, char sym, const std::string& nom, EntityType t);
    virtual ~Entity();

    // Accesseurs
    int getX() const;
    int getY() const;
    char getSymbol() const;
    std::string getName() const;
    EntityType getType() const;
    bool isAlive() const;

    // Modificateurs
    void setPosition(int x, int y);
    void kill();

    /**
     * @brief Sérialise l'entité en une chaîne pour la sauvegarde.
     * @return Chaîne contenant les données de l'entité.
     */
    virtual std::string serialize() const = 0;

    /**
     * @brief Retourne une description textuelle de l'entité.
     * @return Description pour l'affichage dans le jeu.
     */
    virtual std::string getDescription() const;
};

#endif // ENTITY_H
