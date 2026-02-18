# Structure de Données Avancées : Matchmaking ELO (AVL)

# Auteurs

- Guilbert Maxime
- Lesur Romain

# Description

Ce projet implémente un système de gestion de file d'attente pour un jeu compétitif. La structure de données centrale est un Arbre Binaire de Recherche Équilibré (AVL), choisi pour garantir des performances optimales (O(log N)) lors des opérations d'ajout et de recherche de match.

Le système trouve des matchs en fonction de la proximité des scores ELO et de la durée d'attente. Plus un joueur attend, plus la tolérance d'écart d'ELO s'élargit.

# Compilation

Pour compiler tous les programmes, ouvrez un terminal à la racine du projet et tapez :

make


Ceci génère deux exécutables à la racine : matchmaking_app.exe et demonstrateur.exe.

Pour supprimer les fichiers compilés et repartir de zéro :

make clean


# Utilisation

Le projet offre deux programmes principaux pour tester et utiliser la bibliothèque.

1. Mode Interactif

Permet d'ajouter des joueurs manuellement et de lancer la recherche de match quand vous le souhaitez.

./matchmaking_app.exe


Options du Menu :

- 1. Enregistrer un nouveau joueur : Vous entrez le Nom et l'ELO. Le canal de communication est attribué automatiquement par le système.

- 2. Lancer une recherche de match : Tente de vider la file en trouvant tous les matchs compatibles à cet instant T.

- 3. Afficher l'état de la file d'attente : Affiche la structure de l'arbre AVL (ordonné par ELO).

- 4. Quitter : Termine le programme et libère la mémoire.


2. Mode Démonstration (Simulation de charge)

Exécute une séquence d'ajout prédéfinie et simule une attente de 10 secondes pour tester le comportement de la tolérance :

./demonstrateur.exe


# Points importants

Le projet utilise l'encapsulation : l'utilisateur manipule les objets via les fonctions (bibliothèques) et ne peut pas modifier directement la structure interne de l'AVL.

La tolérance ELO est calculée ainsi : Tolérance = 50 + (10 * Temps d'attente).

La mémoire allouée pour les nœuds et les participants est gérée dynamiquement par les fonctions finaliser_... (destruction propre).

# En cas de problème

Erreur : No such file or directory
Vérifiez que vous êtes bien à la racine du projet et que vous lancez l'exécutable avec ./matchmaking_app.exe ou ./demonstrateur.exe.

Erreur de compilation :
Vérifiez que le dossier obj/ existe (mkdir -p obj).

# Licence

Projet de Structure de Données - Université Catholique de Lille - 2025