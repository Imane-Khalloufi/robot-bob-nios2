#include "robot_def.h"
#include "peripheriques.h"

/* ---------- Afficheurs, LED et interrupteurs ---------- */

void PILOTAGE_AFFICHEUR_1(short val)
{
    *AFFICHEUR_1 = val;
}

void PILOTAGE_AFFICHEUR_2(short val)
{
    *AFFICHEUR_2 = val;
}

void PILOTAGE_AFFICHEUR_3(short val)
{
    *AFFICHEUR_3 = val;
}

void PILOTAGE_LEDs(short val)
{
    *LED_ROUGES = val;
}

short LECTURE_SWs(void)
{
    short val;
    val = *SWITCHES;
    return val;
}

/* ---------- Joystick ----------
 * Le registre code une direction par bit. On isole le bit avec un masque
 * (ET bit à bit), puis on le décale à droite pour obtenir 0 ou 1.
 */

short TEST_JOY_BOUTON(short valeur)
{
    short mask = 0x0001;
    short res = valeur & mask;
    return res;
}

short TEST_JOY_DROITE(short valeur)
{
    short mask = 0x0002;
    short res = valeur & mask;
    return res >> 1;
}

short TEST_JOY_GAUCHE(short valeur)
{
    short mask = 0x0004;
    short res = valeur & mask;
    return res >> 2;
}

short TEST_JOY_BAS(short valeur)
{
    short mask = 0x0008;
    short res = valeur & mask;
    return res >> 3;
}

short TEST_JOY_HAUT(short valeur)
{
    short mask = 0x0010;
    short res = valeur & mask;
    return res >> 4;
}

/* ---------- Capteurs de ligne ----------
 * Un capteur renvoie 0 quand il voit la ligne noire : on inverse le bit.
 */

short TEST_CAPTEUR_GAUCHE(short valeur)
{
    short mask = 0x0001;
    short res = valeur & mask;
    return !res;
}

short TEST_CAPTEUR_CENTRE(short valeur)
{
    short mask = 0x0002;
    short res = valeur & mask;
    return !(res >> 1);
}

short TEST_CAPTEUR_DROIT(short valeur)
{
    short mask = 0x0004;
    short res = valeur & mask;
    return !(res >> 2);
}
