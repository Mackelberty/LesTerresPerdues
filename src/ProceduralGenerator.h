#ifndef PROCEDURAL_GENERATOR_H
#define PROCEDURAL_GENERATOR_H

class Chunk;  // Déclaration anticipée

// ============================================================
// Génération procédurale du monde
// ============================================================

/**
 * @brief Générateur procédural de terrain et d'entités.
 *
 * Utilise des fonctions de hachage pour produire un bruit pseudo-aléatoire
 * déterministe. Pour une même graine (seed) et une même position, le
 * résultat sera toujours identique. Cela garantit que :
 * - Le monde est cohérent (pas de changement entre les visites)
 * - Les zones non modifiées peuvent être régénérées à l'identique
 *
 * Le terrain est généré en combinant deux couches de bruit lissé :
 * - L'élévation : détermine montagnes (haut) et eau (bas)
 * - L'humidité  : détermine forêts (humide) et sable (sec)
 */
class ProceduralGenerator {
private:
    unsigned int seed;  // Graine de génération (unique par monde)

    /**
     * @brief Fonction de hachage déterministe.
     *
     * Combine les coordonnées (x, y) avec la graine pour produire
     * un entier pseudo-aléatoire. Le même triplet (x, y, extraSeed)
     * donnera toujours le même résultat.
     *
     * @param x Coordonnée X.
     * @param y Coordonnée Y.
     * @param extraSeed Graine supplémentaire pour varier les couches de bruit.
     * @return Valeur pseudo-aléatoire.
     */
    unsigned int hash(int x, int y, unsigned int extraSeed) const;

    /**
     * @brief Génère une valeur de bruit brut entre 0.0 et 1.0.
     */
    float noise(int x, int y, unsigned int extraSeed) const;

    /**
     * @brief Génère un bruit lissé par interpolation bilinéaire.
     *
     * Au lieu d'un bruit différent pour chaque tuile, on échantillonne
     * sur une grille grossière et on interpole entre les points.
     * Cela crée des transitions douces entre les biomes.
     *
     * @param x Coordonnée mondiale X.
     * @param y Coordonnée mondiale Y.
     * @param gridSize Taille de la grille d'échantillonnage (plus grand = plus lisse).
     * @param extraSeed Graine supplémentaire pour cette couche.
     * @return Valeur lissée entre 0.0 et 1.0.
     */
    float smoothNoise(int x, int y, int gridSize, unsigned int extraSeed) const;

public:
    ProceduralGenerator(unsigned int seed);

    unsigned int getSeed() const;

    /**
     * @brief Génère un chunk complet (terrain + entités).
     *
     * Alloue un nouveau Chunk avec new. L'appelant (World) en
     * devient propriétaire et devra le libérer avec delete.
     *
     * @param chunkX Coordonnée X du chunk dans la grille mondiale.
     * @param chunkY Coordonnée Y du chunk dans la grille mondiale.
     * @return Un nouveau Chunk alloué dynamiquement.
     */
    Chunk* generateChunk(int chunkX, int chunkY) const;
};

#endif // PROCEDURAL_GENERATOR_H
