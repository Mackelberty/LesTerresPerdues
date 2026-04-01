#ifndef UTILS_H
#define UTILS_H

// ============================================================
// Constantes et utilitaires du jeu
// ============================================================

const int CHUNK_SIZE = 16;        // Taille d'un chunk (16x16 tuiles)
const int LOAD_RADIUS = 2;        // Rayon de chargement des chunks
const int UNLOAD_RADIUS = 3;      // Rayon de déchargement des chunks
const int VIEW_WIDTH = 41;        // Largeur de la vue (impair pour centrer le joueur)
const int VIEW_HEIGHT = 21;       // Hauteur de la vue (impair pour centrer le joueur)
const int ARTIFACTS_TO_WIN = 5;   // Nombre d'artefacts pour gagner

/**
 * @brief Division entière vers le bas (floor division).
 *
 * En C++, la division entière tronque vers zéro. Par exemple, -1 / 16 = 0.
 * Cette fonction retourne -1 à la place, ce qui est nécessaire pour
 * calculer correctement les coordonnées de chunk avec des positions négatives.
 *
 * @param a Le dividende.
 * @param b Le diviseur (doit être positif).
 * @return Le quotient arrondi vers le bas.
 */
inline int floorDiv(int a, int b) {
    return (a >= 0) ? (a / b) : ((a - b + 1) / b);
}

/**
 * @brief Calcule le modulo positif.
 *
 * Le résultat est toujours dans [0, b), même pour des valeurs négatives de a.
 * Exemple : positiveMod(-1, 16) = 15 (et non -1).
 *
 * @param a La valeur.
 * @param b Le modulo (doit être positif).
 * @return Le reste positif.
 */
inline int positiveMod(int a, int b) {
    int r = a % b;
    return (r < 0) ? r + b : r;
}

#endif // UTILS_H
