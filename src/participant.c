#include "participant.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

/* Définition de la structure opaque */
struct s_participant {
    char* id;
    int elo;
    int canal;
    time_t date_enregistrement;
};

t_participant nouveau_participant(char* id, int elo, int canal, time_t date_enregistrement) {
    t_participant p = (t_participant)malloc(sizeof(struct s_participant));
    if (p == NULL) {
        fprintf(stderr, "Erreur allocation participant");
        exit(EXIT_FAILURE);
    }
    
    if (id != NULL) {
        size_t longueur = strlen(id);
        p->id = (char*)malloc((longueur + 1) * sizeof(char));
        
        if (p->id == NULL) {
            fprintf(stderr, "Erreur allocation ID participant");
            free(p);
            exit(EXIT_FAILURE);
        }
        
        strcpy(p->id, id);
    } else {
        p->id = NULL;
    }
    
    p->elo = elo;
    p->canal = canal;
    p->date_enregistrement = date_enregistrement;
    return p;
}

void finaliser_participant(t_participant* ceci) {
    if (ceci != NULL && *ceci != NULL) {
        if ((*ceci)->id != NULL) {
            free((*ceci)->id);
        }
        free(*ceci);
        *ceci = NULL;
    }
}

void afficher_participant(t_participant ceci) {
    if (ceci != NULL) {
        printf("[%s] ELO:%d (Canal:%d, Time:%ld)\n", 
               ceci->id ? ceci->id : "Inconnu", 
               ceci->elo, 
               ceci->canal, 
               (long)ceci->date_enregistrement);
    }
}

int get_elo_participant(t_participant ceci) {
    return (ceci != NULL) ? ceci->elo : 0;
}

time_t get_date_participant(t_participant ceci) {
    return (ceci != NULL) ? ceci->date_enregistrement : 0;
}

char* get_id_participant(t_participant ceci) {
    return (ceci != NULL) ? ceci->id : NULL;
}

int sont_compatibles(t_participant p1, t_participant p2, time_t date_actuelle) {
    if (p1 == NULL || p2 == NULL) return 0;

    int diff_elo = abs(p1->elo - p2->elo);
    
    // Calcul du temps d'attente maximum entre les deux joueurs
    time_t attente_p1 = date_actuelle - p1->date_enregistrement;
    time_t attente_p2 = date_actuelle - p2->date_enregistrement;
    time_t max_attente = (attente_p1 > attente_p2) ? attente_p1 : attente_p2;

    // Formule de tolérance : Base de 50 points + 10 points par seconde d'attente
    // À ajuster selon les besoins du jeu
    int tolerance = 50 + (int)(max_attente * 10);

    return diff_elo <= tolerance;
}