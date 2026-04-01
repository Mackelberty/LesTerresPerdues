cmake_minimum_required(VERSION 3.10)
project(LesTerresPerdues LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Liste des fichiers source
set(SOURCES
    src/main.cpp
    src/Entity.cpp
    src/Player.cpp
    src/Creature.cpp
    src/Monster.cpp
    src/Animal.cpp
    src/NPC.cpp
    src/Item.cpp
    src/Inventory.cpp
    src/Chunk.cpp
    src/ProceduralGenerator.cpp
    src/World.cpp
    src/Display.cpp
    src/SaveManager.cpp
    src/InputManager.cpp
    src/Game.cpp
)

# Créer l'exécutable
add_executable(${PROJECT_NAME} ${SOURCES})

# Inclure le dossier source pour les headers
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src)
