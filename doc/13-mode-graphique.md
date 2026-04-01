# Chapitre 13 - Le mode graphique SFML

[<- Chapitre precedent](12-sauvegarde.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](14-pour-aller-plus-loin.md)

## Objectif

Ajouter un mode d'affichage graphique avec la bibliotheque SFML :
fenetre avec tuiles colorees, sprites thematiques, HUD et legende.
Le mode graphique est **optionnel** : le jeu fonctionne toujours en mode texte.

## Installation de SFML

### Windows (vcpkg)

```bash
vcpkg install sfml:x64-windows
cmake -B build -DCMAKE_TOOLCHAIN_FILE=[chemin_vcpkg]/scripts/buildsystems/vcpkg.cmake
```

### Linux

```bash
sudo apt install libsfml-dev
```

### macOS

```bash
brew install sfml
```

## CMake conditionnel

Le mode graphique est active **uniquement** si SFML est trouve :

```cmake
find_package(SFML COMPONENTS Graphics Window System CONFIG QUIET)

if(SFML_FOUND)
    message(STATUS "SFML trouve - mode graphique active")

    target_sources(${PROJECT_NAME} PRIVATE
        src/graphical/GraphicalDisplay.cpp
        src/graphical/GraphicalInputManager.cpp
        src/graphical/SpriteManager.cpp
    )

    target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/src/graphical
    )

    target_compile_definitions(${PROJECT_NAME} PRIVATE HAS_SFML)

    target_link_libraries(${PROJECT_NAME} PRIVATE
        SFML::Graphics SFML::Window SFML::System
    )
else()
    message(STATUS "SFML non trouve - mode texte uniquement")
endif()
```

**`target_compile_definitions(... HAS_SFML)`** definit le symbole `HAS_SFML`
pour la compilation. Dans le code, on utilise `#ifdef HAS_SFML` pour
inclure ou exclure le code graphique.

## Le point d'entree avec choix de mode

```cpp
// main.cpp
int main() {
    int mode = 1;  // texte par defaut

#ifdef HAS_SFML
    std::cout << "  1. Terminal\n  2. Graphique\n";
    // ... lire le choix
#endif

    IDisplay* display = nullptr;
    IInputManager* inputManager = nullptr;

    if (mode == 1) {
        display = new TextDisplay();
        inputManager = new TextInputManager();
    }
#ifdef HAS_SFML
    else {
        GraphicalDisplay* gfxDisplay = new GraphicalDisplay();
        gfxDisplay->init();

        // Choix du theme
        GameTheme theme = gfxDisplay->showThemeMenu();
        gfxDisplay->loadTheme(theme);

        display = gfxDisplay;
        inputManager = new GraphicalInputManager(gfxDisplay->getWindow());
    }
#endif

    Game game(display, inputManager);
    game.run();

    delete display;
    delete inputManager;
}
```

**Note :** `GraphicalInputManager` recoit une **reference** vers la fenetre
du `GraphicalDisplay`. Il ne possede pas la fenetre, il l'utilise seulement
pour lire les evenements.

## GraphicalDisplay : le rendu SFML

### Concepts SFML utilises

| Classe SFML | Utilisation |
|-------------|-------------|
| `sf::RenderWindow` | La fenetre du jeu |
| `sf::RectangleShape` | Rectangles colores (tuiles, barre de vie) |
| `sf::Text` | Texte a l'ecran (stats, messages) |
| `sf::Font` | Police de caracteres |
| `sf::Texture` | Image chargee en memoire GPU |
| `sf::Sprite` | Affichage d'une portion de texture |
| `sf::Color` | Couleurs RGBA |
| `sf::Event` | Evenements clavier/fenetre |

### Creation de la fenetre

```cpp
void GraphicalDisplay::init() {
    windowWidth = VIEW_WIDTH * TILE_PX;          // 41 * 20 = 820 pixels
    windowHeight = (VIEW_HEIGHT + 9) * TILE_PX;  // (21 + 9) * 20 = 600 pixels

    window.create(
        sf::VideoMode(sf::Vector2u(windowWidth, windowHeight)),
        "Les Terres Perdues",
        sf::Style::Titlebar | sf::Style::Close
    );
    window.setFramerateLimit(30);

    fontLoaded = loadFont();
}
```

### Chargement de la police

SFML a besoin d'un fichier de police `.ttf`. On essaie plusieurs chemins
selon le systeme d'exploitation :

```cpp
bool GraphicalDisplay::loadFont() {
    std::vector<std::string> paths = {
        "C:/Windows/Fonts/consola.ttf",     // Windows
        "/usr/share/fonts/.../DejaVuSansMono.ttf",  // Linux
        "/System/Library/Fonts/Menlo.ttc",  // macOS
    };

    for (const std::string& path : paths) {
        if (font.openFromFile(path)) return true;
    }
    return false;
}
```

