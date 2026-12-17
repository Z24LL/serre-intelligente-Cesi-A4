#ifndef ACTIONNEURS_H
#define ACTIONNEURS_H

#include "main.h"

// Démarre la PWM de la pompe (à appeler une fois au démarrage)
void actionneurs_init(void);

// Allume ou éteint la pompe et le ventilo (1 = marche, 0 = arrêt)
void actionneurs_commander(int marche_pompe, int marche_ventilo);

#endif
