/*
 * Robot Bob : programme principal.
 *
 * L'interrupteur SW9 met le robot en marche. SW8 et SW7 choisissent le mode :
 *   SW8 = 0, SW7 = 0 : joystick
 *   SW8 = 0, SW7 = 1 : joystick avec mémorisation
 *   SW8 = 1, SW7 = 0 : suivi de ligne
 * Dans tous les autres cas, les moteurs sont arrêtés.
 */
#include "robot_def.h"
#include "peripheriques.h"
#include "deplacements.h"

int main(void)
{
    short s, s7, s8, s9;
    short mask9 = 0x0200;
    short mask8 = 0x0100;
    short mask7 = 0x0080;

    /* Moteurs : période de 10 ms, arrêt, puis activation des 3 signaux */
    *COMMANDE_MOTEUR_MAITRE = 1000;
    *COMMANDE_MOTEUR_DROIT = STOP;
    *COMMANDE_MOTEUR_GAUCHE = STOP;
    *START_MOTEURS = 7;

    /* Paramètres du capteur central */
    *COMMANDE_TRIGGER_ASTABLE_CENTRE = 5000;
    *COMMANDE_TRIGGER_RAPPORT_CENTRE = 1;
    *ECHO_LIMITE_CENTRE = 1000;

    /* Paramètres du capteur latéral droit */
    *COMMANDE_TRIGGER_ASTABLE_DROITE = 5000;
    *COMMANDE_TRIGGER_RAPPORT_DROITE = 1;
    *ECHO_LIMITE_DROITE = 1000;

    /* Paramètres du capteur latéral gauche */
    *COMMANDE_TRIGGER_ASTABLE_GAUCHE = 5000;
    *COMMANDE_TRIGGER_RAPPORT_GAUCHE = 1;
    *ECHO_LIMITE_GAUCHE = 1000;

    while (1)
    {
        /* Les LED recopient l'état des interrupteurs */
        s = LECTURE_SWs();
        PILOTAGE_LEDs(s);

        s9 = (s & mask9) >> 9;
        s8 = (s & mask8) >> 8;
        s7 = (s & mask7) >> 7;

        if (s9 && !s8 && !s7)
        {
            JOY0();
        }
        else if (s9 && !s8 && s7)
        {
            JOY1();
        }
        else if (s9 && s8 && !s7)
        {
            SUIVI_LIGNE();
        }
        else
        {
            *COMMANDE_MOTEUR_DROIT = STOP;
            *COMMANDE_MOTEUR_GAUCHE = STOP;
        }
    }

    return 0;
}