### Le rendu de la carte

Pour chaque tuile visible a l'ecran :

```cpp
void GraphicalDisplay::render(const World& world, const Player& player,
                               const std::string& message) {
    window.clear(sf::Color::Black);

    bool useSprites = sprites.isLoaded();

    for (int dy = -halfH; dy <= halfH; dy++) {
        for (int dx = -halfW; dx <= halfW; dx++) {
            int screenX = (dx + halfW) * TILE_PX;
            int screenY = (dy + halfH) * TILE_PX;

            if (useSprites) {
                // Mode sprites : dessiner la tuile du tileset
                SpriteId tileSprite = SpriteManager::spriteForTile(tileType);
                sprites.drawSprite(window, tileSprite,
                                   screenX, screenY, TILE_PX);
            } else {
                // Mode fallback : rectangle colore
                tile.setPosition(sf::Vector2f(screenX, screenY));
                tile.setFillColor(getTileColor(tileType));
                window.draw(tile);
            }

            // Dessiner l'entite par-dessus
            // ...
        }
    }

    drawHUD(player, message);
    window.display();
}
```

**`window.display()`** est essentiel : il "envoie" tout ce qu'on a dessine
a l'ecran. Sans cet appel, rien ne s'affiche.

## GraphicalInputManager : les evenements SFML

En SFML 3.x, les evenements utilisent un systeme a base de variants :

```cpp
Action GraphicalInputManager::getAction() {
    while (true) {
        auto event = window.waitEvent();  // BLOQUANT
        if (!event.has_value()) continue;

        // Fenetre fermee ?
        if (event->is<sf::Event::Closed>()) {
            return Action::QUIT;
        }

        // Touche pressee ?
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            switch (key->code) {
                case sf::Keyboard::Key::Z:
                case sf::Keyboard::Key::Up:
                    return Action::MOVE_UP;
                case sf::Keyboard::Key::S:
                case sf::Keyboard::Key::Down:
                    return Action::MOVE_DOWN;
                case sf::Keyboard::Key::Q:
                case sf::Keyboard::Key::Left:
                    return Action::MOVE_LEFT;
                case sf::Keyboard::Key::D:
                case sf::Keyboard::Key::Right:
                    return Action::MOVE_RIGHT;
                case sf::Keyboard::Key::I:
                    return Action::INVENTORY;
                case sf::Keyboard::Key::F5:
                    return Action::SAVE;
                case sf::Keyboard::Key::Escape:
                    return Action::QUIT;
                default: break;
            }
        }
    }
}
```

**Differences SFML 3 vs SFML 2 :**
- `window.waitEvent()` retourne `std::optional<sf::Event>` (plus de `event.type`)
- `event->getIf<Type>()` remplace les `if (event.type == ...)`
- `sf::Keyboard::Key::Z` remplace `sf::Keyboard::Z`

## Le SpriteManager : gestion des themes

### Architecture

```mermaid
classDiagram
    class SpriteManager {
        -string basePath
        -map~string, Texture~ sheets
        -map~SpriteId, SpriteLocation~ spriteMap
        -bool loaded
        +loadTheme(GameTheme) bool
        +drawSprite(window, id, x, y, size) void
        +spriteForTile(TileType) SpriteId$
        +spriteForEntity(char) SpriteId$
    }

    class SpriteLocation {
        +string sheetFile
        +int tileX
        +int tileY
        +int tileSize
    }

    SpriteManager --> SpriteLocation : utilise
```

### Comment ca marche

Chaque theme definit une **table de correspondance** entre les `SpriteId`
(identifiants logiques) et des positions dans des feuilles de sprites :

```cpp
void SpriteManager::setupMedievalTheme() {
    basePath = findAssetsPath() + "themes/medieval/";

    // Le joueur est le sprite (col 0, ligne 0) dans Player0.png
    spriteMap[SpriteId::PLAYER] = {"Player0.png", 0, 0, 16};

    // Le slime est le sprite (col 0, ligne 0) dans Slime0.png
    spriteMap[SpriteId::MONSTER_SLIME] = {"Slime0.png", 0, 0, 16};

    // L'herbe est le sprite (col 2, ligne 1) dans Ground0.png
    spriteMap[SpriteId::TERRAIN_GRASS] = {"Ground0.png", 2, 1, 16};
    // ...
}
```

### Extraction d'un sprite depuis la feuille

