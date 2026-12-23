/*
 * peripheriques.h
 * Fonctions d'accès aux périphériques du robot.
 */
#ifndef PERIPHERIQUES_H
#define PERIPHERIQUES_H

/* Afficheurs, LED et interrupteurs */
void PILOTAGE_AFFICHEUR_1(short val);
void PILOTAGE_AFFICHEUR_2(short val);
void PILOTAGE_AFFICHEUR_3(short val);
void PILOTAGE_LEDs(short val);
short LECTURE_SWs(void);

/* Joystick : 1 si la direction (ou le bouton) est active, 0 sinon */
short TEST_JOY_BOUTON(short valeur);
short TEST_JOY_DROITE(short valeur);
short TEST_JOY_GAUCHE(short valeur);
short TEST_JOY_BAS(short valeur);
short TEST_JOY_HAUT(short valeur);

/* Capteurs de ligne : 1 si le capteur voit la ligne noire, 0 sinon */
short TEST_CAPTEUR_GAUCHE(short valeur);
short TEST_CAPTEUR_CENTRE(short valeur);
short TEST_CAPTEUR_DROIT(short valeur);

#endif
