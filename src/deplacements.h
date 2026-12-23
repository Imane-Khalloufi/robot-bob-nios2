/*
 * deplacements.h
 * Modes de déplacement du robot. Chaque fonction traite une lecture des
 * capteurs : elle est appelée en boucle par le programme principal.
 */
#ifndef DEPLACEMENTS_H
#define DEPLACEMENTS_H

void JOY0(void);         /* joystick : le robot s'arrête quand on relâche */
void JOY1(void);         /* joystick : le robot garde la dernière commande */
void SUIVI_LIGNE(void);  /* suivi autonome d'une ligne noire au sol */

#endif