```cpp
void SpriteManager::drawSprite(sf::RenderWindow& window, SpriteId id,
                                float x, float y, float targetSize) const {
    const SpriteLocation& loc = spriteMap.at(id);
    const sf::Texture& texture = sheets.at(loc.sheetFile);

    // Rectangle dans la feuille : position en pixels
    sf::IntRect rect(
        sf::Vector2i(loc.tileX * loc.tileSize, loc.tileY * loc.tileSize),
        sf::Vector2i(loc.tileSize, loc.tileSize)
    );

    sf::Sprite sprite(texture, rect);

    // Redimensionner (16px du tileset -> 20px a l'ecran)
    float scale = targetSize / (float)loc.tileSize;
    sprite.setScale(sf::Vector2f(scale, scale));
    sprite.setPosition(sf::Vector2f(x, y));

    window.draw(sprite);
}
```

### Schema d'une feuille de sprites

```
    Player0.png (128 x 240 pixels = 8 cols x 15 lignes de 16x16)

    +--+--+--+--+--+--+--+--+
    |P0|P1|G0|G1|M0|M1|A0|A1|  <- ligne 0
    +--+--+--+--+--+--+--+--+
    |  |  |  |  |  |  |  |  |  <- ligne 1
    +--+--+--+--+--+--+--+--+
    ...

    P0 = Personnage 0, frame 0  (col=0, ligne=0)
    P1 = Personnage 0, frame 1  (col=1, ligne=0)

    spriteMap[PLAYER] = {"Player0.png", tileX=0, tileY=0, tileSize=16}
    -> extrait le rectangle (0*16, 0*16, 16, 16) = (0, 0, 16, 16)
```

## Les deux themes

### Medieval (DawnLike)

- **Auteur** : DragonDePlatino
- **Licence** : CC-BY 4.0 (attribution requise)
- **Taille** : 16x16 pixels par tuile
- **Organisation** : plusieurs fichiers PNG (Player0.png, Slime0.png, Ground0.png...)

### Sci-fi (Kenney 1-Bit)

- **Auteur** : Kenney
- **Licence** : CC0 (domaine public)
- **Taille** : 16x16 pixels par tuile
- **Organisation** : un seul fichier PNG (tileset.png, 49x22 tuiles)

### Menu de selection du theme

```cpp
GameTheme GraphicalDisplay::showThemeMenu() {
    while (window.isOpen()) {
        window.clear(sf::Color(15, 15, 35));

        // Afficher les options...
        // "1. Medieval / Fantasy"
        // "2. Science-Fiction"

        window.display();

        auto event = window.waitEvent();
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Num1)
                return GameTheme::MEDIEVAL;
            if (key->code == sf::Keyboard::Key::Num2)
                return GameTheme::SCIFI;
        }
    }
    return GameTheme::MEDIEVAL;
}
```

## La legende des entites

Le HUD inclut une legende qui montre chaque type d'entite avec son
sprite ou carre colore et son nom :

```
-------------------------------------------
Terrain : [herbe] Herbe  [foret] Foret  [montagne] Montagne  ...
Entites : [@] Joueur  [M] Slime  [W] Loup  [D] Dragon  ...
Objets  : [!] Potion  [%] Nourriture  [*] Artefact  [/] Arme
-------------------------------------------
[ZQSD/Fleches] Deplacer  [I] Inventaire  [F5] Sauvegarder
```

## Diagramme des fichiers graphiques

```
src/graphical/
  GraphicalDisplay.h/cpp       <- Rendu SFML (fenetre, tuiles, HUD, legende)
  GraphicalInputManager.h/cpp  <- Evenements SFML (clavier)
  SpriteManager.h/cpp          <- Chargement sprites par theme

assets/themes/
  medieval/                    <- 15 fichiers PNG (DawnLike)
    Player0.png, Slime0.png, Ground0.png, ...
  scifi/                       <- 1 fichier PNG (Kenney)
    tileset.png
```

## Fichiers crees dans ce chapitre

```
src/graphical/
  GraphicalDisplay.h / .cpp
  GraphicalInputManager.h / .cpp
  SpriteManager.h / .cpp
assets/
  themes/medieval/  (fichiers PNG)
  themes/scifi/     (fichiers PNG)
  CREDITS.txt
```

## Points cles a retenir

1. **SFML** fournit fenetre, dessin 2D, texte, sprites et evenements.
2. La **compilation conditionnelle** (`#ifdef HAS_SFML`) rend SFML optionnel.
3. Les **feuilles de sprites** regroupent plusieurs images dans un seul fichier PNG.
4. Le `SpriteManager` isole la logique de chargement/dessin des sprites.
5. Le mode **fallback** (rectangles colores) fonctionne si les sprites ne chargent pas.
6. Toujours **crediter les auteurs** des assets graphiques (voir `assets/CREDITS.txt`).

[<- Chapitre precedent](12-sauvegarde.md) | [Sommaire](00-sommaire.md) | [Chapitre suivant ->](14-pour-aller-plus-loin.md)
