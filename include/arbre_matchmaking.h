#ifndef ARBRE_MATCHMAKING_H
#define ARBRE_MATCHMAKING_H

#include "participant.h"

/**
 * \brief Interface pour manipuler l'arbre AVL des participants.
 * L'arbre est trié par ordre croissant d'ELO.
 */

#define ARBRE_VIDE NULL

typedef struct s_noeud_matchmaking {
    t_participant le_participant;
    struct s_noeud_matchmaking* la_gauche;
    struct s_noeud_matchmaking* la_droite;
    int la_hauteur;
} t_noeud_matchmaking;

typedef t_noeud_matchmaking* t_arbre_matchmaking;

/* --- Fonctions Principales --- */

/**
 * \brief Assemble un arbre avec un participant et deux sous-arbres vides.
 * Initialise la hauteur à 0.
 *
 * \param participant : t_participant : Le participant à inscrire dans le noeud.
 * \return t_arbre_matchmaking : Le nouvel arbre construit.
 */
t_arbre_matchmaking nouveau_noeud_matchmaking(t_participant participant);

/**
 * \brief indique si ceci est arbre vide.
 *
 * \param ceci : t_arbre_matchmaking : l'arbre testé.
 * \return int : Vrai si et seulement si ceci est vide.
 */
int est_arbre_vide(t_arbre_matchmaking ceci);

/**
 * \brief Detruit tous les noeuds de l'arbres et ceci pointe maintenant vers l'arbre vide.
 * Libère également la mémoire des participants stockés.
 *
 * \param ceci : t_arbre_matchmaking* : un pointeur vers un arbre qu'on souhaite détruire.
 */
void finaliser_arbre_matchmaking(t_arbre_matchmaking* ceci);

/**
 * \brief affiche un arbre avec un décalage.
 * Affiche l'arbre "couché" (racine à gauche, feuilles à droite).
 *
 * \param ceci : t_arbre_matchmaking : l'arbre à afficher.
 * \param decalage : int : Le nombre d'intentation de l'arbre. Plus l'indentation est élevée plus l'arbre est un sous-arbre rangé profondément.
 */
void afficher_arbre_matchmaking(t_arbre_matchmaking ceci, int decalage);

/**
 * \brief Ajoute un participant dans l'arbre en maintenant l'équilibre AVL.
 * Les participants avec un ELO plus faible vont à gauche, les autres à droite.
 *
 * \param ceci : t_arbre_matchmaking* : un pointeur vers l'arbre dans lequel on ajoute.
 * \param p : t_participant : le participant à ajouter.
 * \return int : Vrai si l'ajout a été effectué.
 */
int ajouter_participant_arbre(t_arbre_matchmaking* ceci, t_participant p);

/**
 * \brief Cherche une paire compatible dans l'arbre et l'extrait si trouvée.
 * Cherche d'abord dans les voisins immédiats (gauche/droite) puis récursivement.
 *
 * \param ceci : t_arbre_matchmaking* : un pointeur vers l'arbre où chercher la paire.
 * \param date_actuelle : time_t : la date pour valider la compatibilité temporelle.
 * \param p1 : t_participant* : adresse de retour du premier participant.
 * \param p2 : t_participant* : adresse de retour du second participant.
 * \return int : Vrai si une paire a été trouvée et extraite de l'arbre ; 0 sinon.
 */
int extraire_paire_dans_arbre(t_arbre_matchmaking* ceci, time_t date_actuelle, t_participant* p1, t_participant* p2);

/**
 * \brief retourne le nombre de participants du paramètre.
 *
 * \param ceci : t_arbre_matchmaking : l'arbre dont on cherche le nombre d'éléments.
 * \return int : le nombre de participants.
 */
int nb_participants_arbre(t_arbre_matchmaking ceci);

/* --- Fonctions Internes AVL (Exposées) --- */

/**
 * \brief retourne la hauteur de l'arbre (i.e. la longueur de la plus grande branche).
 *
 * \param a : t_arbre_matchmaking : l'arbre dont on cherche la hauteur.
 * \return int : la hauteur de a (-1 si vide).
 */
int hauteur(t_arbre_matchmaking a);

/**
 * \brief retourne le maximum de deux entiers.
 *
 * \param a : int : premier entier.
 * \param b : int : second entier.
 * \return int : le plus grand des deux.
 */
int max_int(int a, int b);

/**
 * \brief Met à jour le champ hauteur du noeud en fonction de ses fils.
 *
 * \param a : t_arbre_matchmaking : l'arbre dont on met à jour la hauteur.
 */
void mettre_a_jour_hauteur(t_arbre_matchmaking a);

/**
 * \brief Effectue une rotation gauche sur l'arbre pour rééquilibrer.
 *
 * \param ceci : t_arbre_matchmaking* : l'arbre sur lequel on applique la rotation.
 */
void rotation_gauche(t_arbre_matchmaking* ceci);

/**
 * \brief Effectue une rotation droite sur l'arbre pour rééquilibrer.
 *
 * \param ceci : t_arbre_matchmaking* : l'arbre sur lequel on applique la rotation.
 */
void rotation_droite(t_arbre_matchmaking* ceci);

/**
 * \brief Vérifie le déséquilibre et applique les rotations (simples ou doubles) nécessaires.
 *
 * \param ceci : t_arbre_matchmaking* : l'arbre à équilibrer.
 */
void equilibrer_arbre(t_arbre_matchmaking* ceci);

/* --- Fonctions de Suppression / Recherche (Exposées) --- */

/**
 * \brief Détache et retourne le participant ayant l'ELO le plus élevé (le plus à droite).
 * Rééquilibre l'arbre après suppression.
 *
 * \param a : t_arbre_matchmaking* : un pointeur vers l'arbre.
 * \return t_participant : le participant retiré de l'arbre.
 */
t_participant detacher_max(t_arbre_matchmaking* a);

/**
 * \brief Détache et retourne le participant ayant l'ELO le plus faible (le plus à gauche).
 * Rééquilibre l'arbre après suppression.
 *
 * \param a : t_arbre_matchmaking* : un pointeur vers l'arbre.
 * \return t_participant : le participant retiré de l'arbre.
 */
t_participant detacher_min(t_arbre_matchmaking* a);

/**
 * \brief Supprime un participant spécifique de l'arbre.
 * Si le participant n'est pas trouvé, l'arbre reste inchangé.
 *
 * \param a : t_arbre_matchmaking* : un pointeur vers l'arbre.
 * \param p : t_participant : le participant à supprimer.
 */
void supprimer_participant_arbre(t_arbre_matchmaking* a, t_participant p);

/**
 * \brief retourne le participant ayant l'ELO le plus élevé sans le retirer.
 *
 * \param a : t_arbre_matchmaking : l'arbre où chercher.
 * \return t_participant : le participant max.
 */
t_participant get_max(t_arbre_matchmaking a);

/**
 * \brief retourne le participant ayant l'ELO le plus faible sans le retirer.
 *
 * \param a : t_arbre_matchmaking : l'arbre où chercher.
 * \return t_participant : le participant min.
 */
t_participant get_min(t_arbre_matchmaking a);

#endif // ARBRE_MATCHMAKING_H