#include "robot_def.h"
#include "peripheriques.h"
#include "deplacements.h"

/*
 * Mode 0 : guidage au joystick.
 * Le bouton d'arrêt est prioritaire, puis viennent les diagonales et les
 * quatre directions. Sans commande, le robot s'arrête.
 */
void JOY0(void)
{
    short vTestJoy = *CAPTEURS_JOYSTICK;
    short vdisCentre = *ECHO_CENTRE;
    short vdisDroite = *ECHO_DROITE;
    short vdisGauche = *ECHO_GAUCHE;

    if (vdisCentre <= 30 || vdisDroite <= 30 || vdisGauche <= 30)
    {
        /* Obstacle à 30 cm ou moins : on recule jusqu'à s'en éloigner */
        while (vdisCentre <= 30 || vdisDroite <= 30 || vdisGauche <= 30)
        {
            *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
            *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
            vdisCentre = *ECHO_CENTRE;
            vdisDroite = *ECHO_DROITE;
            vdisGauche = *ECHO_GAUCHE;
        }
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_BOUTON(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_GAUCHE(vTestJoy) && TEST_JOY_HAUT(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_DROITE(vTestJoy) && TEST_JOY_HAUT(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV;
    }
    else if (TEST_JOY_DROITE(vTestJoy) && TEST_JOY_BAS(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
    }
    else if (TEST_JOY_GAUCHE(vTestJoy) && TEST_JOY_BAS(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_DROITE(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV;
    }
    else if (TEST_JOY_GAUCHE(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
    }
    else if (TEST_JOY_HAUT(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV;
    }
    else if (TEST_JOY_BAS(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
    }
    else
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
}

/*
 * Mode 1 : guidage au joystick avec mémorisation.
 * Mêmes commandes que le mode 0, mais sans commande, le robot continue dans
 * la dernière direction demandée.
 */
void JOY1(void)
{
    short vTestJoy = *CAPTEURS_JOYSTICK;
    short vdisCentre = *ECHO_CENTRE;
    short vdisDroite = *ECHO_DROITE;
    short vdisGauche = *ECHO_GAUCHE;

    if (vdisCentre <= 30 || vdisDroite <= 30 || vdisGauche <= 30)
    {
        /* Obstacle à 30 cm ou moins : on recule jusqu'à s'en éloigner */
        while (vdisCentre <= 30 || vdisDroite <= 30 || vdisGauche <= 30)
        {
            *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
            *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
            vdisCentre = *ECHO_CENTRE;
            vdisDroite = *ECHO_DROITE;
            vdisGauche = *ECHO_GAUCHE;
        }
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_BOUTON(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_GAUCHE(vTestJoy) && TEST_JOY_HAUT(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_DROITE(vTestJoy) && TEST_JOY_HAUT(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV;
    }
    else if (TEST_JOY_DROITE(vTestJoy) && TEST_JOY_BAS(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
    }
    else if (TEST_JOY_GAUCHE(vTestJoy) && TEST_JOY_BAS(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_JOY_DROITE(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV;
    }
    else if (TEST_JOY_GAUCHE(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
    }
    else if (TEST_JOY_HAUT(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV;
    }
    else if (TEST_JOY_BAS(vTestJoy))
    {
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AR;
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AR;
    }
}

/*
 * Mode 2 : suivi de ligne.
 * Le robot avance à demi-vitesse pour ne pas perdre la ligne : tout droit si
 * le capteur central la voit, sinon il tourne du côté où elle se trouve. Il
 * s'arrête si un obstacle est à 30 cm ou moins.
 */
void SUIVI_LIGNE(void)
{
    short vdisCentre = *ECHO_CENTRE;
    short vdisDroite = *ECHO_DROITE;
    short vdisGauche = *ECHO_GAUCHE;
    short capteurs = *CAPTEURS_ROBOT;

    if (vdisCentre <= 30 || vdisDroite <= 30 || vdisGauche <= 30)
    {
        *COMMANDE_MOTEUR_DROIT = STOP;
        *COMMANDE_MOTEUR_GAUCHE = STOP;
    }
    else if (TEST_CAPTEUR_CENTRE(capteurs))
    {
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV / 2;
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV / 2;
    }
    else if (TEST_CAPTEUR_DROIT(capteurs))
    {
        *COMMANDE_MOTEUR_GAUCHE = STOP + MARCHE_AV / 2;
        *COMMANDE_MOTEUR_DROIT = STOP;
    }
    else if (TEST_CAPTEUR_GAUCHE(capteurs))
    {
        *COMMANDE_MOTEUR_GAUCHE = STOP;
        *COMMANDE_MOTEUR_DROIT = STOP + MARCHE_AV / 2;
    }
}
