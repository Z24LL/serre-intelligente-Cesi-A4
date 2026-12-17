#ifndef CAPTEURS_H
#define CAPTEURS_H

#include "main.h"

// Calibre l'ADC (à appeler une fois au démarrage)
void capteurs_init(void);

// Fait une mesure des deux capteurs (A0 puis A1)
void capteurs_mesurer(void);

// Renvoie la température de la dernière mesure, en dixièmes de °C (245 = 24,5 °C)
int capteurs_temperature(void);

// Renvoie l'humidité du sol de la dernière mesure, en % (0 à 100)
int capteurs_humidite(void);

#endif
