/*
 * actionneurs.c
 * Commande de la pompe et du ventilateur à travers le pont en H (MotoDriver2) :
 *   pompe   = ENA (PB0, D6), en PWM avec le timer TIM3 canal 3
 *   ventilo = ENB (PB1, D3), simple sortie tout ou rien
 */
#include "actionneurs.h"

extern TIM_HandleTypeDef htim3;   // le timer est créé par CubeMX dans main.c

#define DEBIT_POMPE   70   // rapport cyclique de la pompe en marche (en %)

void actionneurs_init(void)
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
}

void actionneurs_commander(int marche_pompe, int marche_ventilo)
{
    // Pompe : PWM à 70 % ou à 0 %.
    // Le timer compte de 0 à 999, donc 70 % = 700.
    if (marche_pompe == 1)
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, DEBIT_POMPE * 10);
    }
    else
    {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
    }

    // Ventilo : ENB à 1 (marche) ou à 0 (arrêt)
    if (marche_ventilo == 1)
    {
        HAL_GPIO_WritePin(VENTILO_GPIO_Port, VENTILO_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(VENTILO_GPIO_Port, VENTILO_Pin, GPIO_PIN_RESET);
    }
}
