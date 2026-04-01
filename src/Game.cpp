#include "Game.h"
#include "Monster.h"
#include "NPC.h"
#include "Item.h"
#include "SaveManager.h"
#include "Utils.h"
#include <ctime>
#include <iostream>

// ============================================================
// Implémentation de la boucle de jeu
// ============================================================

Game::Game()
    : world(nullptr), player(nullptr), savePath("saves/default"),
      running(true), gameOver(false) {
}

Game::~Game() {
    delete world;
    delete player;
}

void Game::run() {
    display.init();

    // Boucle du menu principal
    while (running) {
        int choice = display.showMainMenu();

        switch (choice) {
            case 1:
                newGame();
                break;
            case 2:
                if (!loadGame()) {
                    std::cout << "\n  Aucune sauvegarde trouvee."
                              << " Appuyez sur une touche...\n";
                    InputManager::getAction();
                    continue;
                }
                break;
            case 3:
                running = false;
                continue;
            default:
                continue;
        }

        // --- Boucle de jeu principale ---
        message = "Bienvenue dans Les Terres Perdues !"
                  " Trouvez les " + std::to_string(ARTIFACTS_TO_WIN)
                + " artefacts anciens.";
        gameOver = false;

        while (running && !gameOver) {
            // Charger/décharger les chunks autour du joueur
            world->updateChunkLoading(player->getX(), player->getY());

            // Afficher le monde et l'interface
            display.render(*world, *player, message);
            message = "";

            // Vérifier la condition de victoire
            if (player->hasWon()) {
                message = "VICTOIRE ! Vous avez trouve tous les artefacts anciens !";
                display.render(*world, *player, message);
                std::cout << "\n  Appuyez sur une touche pour continuer...\n";
                InputManager::getAction();
                gameOver = true;
                continue;
            }

            // Lire l'action du joueur (bloquant)
            Action action = InputManager::getAction();

            switch (action) {
                case Action::MOVE_UP:
                    handleMove(0, -1);
                    break;
                case Action::MOVE_DOWN:
                    handleMove(0, 1);
                    break;
                case Action::MOVE_LEFT:
                    handleMove(-1, 0);
                    break;
                case Action::MOVE_RIGHT:
                    handleMove(1, 0);
                    break;

                case Action::INVENTORY: {
                    int idx = display.showInventory(*player);
                    if (idx >= 0) {
                        if (player->useItem(idx)) {
                            message = "Objet utilise. PV: "
                                    + std::to_string(player->getHP())
                                    + "/" + std::to_string(player->getMaxHP());
                        } else {
                            message = "Cet objet ne peut pas etre utilise.";
                        }
                    }
                    break;
                }

                case Action::SAVE:
                    saveGame();
                    message = "Partie sauvegardee !";
                    break;

                case Action::QUIT:
                    gameOver = true;
                    break;

                default:
                    break;
            }

            // Vérifier si le joueur est mort
            if (!player->isAlive()) {
                message = "GAME OVER - Vous etes mort...";
                display.render(*world, *player, message);
                std::cout << "\n  Appuyez sur une touche pour continuer...\n";
                InputManager::getAction();
                gameOver = true;
            }
        }

        // Nettoyage en fin de partie
        delete world;
        delete player;
        world = nullptr;
        player = nullptr;
    }
}

void Game::newGame() {
    delete world;
    delete player;

    // Graine aléatoire basée sur l'heure actuelle
    unsigned int seed = (unsigned int)time(nullptr);

    world = new World(seed, savePath);
    player = new Player(0, 0);

    // Charger les chunks initiaux autour de (0, 0)
    world->updateChunkLoading(0, 0);

    // Trouver un emplacement traversable pour le joueur
    // On cherche en spirale autour de l'origine
    for (int r = 0; r < 20; r++) {
        for (int dx = -r; dx <= r; dx++) {
            for (int dy = -r; dy <= r; dy++) {
                if (isWalkable(world->getTile(dx, dy)) &&
                    world->getEntityAt(dx, dy) == nullptr) {
                    player->setPosition(dx, dy);
                    return;
                }
            }
        }
    }
    // En dernier recours, rester à (0, 0)
}

bool Game::loadGame() {
    if (!SaveManager::saveExists(savePath)) return false;

    unsigned int seed = SaveManager::loadSeed(savePath);
    if (seed == 0) return false;

    delete world;
    delete player;

    world = new World(seed, savePath);
    player = new Player(0, 0);

    return SaveManager::loadPlayer(*player, savePath);
}

