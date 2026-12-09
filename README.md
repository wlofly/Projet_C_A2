# FIGHT OR LEAVE

Nous avons choisi comme sujet de développer un jeu appelé **FIGHT OR LEAVE** (basé sur le guide « ESGI Monster Fight », version simplifiée).
Ce sujet est idéal car il se découpe naturellement en trois parties indépendantes (Combat, Fichiers, Affichage SDL) tout en couvrant les notions clés du cours de langage C.

## Lancer le jeu

```bash
make
./dist/monster_fight
```

Le programme de test de l'affichage se lance avec `make test_display && ./dist/test_display`.

**Commandes en jeu :**

* **Menu** : « Jouer », « Difficulté » (Facile / Normal / Difficile, clic pour changer) et « Quitter ».
* **Choix du monstre** : clic sur un monstre ; l'adversaire est tiré au hasard. `Échap` = retour au menu.
* **Combat** : clic sur un des 4 boutons = utiliser une capacité · `Maj` + `1`/`2`/`3` = sauvegarder dans l'emplacement 1, 2 ou 3 · `1`/`2`/`3` = recharger un emplacement · `N` = recommencer le combat · `Échap` = retour au menu.
* **Fin de combat** : clic pour revenir au menu. Croix de la fenêtre = quitter.

---

## 1. Concept

Un jeu de combat de monstres au tour par tour. Tous les monstres (stats, capacités, dessin) sont chargés depuis des fichiers texte du dossier `data/`.

### Règles du jeu

* Chaque monstre a des PV, une attaque, une défense, une vitesse et jusqu'à 4 capacités.
* Une capacité a un nom, une puissance et un effet :
  * **attaque** : inflige des dégâts ;
  * **soin** : le lanceur récupère « puissance » PV (sans dépasser son maximum) ;
  * **poison** : la cible perd 10 % de ses PV max à la fin de chaque tour, pendant 3 tours ;
  * **boost** : attaque +50 % pendant 3 tours.
* **Dégâts** = puissance × attaque ÷ (2 × défense), multipliés par un hasard entre 85 % et 100 %, au minimum 1.
* À chaque tour, le joueur clique une capacité et l'ordinateur choisit la sienne. Le plus rapide agit en premier (tirage au sort en cas d'égalité) ; si le second est KO, il ne joue pas.
* **IA**, selon la difficulté choisie dans le menu :
  * **Facile** : capacité au hasard ;
  * **Normal** : se soigne si ses PV < 30 %, sinon empoisonne si l'adversaire ne l'est pas (une fois sur deux), sinon utilise l'attaque la plus puissante ;
  * **Difficile** : essaie chaque capacité sur une copie de la partie et garde celle qui donne le meilleur écart de PV.
* Le combat s'arrête quand un monstre arrive à 0 PV.

### Modélisation des données (`src/game.h`)

Les structures ne contiennent **aucun pointeur** (seulement des nombres et des tableaux de taille fixe) : copier un monstre se fait avec `a = b;` et sauvegarder une partie avec un seul `fwrite`.

* `EffectType` (enum) : `ATTACK`, `HEAL`, `POISON`, `BOOST`.
* `AILevel` (enum) : `EASY`, `NORMAL`, `HARD`.
* `Ability` : nom, puissance, effet.
* `Shape` : une forme de dessin (cercle `'c'`, rectangle `'r'` ou ligne `'l'`), sa position, sa taille et sa couleur.
* `Monster` : nom, PV / PV max, atk, def, vitesse, compteurs de poison et de boost, 4 capacités, jusqu'à 30 formes.
* `Game` : le monstre du joueur, celui de l'adversaire, les 5 derniers messages, le tour, l'état de fin, le gagnant, le niveau de l'IA et les statistiques de dégâts.
* `Score` : nom du monstre vainqueur et nombre de tours.

Côté affichage, `src/display.h` définit l'enum `ScreenState` (`MENU`, `MONSTER_CHOICE`, `FIGHT`, `END`).

### Fichiers du projet

| Fichier | Qui | Contenu |
|---|---|---|
| `src/game.h` | Les 3 | Structures et prototypes du combat et des fichiers |
| `src/fight.c` | Étudiant 1 | Règles du combat : dégâts, effets, tours, IA |
| `src/files.c` | Étudiant 2 | Lecture des monstres, liste dynamique, sauvegardes, scores |
| `src/display.c` / `src/display.h` | Étudiant 3 | Fenêtre SDL, menus, dessin, barres de vie, boutons, clics |
| `src/main.c` | E1 + E3 | Boucle du jeu : gérer les écrans, lire les clics et touches, jouer le tour, dessiner |
| `src/test_display.c` | Étudiant 3 | Programme de test de l'affichage avec des monstres remplis à la main |
| `Makefile`, `data/*.txt`, `README.md` | Les 3 | Compilation, monstres, documentation |

### Format d'un fichier de monstre (`data/dragon.txt`)

