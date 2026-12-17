/*
 * serre.h
 * Réglages de la serre et variables partagées entre les fichiers.
 * Les valeurs viennent des tableaux "Consignes" et "Constantes" de l'algorigramme.
 */
#ifndef SERRE_H
#define SERRE_H

#include "main.h"

// Les 3 modes de fonctionnement
#define MODE_AUTO      0
#define MODE_MANU      1
#define MODE_REGLAGE   2

// Boucle principale
#define DUREE_TOUR_MS     20    // un tour de boucle dure 20 ms
#define NB_TOURS_MESURE   25    // on mesure tous les 25 tours (25 x 20 ms = 500 ms)

// Régulation (deux seuils par moteur)
#define ECART_TEMP   1     // le ventilo s'arrête sous T_max - 1 °C
#define ECART_HUM    10    // la pompe s'arrête au-dessus de H_min + 10 %

// Limites des réglages
#define H_MIN_BAS    10    // H_min va de 10 %...
#define H_MIN_HAUT   90    // ...à 90 %
#define H_MIN_PAS    5     // par pas de 5 %
#define T_MAX_BAS    15    // T_max va de 15 °C...
#define T_MAX_HAUT   40    // ...à 40 °C
#define T_MAX_PAS    1     // par pas de 1 °C

// Variables partagées : elles sont créées dans main.c.
// "extern" veut dire : cette variable existe, mais dans un autre fichier.
extern int mode;       // MODE_AUTO, MODE_MANU ou MODE_REGLAGE
extern int reglage;    // page de réglage : 1 = H_min, 2 = T_max
extern int H_min;      // seuil d'humidité en %
extern int T_max;      // seuil de température en °C
extern int pompe;      // 1 = marche, 0 = arrêt
extern int ventilo;    // 1 = marche, 0 = arrêt

#endif
