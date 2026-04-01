# Chapitre 2 - Preparation de l'environnement

[<- Chapitre precedent](01-introduction.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](03-concepts-cpp.md)

## Outils necessaires

### Compilateur C++17

- **Windows** : Visual Studio Build Tools (MSVC) ou MinGW-w64
- **Linux** : `sudo apt install g++` (g++ 7+ pour C++17)
- **macOS** : `xcode-select --install` (clang)

### CMake

CMake est un outil qui genere les fichiers de compilation (Makefile, projet Visual Studio, etc.)
a partir d'un fichier de configuration `CMakeLists.txt`.

- **Windows** : Installe avec Visual Studio, ou telecharger depuis cmake.org
- **Linux** : `sudo apt install cmake`
- **macOS** : `brew install cmake`

## Structure initiale du projet

Creez les dossiers suivants :

```
LesTerresPerdues/
  CMakeLists.txt
  src/
    main.cpp
    core/
    text/
```

## Le fichier CMakeLists.txt minimal

```cmake
cmake_minimum_required(VERSION 3.10)
project(LesTerresPerdues LANGUAGES CXX)

# On utilise le standard C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
```

**Explications :**
- `cmake_minimum_required` : version minimale de CMake requise.
- `project(...)` : nom du projet et langage utilise.
- `CMAKE_CXX_STANDARD 17` : active les fonctionnalites C++17 (enum class, auto, etc.).

## Premier programme de test

Creez `src/main.cpp` :

```cpp
#include <iostream>

int main() {
    std::cout << "Les Terres Perdues" << std::endl;
    return 0;
}
```

Ajoutez dans `CMakeLists.txt` :

```cmake
add_executable(${PROJECT_NAME} src/main.cpp)
```

## Compiler et executer

```bash
# Generer les fichiers de compilation
cmake -B build

# Compiler
cmake --build build

# Executer
./build/LesTerresPerdues          # Linux/Mac
.\build\Debug\LesTerresPerdues.exe  # Windows
```

Si vous voyez `Les Terres Perdues` s'afficher, tout est pret.

## Organisation CMake au fur et a mesure

Au fil du tutoriel, nous ajouterons des fichiers source. Le `CMakeLists.txt` final
listera tous les `.cpp` et les repertoires d'inclusion :

```cmake
# Sources du jeu (logique)
set(CORE_SOURCES
    src/core/Entity.cpp
    src/core/Player.cpp
    # ... on ajoutera les fichiers un par un
)

# Sources de l'affichage texte
set(TEXT_SOURCES
    src/text/TextDisplay.cpp
    src/text/TextInputManager.cpp
)

add_executable(${PROJECT_NAME}
    src/main.cpp
    ${CORE_SOURCES}
    ${TEXT_SOURCES}
)

# Dire au compilateur ou trouver les .h
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/text
)
```

**Regle importante** : a chaque fois que vous creez un nouveau fichier `.cpp`,
ajoutez-le dans `CMakeLists.txt` et recompilez.

## Resume

- CMake gere la compilation de maniere portable (Windows, Linux, Mac).
- La commande `cmake -B build && cmake --build build` suffit pour compiler.
- Organisez vos fichiers dans des sous-dossiers (`core/`, `text/`, `graphical/`).
- Ajoutez chaque nouveau `.cpp` dans `CMakeLists.txt`.

[<- Chapitre precedent](01-introduction.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](03-concepts-cpp.md)
