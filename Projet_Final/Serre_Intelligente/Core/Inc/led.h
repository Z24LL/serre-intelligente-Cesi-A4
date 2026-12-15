/*
 * led.h
 *
 *  Created on: 7 déc. 2026
 *      Author: allan
 */



#ifndef LED_H
#define LED_H

#include "main.h"   // pour Led_R_Pin, Led_R_GPIO_Port, etc. (générés par CubeMX)

/* LED à cathode commune : ON = SET, OFF = RESET
 * Si votre LED est à anode commune : inverser les deux lignes */
#define ON   GPIO_PIN_SET
#define OFF  GPIO_PIN_RESET

/* Allume chaque couleur (ON) ou l'éteint (OFF)
 * Exemple : LED_RGB(ON, OFF, ON) -> violet */
void LED_RGB(GPIO_PinState r, GPIO_PinState g, GPIO_PinState b);

/* Éteint les 3 couleurs */
void LED_Eteindre(void);

/* Fait clignoter une couleur sans bloquer le programme (pas de HAL_Delay).
 * A appeler à chaque tour du while(1).
 * Exemple : LED_Clignote(ON, OFF, OFF, 500) -> rouge qui clignote toutes les 500 ms */
void LED_Clignote(GPIO_PinState r, GPIO_PinState g, GPIO_PinState b, uint32_t periode_ms);

#endif /* LED_H */
