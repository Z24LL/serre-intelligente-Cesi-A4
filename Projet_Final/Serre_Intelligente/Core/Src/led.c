/*
 * led.c
 *
 *  Created on: 7 déc. 2026
 *      Author: allan
 */


#include "led.h"

void LED_RGB(GPIO_PinState r, GPIO_PinState g, GPIO_PinState b)
{
    HAL_GPIO_WritePin(Led_R_GPIO_Port, Led_R_Pin, r);
    HAL_GPIO_WritePin(Led_G_GPIO_Port, Led_G_Pin, g);
    HAL_GPIO_WritePin(Led_B_GPIO_Port, Led_B_Pin, b);
}

void LED_Eteindre(void)
{
    LED_RGB(OFF, OFF, OFF);
}


