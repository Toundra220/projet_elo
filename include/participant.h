#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <time.h>

/**
 * \brief Interface pour manipuler un participant.
 * La structure réelle est masquée à l'utilisateur.
 */

/* Définition du type t_participant (pointeur vers une structure) */
typedef struct s_participant* t_participant;

/**
 * \brief Alloue et initialise un nouveau participant.
 * Cette fonction effectue une copie profonde de la chaîne identifiant.
 *
 * \param id : char* : L'identifiant unique du joueur.
 * \param elo : int : Le score ELO du joueur.
 * \param canal : int : Le descripteur du canal de communication.
 * \param date_enregistrement : time_t : La date d'arrivée dans la file.
 * \return t_participant : Le participant nouvellement créé.
 */
t_participant nouveau_participant(char* id, int elo, int canal, time_t date_enregistrement);

/**
 * \brief Libère la mémoire allouée pour un participant (structure et identifiant).
 * Le pointeur passé en paramètre est mis à NULL après destruction.
 *
 * \param ceci : t_participant* : Pointeur vers le participant à détruire.
 */
void finaliser_participant(t_participant* ceci);

/**
 * \brief Affiche les informations d'un participant sur la sortie standard.
 * Format : [ID] ELO:X (Canal:Y, Time:Z).
 *
 * \param ceci : t_participant : Le participant à afficher.
 */
void afficher_participant(t_participant ceci);

/**
 * \brief Récupère le score ELO d'un participant.
 *
 * \param ceci : t_participant : Le participant interrogé.
 * \return int : Le score ELO du participant.
 */
int get_elo_participant(t_participant ceci);

/**
 * \brief Récupère la date d'enregistrement d'un participant.
 *
 * \param ceci : t_participant : Le participant interrogé.
 * \return time_t : La date d'enregistrement.
 */
time_t get_date_participant(t_participant ceci);

/**
 * \brief Récupère l'identifiant d'un participant.
 *
 * \param ceci : t_participant : Le participant interrogé.
 * \return char* : L'identifiant du participant (ne doit pas être libéré par l'utilisateur).
 */
char* get_id_participant(t_participant ceci);

/**
 * \brief Vérifie si deux participants sont compatibles pour un match.
 * La compatibilité dépend de la différence d'ELO et du temps d'attente maximum.
 * Plus le temps d'attente est long, plus la différence d'ELO tolérée est grande.
 *
 * \param p1 : t_participant : Le premier participant.
 * \param p2 : t_participant : Le second participant.
 * \param date_actuelle : time_t : L'heure actuelle pour calculer la durée d'attente.
 * \return int : Vrai (1) si la différence d'ELO est inférieure à la tolérance calculée, 0 sinon.
 */
int sont_compatibles(t_participant p1, t_participant p2, time_t date_actuelle);

#endif // PARTICIPANT_H