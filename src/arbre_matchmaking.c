#include "arbre_matchmaking.h"
#include <stdlib.h>
#include <stdio.h>

/* --- Gestion de la hauteur et Utilitaires --- */

int hauteur(t_arbre_matchmaking a) {
    if (est_arbre_vide(a)){
        return -1;
    } 
    return a->la_hauteur;
}

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

void mettre_a_jour_hauteur(t_arbre_matchmaking a) {
    if (a != ARBRE_VIDE) {
        a->la_hauteur = 1 + max_int(hauteur(a->la_gauche), hauteur(a->la_droite));
    }
}


void rotation_gauche(t_arbre_matchmaking* ceci) {
    // Le pivot est l'enfant droit
    t_arbre_matchmaking pivot = (*ceci)->la_droite;
    
    // Le sous-arbre gauche du pivot devient le sous-arbre droit de la racine actuelle
    (*ceci)->la_droite = pivot->la_gauche;
    
    // La racine actuelle devient le fils gauche du pivot
    pivot->la_gauche = *ceci;
    
    // Mise à jour des hauteurs
    mettre_a_jour_hauteur(*ceci);
    mettre_a_jour_hauteur(pivot);
    
    // Le pivot devient la nouvelle racine de ce sous-arbre
    *ceci = pivot;
}

void rotation_droite(t_arbre_matchmaking* ceci) {
    // Le pivot est l'enfant gauche
    t_arbre_matchmaking pivot = (*ceci)->la_gauche;
    
    //meme logique que rotation_gauche mais inversée
    (*ceci)->la_gauche = pivot->la_droite;
    pivot->la_droite = *ceci;
    
    mettre_a_jour_hauteur(*ceci);
    mettre_a_jour_hauteur(pivot);
    
    *ceci = pivot;
}

void equilibrer_arbre(t_arbre_matchmaking* ceci) {
    if (est_arbre_vide(*ceci)) return;

    mettre_a_jour_hauteur(*ceci);
    
    int desequilibre = hauteur((*ceci)->la_gauche) - hauteur((*ceci)->la_droite);

    // Déséquilibre à Gauche
    if (desequilibre > 1) {
        // Cas dauche droite
        if (hauteur((*ceci)->la_gauche->la_gauche) < hauteur((*ceci)->la_gauche->la_droite)) {
            rotation_gauche(&((*ceci)->la_gauche));
        }
        // Cas Gauche-Gauche
        rotation_droite(ceci);
    } 
    // Déséquilibre à Droite
    else if (desequilibre < -1) {
        // Cas droite gauche
        if (hauteur((*ceci)->la_droite->la_droite) < hauteur((*ceci)->la_droite->la_gauche)) {
            rotation_droite(&((*ceci)->la_droite));
        }
        // Cas Droite-Droite
        rotation_gauche(ceci);
    }
}



t_arbre_matchmaking nouveau_noeud_matchmaking(t_participant participant) {
    t_arbre_matchmaking noeud = (t_arbre_matchmaking)malloc(sizeof(t_noeud_matchmaking));
    if (noeud == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(EXIT_FAILURE);
    }
    noeud->le_participant = participant;
    noeud->la_gauche = ARBRE_VIDE;
    noeud->la_droite = ARBRE_VIDE;
    noeud->la_hauteur = 0;
    return noeud;
}

int est_arbre_vide(t_arbre_matchmaking ceci) {
    return ceci == ARBRE_VIDE;
}

void finaliser_arbre_matchmaking(t_arbre_matchmaking* ceci) {
    if (!est_arbre_vide(*ceci)) {
        finaliser_arbre_matchmaking(&((*ceci)->la_gauche));
        finaliser_arbre_matchmaking(&((*ceci)->la_droite));
        
        // On libere le participant stocker dans le noeud
        finaliser_participant(&((*ceci)->le_participant));
        
        free(*ceci);
        *ceci = ARBRE_VIDE;
    }
}

void afficher_arbre_matchmaking(t_arbre_matchmaking ceci, int decalage) {
    if (est_arbre_vide(ceci)) return;

    // Affichage Infixe (racine au milieu)
    afficher_arbre_matchmaking(ceci->la_droite, decalage + 1);
    
    for (int i = 0; i < decalage; i++) printf("    ");
    
    printf("%s (%d) [h=%d]\n", 
           get_id_participant(ceci->le_participant), 
           get_elo_participant(ceci->le_participant),
           ceci->la_hauteur);
    
    afficher_arbre_matchmaking(ceci->la_gauche, decalage + 1);
}

int ajouter_participant_arbre(t_arbre_matchmaking* ceci, t_participant p) {
    if (est_arbre_vide(*ceci)) {
        *ceci = nouveau_noeud_matchmaking(p);
        return 1;
    }

    int elo_p = get_elo_participant(p);
    int elo_courant = get_elo_participant((*ceci)->le_participant);
    //on regarde si le nouveua participant doit aller a gauche ou a droite
    if (elo_p < elo_courant) {
        ajouter_participant_arbre(&((*ceci)->la_gauche), p);
    } else {
        ajouter_participant_arbre(&((*ceci)->la_droite), p);
    }

    // Rééquilibrage
    equilibrer_arbre(ceci);
    return 1;
}

int nb_participants_arbre(t_arbre_matchmaking ceci) {
    if (est_arbre_vide(ceci)){
        return 0;
    }
    return 1 + nb_participants_arbre(ceci->la_gauche) + nb_participants_arbre(ceci->la_droite);
}


