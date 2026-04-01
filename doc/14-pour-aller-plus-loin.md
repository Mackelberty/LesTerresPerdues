# Chapitre 14 - Pour aller plus loin

[<- Chapitre precedent](13-mode-graphique.md) | [Sommaire](00-sommaire.md)

## Felicitations !

Si vous avez suivi tous les chapitres, vous avez construit un jeu complet
qui met en oeuvre les concepts fondamentaux du C++ :

- Heritage et polymorphisme
- Classes abstraites et interfaces
- Gestion manuelle de la memoire
- Conteneurs STL
- Lecture/ecriture de fichiers
- Generation procedurale
- Compilation conditionnelle
- Design patterns (Interface, Strategy, Serialisation)

## Idees d'ameliorations

Voici des pistes pour enrichir le jeu. Chacune est classee par difficulte
et par concepts C++ mis en pratique.

### Niveau 1 - Facile

**Ajouter de nouveaux monstres**
- Creer un `Zombie`, un `Squelette` ou un `Gobelin`.
- Chacun avec des stats et un comportement different.
- *Concept : heritage, polymorphisme.*

**Ajouter des types de terrain**
- Neige, lave, marais... avec des effets (ralentissement, degats).
- *Concept : enum, switch, design.*

**Ameliorer le HUD**
- Afficher un mini-map, l'experience, le niveau.
- *Concept : SFML drawing.*

**Messages plus detailles**
- Historique des messages (afficher les 3 derniers).
- *Concept : `std::deque`, gestion de strings.*

### Niveau 2 - Intermediaire

**Systeme de quetes**
- Les PNJ donnent des missions (tuer un monstre, trouver un objet).
- *Concept : nouvelle classe `Quest`, relation entre objets.*

**Pathfinding A***
- Les monstres contournent les obstacles au lieu de foncer tout droit.
- *Concept : algorithme de recherche de chemin, `priority_queue`.*

**Systeme de niveaux (XP)**
- Le joueur gagne de l'experience en tuant des monstres.
- A chaque niveau, ses stats augmentent.
- *Concept : gestion d'etat, formules mathematiques.*

**Animation des sprites**
- DawnLike fournit 2 frames par personnage (frame 0 et frame 1).
- Alterner entre les deux pour animer les creatures.
- *Concept : timer SFML, gestion d'etats.*

**Sons et musique**
- Ajouter des effets sonores (combat, ramassage, musique d'ambiance).
- *Concept : `sf::Sound`, `sf::Music` (SFML Audio).*

### Niveau 3 - Avance

**Smart pointers**
- Remplacer tous les `new`/`delete` par `std::unique_ptr`.
- `vector<Entity*>` -> `vector<unique_ptr<Entity>>`.
- *Concept : RAII, possession automatique, `std::move`.*

**Multijoueur local**
- Deux joueurs dans le meme monde, ecran partage.
- *Concept : gestion de plusieurs viewports SFML.*

**Reseau**
- Jouer a distance avec un serveur et des clients.
- *Concept : sockets, serialisation reseau, architecture client-serveur.*

**Scripting Lua**
- Les PNJ et les quetes sont definis dans des fichiers Lua.
- *Concept : integration d'un langage de script, API C/Lua.*

**Eclairage dynamique**
- Le joueur a un champ de vision limite (brouillard de guerre).
- Algorithme de raycasting pour la visibilite.
- *Concept : algorithme geometrique, optimisation.*

## Restructurations possibles

### Passer aux smart pointers

```cpp
// Avant (gestion manuelle) :
class Chunk {
    std::vector<Entity*> entities;
    ~Chunk() {
        for (Entity* e : entities) delete e;
    }
};

// Apres (smart pointers) :
class Chunk {
    std::vector<std::unique_ptr<Entity>> entities;
    // Pas besoin de destructeur ! La liberation est automatique.
};
```

### Systeme de composants (ECS)

Au lieu d'une hierarchie rigide (Entity -> Creature -> Monster), on peut
utiliser un systeme de composants ou chaque entite est un ensemble de
"comportements" :

```
Entite = ID + composants

Monstre = Position + Sprite + Health + AI_Chase + Drops
Animal  = Position + Sprite + Health + AI_Flee
Objet   = Position + Sprite + Pickup
PNJ     = Position + Sprite + Dialogue + Heal
```

C'est plus flexible mais plus complexe. A explorer en projet avance.

## Ressources

### C++
- [cppreference.com](https://en.cppreference.com) - Reference complete du langage
- [learncpp.com](https://www.learncpp.com) - Tutoriel progressif

### SFML
- [sfml-dev.org](https://www.sfml-dev.org/documentation) - Documentation officielle
- [SFML 3.x Migration Guide](https://www.sfml-dev.org/tutorials) - Differences avec SFML 2

### Assets graphiques gratuits
- [opengameart.org](https://opengameart.org) - Sprites et tilesets libres
- [kenney.nl](https://kenney.nl) - Assets CC0 (domaine public)
- [itch.io/game-assets](https://itch.io/game-assets/free) - Assets gratuits

### Algorithmes de jeu
- [Red Blob Games](https://www.redblobgames.com) - Tutoriels visuels (pathfinding, grilles, generation procedurale)

## Conclusion

Ce projet vous a montre comment construire un jeu complet en C++ avec une
architecture propre et modulaire. Les principes appris ici (separation des
responsabilites, polymorphisme, gestion de la memoire) s'appliquent bien
au-dela du jeu video, dans tout projet logiciel.

Le code source complet est disponible dans ce depot. Utilisez-le comme
reference, mais essayez de reconstruire le projet par vous-meme en suivant
les chapitres. C'est en ecrivant du code qu'on apprend vraiment.

Bon courage et bon jeu !

[<- Chapitre precedent](13-mode-graphique.md) | [Sommaire](00-sommaire.md)
