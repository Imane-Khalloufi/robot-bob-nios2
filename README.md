# Robot Bob : pilotage en C sur processeur Nios II

Programme en C d'un robot à quatre roues. On le conduit au joystick, ou il suit seul une ligne noire au sol, et il réagit aux obstacles à moins de 30 cm.

Bureau d'études de 1re année à l'ENSEEIHT, réalisé en binôme (11/2025 - 12/2025).

## Le robot

- Carte DE1-SoC (FPGA Cyclone V), avec un processeur Nios II 32 bits
- 4 moteurs à courant continu, commandés deux par deux
- 3 capteurs de distance à ultrasons et 3 capteurs de ligne
- Un joystick, des afficheurs 7 segments, des LED et des interrupteurs

## Ce que nous avons fait

### 1. Relier le processeur aux périphériques

Le robot occupe 64 octets dans l'espace mémoire du processeur. Nous les avons découpés en 8 zones de 8 octets, puis nous avons écrit l'équation logique qui active chaque zone.

| Zone | Adresses | Périphérique |
|---|---|---|
| 0 | 0x00 à 0x07 | Afficheurs 7 segments |
| 1 | 0x08 à 0x0F | LED rouges |
| 2 | 0x10 à 0x17 | Capteurs de ligne et joystick |
| 3 | 0x18 à 0x1F | Interrupteurs |
| 4 | 0x20 à 0x27 | Moteurs |
| 5, 6, 7 | 0x28 à 0x3F | Capteurs de distance : centre, gauche, droite |

Pour vérifier, un programme accède aux 8 zones en boucle. En jaune, le signal qui sélectionne la zone 0 (actif à l'état bas) ; en bleu, un signal du bus, avec 8 impulsions par tour de boucle, une par zone.

<img src="images/oscilloscope_selection.jpg" alt="Signaux de sélection à l'oscilloscope" width="480">

### 2. Écrire les fonctions d'accès en C

Chaque registre est lu ou écrit par un pointeur `volatile`. Pour le joystick et les capteurs de ligne, on isole un bit avec un masque :

```c
short TEST_JOY_DROITE(short valeur)
{
    short mask = 0x0002;
    short res = valeur & mask;
    return res >> 1;
}
```

Premier essai sur la carte : on envoie 1, 100 et 93 aux trois afficheurs. Le 100 dépasse la limite de 99, et l'afficheur indique bien une erreur (EE).

<img src="images/test_afficheurs.jpg" alt="Test des afficheurs sur la carte DE1-SoC" width="480">

### 3. Programmer les déplacements

L'interrupteur SW9 met le robot en marche, SW8 et SW7 choisissent le mode.

| SW8 | SW7 | Mode | Face à un obstacle |
|---|---|---|---|
| 0 | 0 | Joystick : le robot s'arrête quand on relâche | Recule, puis s'arrête |
| 0 | 1 | Joystick : le robot garde la dernière direction | Recule, puis s'arrête |
| 1 | 0 | Suivi de ligne, à demi-vitesse | S'arrête |

## Le code

| Fichier | Contenu |
|---|---|
| `src/robot_def.h` | Adresses des registres et consignes des moteurs |
| `src/peripheriques.c` | Fonctions de lecture et de commande |
| `src/deplacements.c` | Les trois modes de déplacement |
| `src/main.c` | Initialisation et choix du mode |

Le programme se compile avec les outils Nios II d'Intel (Quartus 17.1), qui génèrent le fichier `system.h`.

Le projet Quartus et les périphériques étaient fournis par l'école et ne sont pas publiés ici. Le code a été remis au propre en décembre 2026 à partir de notre compte rendu, puis vérifié sur PC avec des registres simulés. Cette version n'a pas été rejouée sur le robot.