t_participant get_max(t_arbre_matchmaking a) {
    if (est_arbre_vide(a)){
        return NULL;
    }
    if (a->la_droite == ARBRE_VIDE){
        //si le sous-arbre droit est vide, on est au maximum
        return a->le_participant;
    }
    //on se deplace a droite tant que possible
    return get_max(a->la_droite);
}

t_participant get_min(t_arbre_matchmaking a) {
    // meme logique que get_max mais a gauche
    if (est_arbre_vide(a)){
        return NULL;
    }
    if (a->la_gauche == ARBRE_VIDE){
        return a->le_participant;
    }
    return get_min(a->la_gauche);
}



t_participant detacher_max(t_arbre_matchmaking* a) {
    if (est_arbre_vide(*a)){
        return NULL;
    }

    if ((*a)->la_droite == ARBRE_VIDE) {
        // C'est le max
        t_participant res = (*a)->le_participant;
        t_arbre_matchmaking temp = *a;
        *a = (*a)->la_gauche; // On remonte le fils gauche s'il existe
        free(temp);
        
        // Pas besoin d'équilibrer ici car on est au bout, mais il faut équilibrer les parents
        return res; 
    }
    
    t_participant res = detacher_max(&((*a)->la_droite));
    equilibrer_arbre(a); // Rééquilibrage en remontant
    return res;
}

t_participant detacher_min(t_arbre_matchmaking* a) {
    //meme logique que detacher_max mais a gauche
    if (est_arbre_vide(*a)) return NULL;

    if ((*a)->la_gauche == ARBRE_VIDE) {
        t_participant res = (*a)->le_participant;
        t_arbre_matchmaking temp = *a;
        *a = (*a)->la_droite;
        free(temp);
        return res;
    }

    t_participant res = detacher_min(&((*a)->la_gauche));
    equilibrer_arbre(a);
    return res;
}

void supprimer_participant_arbre(t_arbre_matchmaking* a, t_participant p) {
    if (est_arbre_vide(*a)) return;

    t_participant courant = (*a)->le_participant;

    if (courant == p) {
        // Cas 1 : Noeud à supprimer trouvé
        t_arbre_matchmaking a_supprimer = *a;

        if ((*a)->la_gauche == ARBRE_VIDE || (*a)->la_droite == ARBRE_VIDE) {
            // Cas 1a : 0 ou 1 enfant
            t_arbre_matchmaking fils = ((*a)->la_gauche != ARBRE_VIDE) ? (*a)->la_gauche : (*a)->la_droite; //condition ternaire pour trouver le fils existant
            *a = fils;
            free(a_supprimer); // On libère le noeud, mais pas le participant car il est géré ailleurs
        } else {
            // Cas 1b : 2 enfants. On remplace par le max de gauche
            (*a)->le_participant = detacher_max(&((*a)->la_gauche));
        }
    } else {
        // Cas 2 : Recherche récursive
        int elo_cible = get_elo_participant(p);
        int elo_courant = get_elo_participant(courant);

        // Si les ELOs sont égaux, on doit quand même chercher par pointeur 
        // ou utiliser une logique stricte si on gère les doublons d'ELO à droite.
        // Ici on assume la même logique que l'insertion.
        if (elo_cible < elo_courant) {
            supprimer_participant_arbre(&((*a)->la_gauche), p);
        } else {
            supprimer_participant_arbre(&((*a)->la_droite), p);
        }
    }

    equilibrer_arbre(a);
}


int extraire_paire_dans_arbre(t_arbre_matchmaking* ceci, time_t date_actuelle, t_participant* p1, t_participant* p2) {
    if (est_arbre_vide(*ceci)) return 0;

    t_participant racine = (*ceci)->le_participant;
    t_participant candidat = NULL;

    /* Stratégie :
       Dans un arbre trié par ELO, les joueurs les plus proches en niveau sont :
       1. Le voisin immédiat inférieur (Max du sous-arbre gauche)
       2. Le voisin immédiat supérieur (Min du sous-arbre droit)
    */

    // Test 1 : Voisin de gauche
    if (!est_arbre_vide((*ceci)->la_gauche)) {
        candidat = get_max((*ceci)->la_gauche);
        if (sont_compatibles(racine, candidat, date_actuelle)) {
            // correspondance. On sauvegarde les pointeurs des participants trouvés 
            *p1 = racine;
            *p2 = candidat;
            
            // On retire les noeuds de l'arbre.
            // On supprime d'abord le candidat puis la racine pour éviter de casser les pointeurs
            supprimer_participant_arbre(ceci, candidat);
            supprimer_participant_arbre(ceci, racine);
            
            return 1;
        }
    }

    // Test 2 : Voisin de droite (ELO supérieur le plus proche)
    if (!est_arbre_vide((*ceci)->la_droite)) {
        candidat = get_min((*ceci)->la_droite);
        if (sont_compatibles(racine, candidat, date_actuelle)) {
            *p1 = racine;
            *p2 = candidat;
            
            supprimer_participant_arbre(ceci, candidat);
            supprimer_participant_arbre(ceci, racine);
            
            return 1;
        }
    }

    // Si la racine ne matche avec personne, on cherche récursivement dans les sous-arbres
    if (extraire_paire_dans_arbre(&((*ceci)->la_gauche), date_actuelle, p1, p2)) return 1;
    if (extraire_paire_dans_arbre(&((*ceci)->la_droite), date_actuelle, p1, p2)) return 1;

    return 0;
}