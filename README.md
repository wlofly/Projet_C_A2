Nous avons choisi comme sujet de développer un jeu appelé FIGHT OR LEAVE
Ce sujet est idéal car il offre un découpage naturel en trois sous-systèmes indépendants (Moteur de jeu, Fichiers/Parser, Interface SDL) tout en couvrant l'ensemble des notions clés du cours de langage C.

1. Concept et Architecture du Projet

Le projet consiste à développer un jeu de combat d'entités au tour par tour. Toutes les créatures, leurs attaques et leurs visuels sont chargés dynamiquement depuis des fichiers externes.
Modélisation des données (Structures C)

* Stats : Structure regroupant les attributs de base (vie, atk, def, vit).
* Capacite / Action : Modélise les sorts et attaques (nom, message affiché, puissance, type d'effet, pointeur d'action).
* Personnage : Structure complexe comprenant :
    * Le nom et les statistiques (initiales et courantes).
    * Un tableau de 4 capacités.
    * Les données de dessin vectoriel ou sprites pour la face et le dos (unsigned char face[], unsigned char back[]).

2. Fonctionnalités et Répartition dans le Trinôme 

Le barème d'évaluation de l'ESGI valorisant la justification des apports individuels sur Git et dans le rapport, voici une répartition claire des responsabilités :
Étudiant 1 : Moteur de combat, IA & Calculs d'actions (Logique Métier)

* Initiative et Tour de jeu : Gestion de l'ordre d'attaque déterminé par la statistique de vitesse (vit).
* Moteur d'évaluation des capacités : Calcul des dégâts et soins en fonction de l'attaque de l'émetteur et de la défense du récepteur (Action_eval).
* Intelligence Artificielle de l'adversaire : Logique de décision de l'adversaire (opponent_turn) pour choisir la meilleure capacité selon l'état du combat.
* Conditions de victoire/défaite : Détection de la fin du combat et réinitialisation des statistiques.


Étudiant 2 : Parser de fichiers, Gestion de la mémoire & Extension Plugins

* Parser de fichiers texte : Lecture et analyse (fopen, fgets, sscanf) des fichiers de configuration de personnages.
* Format de fichier personnalisé : Extraction des blocs de caractéristiques et des instructions de dessin vectoriel (circle x, y, r rgba r,g,b,a ou line x1, y1, x2, y2).
* Gestion mémoire et Robustesse : Allocation dynamique (malloc/free) pour les listes de créatures et vérification de l'absence de fuites mémoire via valgrind.



Étudiant 3 : Interface Graphique SDL 1.2, Rendu & Événements

* Affichage de la scène de combat : Rendu des barres de vie et de statistiques dynamiques (roundedBoxRGBA).
* Interprétation du dessin vectoriel : Fonction draw_data traçant les créatures à partir des commandes lues dans le fichier.
* Gestion des événements utilisateur : Interception des clics de souris et touches clavier (SDL_PollEvent, SDL_MOUSEBUTTONUP) pour la sélection des 4 attaques.
* Interface dynamique : Affichage des messages d'action, des menus de capacité et de l'écran de victoire/défaite.



4. Engagements

* Qualité du code (9 pts) : Code propre, sans warnings, compilable avec gcc sous Ubuntu 64 bits, avec une découpe modulaire claire (.c / .h).
* Généricité et Pointeur de fonctions : L'utilisation de pointeurs de fonctions pour les actions de combat pour valoriser le niveau conceptuel.
* Note individuelle (11 pts / 21) : Clarté des commits Git et la défense de sa partie lors de la soutenance .