Un mot-clé par ligne, `#` en début de ligne pour les commentaires, pas d'espace dans les noms de capacités (utiliser `_`). Les formes sont dessinées dans l'ordre (du fond vers l'avant), dans un carré d'environ 200 × 200 pixels. Un mot-clé inconnu ou une ligne mal écrite est signalé avec le numéro de la ligne.

```
# Dragon
nom Dragon
# pv atk def vit
stats 114 50 43 30
# nom effet puissance (effet : attaque, soin, poison ou boost)
power Griffe attaque 36
power Souffle attaque 44
power Regeneration soin 8
power Rage boost 0
# x y largeur hauteur r g b
rect 62 100 88 60 170 35 30
# x y rayon r g b
circle 160 56 22 170 35 30
# x1 y1 x2 y2 r g b
line 148 40 122 12 240 230 200
```

`data/list.txt` contient un chemin de fichier de monstre par ligne. Le jeu propose 9 monstres : Dragon, Elfe, Golem, Phenix, Kraken, Loup, Spectre, Araignee et Licorne.

## 2. Répartition dans le trinôme

Le barème de l'ESGI valorise la justification des apports individuels sur Git et dans le rapport.

### Étudiant 1 : Moteur de combat (`fight.c`)

* `compute_damage` : formule des dégâts, avec le bonus de boost.
* `add_message` : journal des 5 derniers messages.
* `use_ability` : appliquer l'effet (attaque, soin, poison, boost) grâce à un **tableau de pointeurs de fonctions** (un par effet) à la place d'un `switch`.
* `end_of_turn` : dégâts du poison et décompte des effets.
* `ai_decide` : choix de l'ordinateur selon les 3 niveaux (`ai_choice` pour le niveau Normal, simulation sur une copie de la partie pour le niveau Difficile).
* `play_turn` / `new_game` : ordre d'attaque selon la vitesse, détection de la victoire ou de la défaite.
* Statistiques de dégâts infligés / reçus (poison compris), affichées en fin de combat.

### Étudiant 2 : Fichiers et données (`files.c`)

* `load_monster` : lecture d'un fichier de monstre (`fopen`, `fgets`, `sscanf`), avec des messages d'erreur clairs (numéro de ligne) pour les fichiers mal écrits.
* `load_all_monsters` : liste de tous les monstres dans un tableau dynamique (`realloc`), libéré en fin de programme.
* `save_game` / `load_game` : sauvegarde binaire (`fwrite` / `fread`) protégée par une signature, pour refuser un fichier qui n'est pas une sauvegarde.
* `save_game_slot` / `load_game_slot` : 3 emplacements de sauvegarde (`save1.dat` à `save3.dat`).
* `append_score` / `load_sorted_scores` : tableau des scores (victoires et nombre de tours) dans `scores.dat`, trié avec `qsort`.
* `print_monster`, `print_top_scores` : affichage d'un monstre et des scores dans le terminal.
* `run_simulation` : simulateur d'équilibrage simplifié (1000 combats par paire de monstres, avec des attaques de base). Cette fonction n'est pas appelée par le jeu.
* Création et équilibrage des 9 monstres du dossier `data/`.

### Étudiant 3 : Affichage SDL 1.2 (`display.c`)

* `openWindow` : fenêtre 800 × 600.
* `drawMenu` / `menuClicked` : menu principal avec le choix de la difficulté.
* `drawMonsterChoice` / `monsterClicked` : grille de choix du monstre, avec un aperçu de chaque monstre.
* `drawMonster` : dessin des formes lues dans le fichier (`filledCircleRGBA`, `SDL_FillRect`, `lineRGBA`), avec mise à l'échelle et retournement pour l'adversaire.
* `drawHealthBar` : barre verte / jaune / rouge et texte « PV/PV max », **animée** (les PV descendent ou montent progressivement ; les boutons sont bloqués pendant l'animation).
* `drawButtons` / `buttonClicked` : grille de 4 boutons colorés selon l'effet, **survol** en surbrillance, détection du clic (`SDL_PollEvent`, `SDL_MOUSEBUTTONUP`).
* `drawMessages` / `drawGame` : journal et écran de combat complet.
* `drawEndScreen` : écran de victoire ou de défaite, avec le nombre de tours, les dégâts infligés et reçus et les 5 meilleurs scores.

## 3. Calendrier

| Quand | Quoi |
|---|---|
| 25 → 27 oct. | Phase 0, ensemble : installation, `game.h`, `Makefile`, fichiers vides qui compilent |
| 28 oct. → 8 nov. | Phase 1 : chacun code sa partie |
| 9 → 17 nov. | Phase 2 : assemblage dans `main.c`, le jeu se joue à la souris |
| 18 nov. | Rendu du prototype |
| 19 nov. → 2 déc. | Phase 3 : améliorations |
| 3 → 9 déc. | Phase 4 : corrections, rapport, répétition de la soutenance |
| 9 / 10 déc. | Rendu final / soutenance |

## 4. Engagements

* **Qualité du code** : compilé avec gcc et `-Wall -Wextra`, découpé en modules clairs (`.c` / `.h`) dans `src/`.
* **Types structurés et énumérations** : `Monster`, `Ability`, `Shape`, `Game`, `Score` ; `EffectType`, `AILevel`, `ScreenState`.
* **Généricité** : tableau de pointeurs de fonctions pour les effets (E1) et `qsort` avec sa fonction de comparaison (E2).
* **Robustesse** : fichiers de monstres faux signalés avec un message, sauvegardes vérifiées par une signature, boucle à environ 60 images par seconde, tableaux dynamiques libérés à la fin.
* **Note individuelle** : commits Git et défense de sa partie lors de la soutenance.
