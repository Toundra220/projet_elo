#include "matchmaking.h"
#include "arbre_matchmaking.h"
#include <stdlib.h>
#include <stdio.h>

/* Structure cachée du système (conteneur) */
typedef struct s_matchmaking_system {
    t_arbre_matchmaking racine;
} t_matchmaking_system;

t_matchmaking nouveau_matchmaking() {
    t_matchmaking_system* sys = (t_matchmaking_system*)malloc(sizeof(t_matchmaking_system));
    if (sys == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(EXIT_FAILURE);
    }
    sys->racine = ARBRE_VIDE;
    return (t_matchmaking)sys;
}

void finaliser_matchmaking(t_matchmaking* ceci) {
    if (ceci != NULL && *ceci != NULL) {
        t_matchmaking_system* sys = (t_matchmaking_system*)*ceci;
        
        // Libère tous les noeuds et les participants
        finaliser_arbre_matchmaking(&(sys->racine));
        
        free(sys);
        *ceci = MATCHMAKING_NON_INITIALISE;
    }
}

int enregistrer_participant(t_matchmaking* ceci, char* id, int elo, int canal) {
    if (ceci == NULL || *ceci == MATCHMAKING_NON_INITIALISE) return 0;

    t_matchmaking_system* sys = (t_matchmaking_system*)*ceci;
    
    // Récupération de l'heure système actuelle
    time_t now = time(NULL);
    
    // Création du participant
    t_participant p = nouveau_participant(id, elo, canal, now);
    
    // Ajout dans l'arbre AVL
    return ajouter_participant_arbre(&(sys->racine), p);
}

int chercher_match(t_matchmaking* ceci, time_t date_actuelle, t_participant* p1, t_participant* p2) {
    if (ceci == NULL || *ceci == MATCHMAKING_NON_INITIALISE) return 0;
    
    t_matchmaking_system* sys = (t_matchmaking_system*)*ceci;
    
    // Délégation à la fonction de recherche de l'arbre
    return extraire_paire_dans_arbre(&(sys->racine), date_actuelle, p1, p2);
}

void afficher_etat_matchmaking(t_matchmaking ceci) {
    if (ceci == MATCHMAKING_NON_INITIALISE) {
        printf("Système non initialisé.\n");
        return;
    }
    
    t_matchmaking_system* sys = (t_matchmaking_system*)ceci;
    
    printf("Nombre de joueurs : %d\n", nb_participants_arbre(sys->racine));
    afficher_arbre_matchmaking(sys->racine, 0);
}