void Game::handleMove(int dx, int dy) {
    int newX = player->getX() + dx;
    int newY = player->getY() + dy;

    // Vérifier si le terrain est traversable
    if (!isWalkable(world->getTile(newX, newY))) {
        message = "Passage bloque !";
        return;
    }

    // Vérifier s'il y a une entité à la destination
    Entity* entity = world->getEntityAt(newX, newY);

    if (entity != nullptr && entity->isAlive()) {
        switch (entity->getType()) {
            case EntityType::MONSTER:
                // Le joueur entre en combat (ne se déplace pas)
                handleCombat(dynamic_cast<Monster*>(entity));
                break;

            case EntityType::NPC:
                // Interaction avec le PNJ (ne se déplace pas)
                handleNPCInteraction(dynamic_cast<NPC*>(entity));
                break;

            case EntityType::ITEM:
                // Ramasser l'objet et se déplacer
                handleItemPickup(dynamic_cast<Item*>(entity));
                player->setPosition(newX, newY);
                break;

            default:
                player->setPosition(newX, newY);
                break;
        }
    } else {
        // Case libre, se déplacer
        player->setPosition(newX, newY);
    }

    // Après le déplacement du joueur, mettre à jour le monde
    updateWorld();
}

void Game::handleCombat(Monster* monster) {
    if (monster == nullptr) return;

    // Le joueur frappe le monstre
    monster->takeDamage(player->getTotalAttack());

    if (!monster->isAlive()) {
        // Monstre vaincu ! Récupérer le butin
        message = monster->getName() + " vaincu ! ";

        // Créer l'objet lâché en fonction du type du monstre
        std::string dropName;
        int dropValue;
        switch (monster->getDropType()) {
            case ItemType::POTION:
                dropName = "Potion";
                dropValue = 10;
                break;
            case ItemType::FOOD:
                dropName = "Viande";
                dropValue = 5;
                break;
            case ItemType::WEAPON:
                dropName = "Lame";
                dropValue = 2;
                break;
            default:
                dropName = "Objet";
                dropValue = 1;
                break;
        }

        InventoryItem drop;
        drop.type = monster->getDropType();
        drop.name = dropName;
        drop.value = dropValue;
        player->pickupItem(drop);

        message += "Vous obtenez : " + dropName;
        world->removeEntity(monster);

    } else {
        // Le monstre survit et riposte
        player->takeDamage(monster->getAttackPower());
        message = "Combat avec " + monster->getName() + " ! "
                + "PV monstre: " + std::to_string(monster->getHP())
                + "/" + std::to_string(monster->getMaxHP());
    }
}

void Game::handleNPCInteraction(NPC* npc) {
    if (npc == nullptr) return;

    message = npc->getName() + " : \"" + npc->getDialogue() + "\"";

    if (npc->getCanHeal()) {
        player->heal(npc->getHealAmount());
        message += " (+" + std::to_string(npc->getHealAmount()) + " PV)";
    }
}

void Game::handleItemPickup(Item* item) {
    if (item == nullptr) return;

    InventoryItem invItem = item->toInventoryItem();
    player->pickupItem(invItem);

    if (item->getItemType() == ItemType::WEAPON) {
        message = "Vous ramassez " + item->getName()
                + " (+" + std::to_string(item->getValue()) + " ATQ)";
    } else if (item->getItemType() == ItemType::ARTIFACT) {
        message = "*** ARTEFACT TROUVE : " + item->getName() + " ! ***";
    } else {
        message = "Vous ramassez " + item->getName();
    }

    world->removeEntity(item);
}

void Game::updateWorld() {
    // Déplacer les créatures
    world->updateCreatures(player->getX(), player->getY());

    // Les monstres adjacents au joueur l'attaquent
    std::vector<Entity*> monsters = world->getMonstersAdjacentTo(
        player->getX(), player->getY());

    for (Entity* entity : monsters) {
        Monster* monster = dynamic_cast<Monster*>(entity);
        if (monster != nullptr) {
            player->takeDamage(monster->getAttackPower());
            if (!message.empty()) message += " | ";
            message += monster->getName() + " vous attaque ! (-"
                     + std::to_string(monster->getAttackPower()) + " PV)";
        }
    }
}

void Game::saveGame() {
    SaveManager::saveSeed(world->getGenerator().getSeed(), savePath);
    SaveManager::savePlayer(*player, savePath);
    world->saveAllChunks();
}
