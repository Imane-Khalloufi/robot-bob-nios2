/*
 * robot_def.h
 * Adresses des périphériques du robot, vues par le processeur Nios II.
 *
 * L'espace réservé au robot fait 64 octets. Il est découpé en 8 zones de
 * 8 octets, et chaque registre occupe 16 bits (d'où le pas de 2 octets).
 * TO_EXTERNAL_BUS_BRIDGE_0_BASE est défini dans system.h, généré avec le
 * projet Nios II.
 */
#ifndef ROBOT_DEF_H
#define ROBOT_DEF_H

#include "system.h"

#define REGISTRE(decalage) ((volatile short*) (TO_EXTERNAL_BUS_BRIDGE_0_BASE + (decalage)))

/* Zone 0 : afficheurs 7 segments (écriture, valeurs de 0 à 99) */
#define AFFICHEUR_1                    REGISTRE(0)
#define AFFICHEUR_2                    REGISTRE(2)
#define AFFICHEUR_3                    REGISTRE(4)

/* Zone 1 : LED rouges (écriture, 10 bits) */
#define LED_ROUGES                     REGISTRE(8)

/* Zone 2 : capteurs de ligne et joystick (lecture) */
#define CAPTEURS_ROBOT                 REGISTRE(16)
#define CAPTEURS_JOYSTICK              REGISTRE(18)

/* Zone 3 : interrupteurs (lecture, 10 bits) */
#define SWITCHES                       REGISTRE(24)

/* Zone 4 : moteurs (écriture, durées en multiples de 10 us) */
#define COMMANDE_MOTEUR_MAITRE         REGISTRE(32)
#define COMMANDE_MOTEUR_DROIT          REGISTRE(34)
#define COMMANDE_MOTEUR_GAUCHE         REGISTRE(36)
#define START_MOTEURS                  REGISTRE(38)

/* Zones 5, 6 et 7 : capteurs de distance à ultrasons (distance lue en cm) */
#define COMMANDE_TRIGGER_ASTABLE_CENTRE REGISTRE(40)
#define COMMANDE_TRIGGER_RAPPORT_CENTRE REGISTRE(42)
#define ECHO_LIMITE_CENTRE              REGISTRE(44)
#define ECHO_CENTRE                     REGISTRE(46)

#define COMMANDE_TRIGGER_ASTABLE_GAUCHE REGISTRE(48)
#define COMMANDE_TRIGGER_RAPPORT_GAUCHE REGISTRE(50)
#define ECHO_LIMITE_GAUCHE              REGISTRE(52)
#define ECHO_GAUCHE                     REGISTRE(54)

#define COMMANDE_TRIGGER_ASTABLE_DROITE REGISTRE(56)
#define COMMANDE_TRIGGER_RAPPORT_DROITE REGISTRE(58)
#define ECHO_LIMITE_DROITE              REGISTRE(60)
#define ECHO_DROITE                     REGISTRE(62)

/*
 * Commande des moteurs : la largeur de l'impulsion fixe le sens et la vitesse.
 * 1,5 ms : arrêt ; 2 ms : vitesse maximale en avant ; 1 ms : en arrière.
 */
#define STOP        150
#define MARCHE_AV    50
#define MARCHE_AR  (-50)

#endif
