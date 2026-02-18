opt = -c -Wall -Wextra -std=c99 -Iinclude
objets = obj
src = src
inc = include

# Configuration des modules
element = participant
conteneur = avl

# Définition des objets pour l'élément
ifeq (${element}, participant)
	obj_element = ${objets}/participant.o
endif

# Définition des objets pour le conteneur
ifeq (${conteneur}, avl)
	obj_conteneur = ${objets}/arbre_matchmaking.o ${objets}/matchmaking.o
endif

# Cible principale
matchmaking_app.exe : ${objets}/main.o ${obj_element} ${obj_conteneur}
	gcc -o matchmaking_app.exe ${objets}/main.o ${obj_element} ${obj_conteneur} -lm

demonstrateur.exe: ${objets}/demonstrateur.o ${obj_element} ${obj_conteneur}
	gcc -o $@ ${objets}/demonstrateur.o ${obj_element} ${obj_conteneur} -lm

# --- Compilation des fichiers .c en .o ---

# Compilation du Participant (dans src/)
${objets}/participant.o : ${src}/participant.c ${inc}/participant.h
	gcc ${opt} ${src}/participant.c
	mv participant.o ${objets}/participant.o

# Compilation de l'Arbre de Matchmaking (dans src/)
${objets}/arbre_matchmaking.o : ${src}/arbre_matchmaking.c ${inc}/arbre_matchmaking.h ${inc}/participant.h
	gcc ${opt} ${src}/arbre_matchmaking.c
	mv arbre_matchmaking.o ${objets}/arbre_matchmaking.o

# Compilation du Gestionnaire de Matchmaking (dans src/)
${objets}/matchmaking.o : ${src}/matchmaking.c ${inc}/matchmaking.h ${inc}/arbre_matchmaking.h ${inc}/participant.h
	gcc ${opt} ${src}/matchmaking.c
	mv matchmaking.o ${objets}/matchmaking.o

# Compilation du Main (à la racine)
${objets}/main.o : main.c ${inc}/matchmaking.h
	gcc ${opt} main.c
	mv main.o ${objets}/main.o

# Compilation du Démonstrateur (à la racine)
${objets}/demonstrateur.o : demonstrateur.c ${inc}/matchmaking.h
	gcc ${opt} demonstrateur.c
	mv demonstrateur.o ${objets}/demonstrateur.o
# --- Nettoyage ---

clean:
	rm -f *.exe.stackdump
	rm -f *.exe
	rm -f matchmaking_app demonstrateur.exe

cleaner: clean
	rm -f ${objets}/*.o