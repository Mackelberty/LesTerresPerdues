cmake_minimum_required(VERSION 3.10)
project(LesTerresPerdues LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==============================================================
# Sources partagées (logique de jeu, indépendante de l'affichage)
# ==============================================================
set(CORE_SOURCES
    src/core/Entity.cpp
    src/core/Player.cpp
    src/core/Creature.cpp
    src/core/Monster.cpp
    src/core/Animal.cpp
    src/core/NPC.cpp
    src/core/Item.cpp
    src/core/Inventory.cpp
    src/core/Chunk.cpp
    src/core/ProceduralGenerator.cpp
    src/core/World.cpp
    src/core/SaveManager.cpp
    src/core/Game.cpp
)

# ==============================================================
# Sources mode terminal (texte)
# ==============================================================
set(TEXT_SOURCES
    src/text/TextDisplay.cpp
    src/text/TextInputManager.cpp
)

# ==============================================================
# Point d'entrée
# ==============================================================
set(MAIN_SOURCE src/main.cpp)

# ==============================================================
# Exécutable de base (toujours compilé, mode texte garanti)
# ==============================================================
add_executable(${PROJECT_NAME}
    ${MAIN_SOURCE}
    ${CORE_SOURCES}
    ${TEXT_SOURCES}
)

# Répertoires d'inclusion
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/text
)

# ==============================================================
# Mode graphique SFML (optionnel)
# ==============================================================
# Pour activer : installer SFML puis relancer cmake.
#
# Installation de SFML :
#   - Windows (vcpkg) : vcpkg install sfml:x64-windows
#     puis : cmake -B build -DCMAKE_TOOLCHAIN_FILE=[vcpkg]/scripts/buildsystems/vcpkg.cmake
#
#   - Windows (manuel) : télécharger depuis https://www.sfml-dev.org/download.php
#     puis : cmake -B build -DSFML_DIR=C:/chemin/vers/SFML/lib/cmake/SFML
#
#   - Linux (apt)      : sudo apt install libsfml-dev
#   - macOS (brew)     : brew install sfml
#
find_package(SFML COMPONENTS Graphics Window System CONFIG QUIET)

if(SFML_FOUND)
    message(STATUS "SFML trouvé - mode graphique activé")

    # Ajouter les sources graphiques
    target_sources(${PROJECT_NAME} PRIVATE
        src/graphical/GraphicalDisplay.cpp
        src/graphical/GraphicalInputManager.cpp
        src/graphical/SpriteManager.cpp
    )

    # Ajouter le répertoire d'inclusion graphique
    target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/src/graphical
    )

    # Définir le flag de compilation pour activer le code SFML
    target_compile_definitions(${PROJECT_NAME} PRIVATE HAS_SFML)

    # Lier les bibliothèques SFML (targets SFML 3.x)
    target_link_libraries(${PROJECT_NAME} PRIVATE
        SFML::Graphics SFML::Window SFML::System
    )
else()
    message(STATUS "SFML non trouvé - mode texte uniquement")
    message(STATUS "  Pour activer le mode graphique, installez SFML (voir README.md)")
endif()
