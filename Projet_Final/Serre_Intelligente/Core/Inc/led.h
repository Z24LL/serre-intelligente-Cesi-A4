// led.h : pilote de la LED RGB (état de la serre)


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


#endif /* LED_H */
