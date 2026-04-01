#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <string>

class Chunk;
class Player;

// ============================================================
// Gestionnaire de sauvegarde et chargement
// ============================================================

/**
 * @brief Gère la persistance du jeu sur le disque.
 *
 * Sauvegarde et charge les chunks modifiés et l'état du joueur
 * dans des fichiers texte lisibles.
 *
 * Structure des fichiers de sauvegarde :
 *   saves/default/
 *     seed.sav        - Graine du monde
 *     player.sav      - Position, PV, attaque, inventaire du joueur
 *     chunks/
 *       chunk_0_0.sav - Terrain + entités d'un chunk modifié
 *       chunk_1_-2.sav
 *       ...
 *
 * Seuls les chunks modifiés par le joueur sont sauvegardés.
 * Les chunks non modifiés sont régénérés à l'identique grâce à la graine.
 */
class SaveManager {
public:
    /**
     * @brief Sauvegarde un chunk modifié dans un fichier.
     * @param chunk Le chunk à sauvegarder.
     * @param savePath Chemin du dossier de sauvegarde.
     */
    static void saveChunk(Chunk* chunk, const std::string& savePath);

    /**
     * @brief Charge un chunk depuis un fichier de sauvegarde.
     * @param cx Coordonnée X du chunk.
     * @param cy Coordonnée Y du chunk.
     * @param savePath Chemin du dossier de sauvegarde.
     * @return Le chunk chargé, ou nullptr si pas de fichier.
     */
    static Chunk* loadChunk(int cx, int cy, const std::string& savePath);

    /**
     * @brief Sauvegarde l'état complet du joueur.
     */
    static void savePlayer(const Player& player, const std::string& savePath);

    /**
     * @brief Charge l'état du joueur depuis un fichier.
     * @return true si le chargement a réussi.
     */
    static bool loadPlayer(Player& player, const std::string& savePath);

    /**
     * @brief Sauvegarde la graine du monde.
     */
    static void saveSeed(unsigned int seed, const std::string& savePath);

    /**
     * @brief Charge la graine du monde.
     * @return La graine, ou 0 si pas de fichier.
     */
    static unsigned int loadSeed(const std::string& savePath);

    /**
     * @brief Vérifie si une sauvegarde existe à ce chemin.
     */
    static bool saveExists(const std::string& savePath);

    /**
     * @brief Crée les dossiers nécessaires (saves/, saves/default/, chunks/).
     */
    static void createSaveDirectories(const std::string& savePath);
};

#endif // SAVE_MANAGER_H
