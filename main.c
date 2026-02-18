#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include "matchmaking.h"

// Fonction utilitaire pour vider le buffer clavier
void vider_buffer() {
    char c;
    do {
        c = getchar();
    } while (c != '\n');
}


int main() {
    t_matchmaking systeme = nouveau_matchmaking();
    int choix = 0;
    int continuer = 1;
    time_t maintenant;

    char id[100];
    int elo;
    // Générateur automatique de canal
    int compteur_canal = 100; 
    
    t_participant p1 = NULL;
    t_participant p2 = NULL;

    while (continuer) {
        printf("\n--- MENU ---\n");
        printf("1. Enregistrer un nouveau joueur\n");
        printf("2. Lancer une recherche de match\n");
        printf("3. Afficher l'etat de la file d'attente\n");
        printf("4. Quitter\n");
        printf("Votre choix : ");
        
        if (scanf("%d", &choix) != 1) {
            printf("Erreur de saisie. Entrez un nombre.\n");
            vider_buffer();
            continue;
        }

        switch (choix) {
            case 1: 
                printf("Nom : ");
                scanf("%s", id);
                printf("ELO : ");
                if (scanf("%d", &elo) != 1) {
                    vider_buffer();
                    break;
                }
                int canal = compteur_canal++;
                if (enregistrer_participant(&systeme, id, elo, canal)) {
                    printf(">> Ajoute: %s (%d)\n", id, elo);
                }
                break;

            case 2: 
                maintenant = time(NULL);
                printf("Recherche a t=%ld...\n", (long)maintenant);
                
                int match_trouve = 0;
                // Boucle de recherche
                while (chercher_match(&systeme, maintenant, &p1, &p2)) {
                    match_trouve++;
                    printf("\n>>> MATCH #%d TROUVE ! <<<\n", match_trouve);
                    printf("   J1 : "); afficher_participant(p1);
                    printf("   VS\n");
                    printf("   J2 : "); afficher_participant(p2);
                    
                    finaliser_participant(&p1);
                    finaliser_participant(&p2);


                }
                
                if (match_trouve == 0) {
                    printf(">> Aucun match trouve.\n");
                } else {
                    printf(">> Fin de recherche. %d match(s) effectue(s).\n", match_trouve);
                }
                break;

            case 3: 
                afficher_etat_matchmaking(systeme);
                break;

            case 4: 
                continuer = 0;
                break;
        }
    }

    finaliser_matchmaking(&systeme);
    return 0;
}