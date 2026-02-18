#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // Pour sleep()
#include <time.h>   // Manquait pour time()
#include "matchmaking.h"

int main() {
    printf("Debut du test demonstrateur...\n\n");

    // Init du systeme
    t_matchmaking systeme = nouveau_matchmaking();
    
    // Remplissage de la file (Membres du groupe + profs + randoms)
    printf("Ajout des participants en cours...\n");
    enregistrer_participant(&systeme, "Romain", 2500, 1);
    enregistrer_participant(&systeme, "Maxime", 800, 2);
    enregistrer_participant(&systeme, "Songul", 1200, 3);
    enregistrer_participant(&systeme, "Emre", 1240, 4);
    enregistrer_participant(&systeme, "Ceylan", 1300, 5);
    enregistrer_participant(&systeme, "Charles", 1305, 6);
    enregistrer_participant(&systeme, "Timeo", 1311, 7);
    enregistrer_participant(&systeme, "Jade", 1312, 8);
    enregistrer_participant(&systeme, "Sena", 1313, 9);
    enregistrer_participant(&systeme, "Yassine", 1314, 10);
    enregistrer_participant(&systeme, "Nabil", 1315, 11);
    enregistrer_participant(&systeme, "Ilyes", 2501, 12);
    enregistrer_participant(&systeme, "M.Weinberg", 2502, 13);
    enregistrer_participant(&systeme, "Lucien M.", 1462, 14);
    enregistrer_participant(&systeme, "Amelie S.", 1040, 15); 

    afficher_etat_matchmaking(systeme);

    // Premier test : recherche immediate (t=0)
    // Normalement c'est strict donc peu de matchs
    printf("\nTest recherche immediate (t=0)...\n");
    
    t_participant p1 = NULL;
    t_participant p2 = NULL;
    time_t maintenant = time(NULL);

    if (chercher_match(&systeme, maintenant, &p1, &p2)) {
        printf("Match trouve direct !\n");
        afficher_participant(p1);
        afficher_participant(p2);
        
        // Faut penser a free les participants sortis de l'arbre
        finaliser_participant(&p1);
        finaliser_participant(&p2);
    } else {
        printf("Pas de match pour l'instant (criteres trop stricts).\n");
    }

    // Simulation d'attente
    printf("\nOn simule 10 secondes d'attente pour elargir la tolerance...\n");
    maintenant += 10; 

    // On vide la file tant qu'il y a des matchs compatibles
    int nb_matchs = 0;
    while (chercher_match(&systeme, maintenant, &p1, &p2)) {
        nb_matchs++;
        printf(">> Match #%d :\n", nb_matchs);
        printf("   J1: "); afficher_participant(p1);
        printf("   J2: "); afficher_participant(p2);
        
        finaliser_participant(&p1);
        finaliser_participant(&p2);
        printf("--------------------------\n");
    }

    printf("\nEtat final de la file :\n");
    afficher_etat_matchmaking(systeme);

    finaliser_matchmaking(&systeme);
    printf("\nFin du programme, tout est free.\n");

    return 0;
}