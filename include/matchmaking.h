#ifndef MATCHMAKING_H
#define MATCHMAKING_H

#include "participant.h"
#include <time.h>

/**
 * \brief Interface du conteneur de matchmaking (Haut niveau).
 * Type opaque : l'utilisateur manipule un pointeur sans connaître la structure interne (Arbre AVL).
 */
typedef void* t_matchmaking;

#define MATCHMAKING_NON_INITIALISE NULL

/**
 * \brief Alloue et initialise un nouveau système de matchmaking vide.
 *
 * \return t_matchmaking : Le conteneur initialisé prêt à recevoir des participants.
 */
t_matchmaking nouveau_matchmaking();

/**
 * \brief Détruit le système, libère toute la mémoire associée (participants et structure interne).
 * Ceci pointe ensuite vers MATCHMAKING_NON_INITIALISE.
 *
 * \param ceci : t_matchmaking* : un pointeur vers le système à finaliser.
 */
void finaliser_matchmaking(t_matchmaking* ceci);

/**
 * \brief Enregistre un nouveau participant dans le système à partir de ses données.
 * La fonction capture automatiquement la date/heure actuelle pour l'inscription.
 *
 * \param ceci : t_matchmaking* : un pointeur vers le système.
 * \param id : char* : L'identifiant du joueur.
 * \param elo : int : Le score ELO du joueur.
 * \param canal : int : Le canal de communication du joueur.
 * \return int : Vrai si l'ajout a été effectué avec succès, 0 sinon.
 */
int enregistrer_participant(t_matchmaking* ceci, char* id, int elo, int canal);

/**
 * \brief Tente de former une paire compatible entre les joueurs présents dans la file.
 * Si un match est trouvé, les deux participants sont retirés du système et renvoyés via les pointeurs.
 *
 * \param ceci : t_matchmaking* : un pointeur vers le système.
 * \param date_actuelle : time_t : La date/heure actuelle pour vérifier les délais d'attente.
 * \param p1 : t_participant* : L'adresse où sera stocké le premier participant du match trouvé.
 * \param p2 : t_participant* : L'adresse où sera stocké le second participant du match trouvé.
 * \return int : Vrai si une paire a été trouvée et extraite ; 0 sinon.
 */
int chercher_match(t_matchmaking* ceci, time_t date_actuelle, t_participant* p1, t_participant* p2);

/**
 * \brief Affiche l'état actuel de la file d'attente (nombre de joueurs et structure de l'arbre).
 *
 * \param ceci : t_matchmaking : Le système à afficher.
 */
void afficher_etat_matchmaking(t_matchmaking ceci);

#endif // MATCHMAKING_H