/*
 * capteurs.c
 * Lecture des deux capteurs avec l'ADC :
 *   A0 (PA0) = température TMP235, A1 (PA1) = humidité du sol Grove.
 */
#include "capteurs.h"

extern ADC_HandleTypeDef hadc1;   // l'ADC est créé par CubeMX dans main.c

// Étalonnage du capteur d'humidité (mesuré le 07/12 : air = 2574, eau = 1603)
// Droite 2 points : air = 45 %, eau = 100 %  ->  H = 190,8 - 0,0566 x ADC
#define HUM_A    0.0566f      // pente (% par point ADC)
#define HUM_B    190.8f     // ordonnée à l'origine (%)

static int valeur_temp = 0;   // dernière valeur lue sur A0 (0 à 4095)
static int valeur_hum = 0;    // dernière valeur lue sur A1 (0 à 4095)

void capteurs_init(void)
{
    HAL_ADCEx_Calibration_Start(&hadc1);
}

void capteurs_mesurer(void)
{
    // Une mesure convertit A0 puis A1, dans l'ordre des canaux
    HAL_ADC_Start(&hadc1);

    HAL_ADC_PollForConversion(&hadc1, 10);     // attendre la fin de A0
    valeur_temp = HAL_ADC_GetValue(&hadc1);

    HAL_ADC_PollForConversion(&hadc1, 10);     // attendre la fin de A1
    valeur_hum = HAL_ADC_GetValue(&hadc1);

    HAL_ADC_Stop(&hadc1);
}

int capteurs_temperature(void)
{
    // Valeur ADC -> tension en mV (4095 = 3300 mV)
    int tension = valeur_temp * 3300 / 4095;

    // TMP235 : 500 mV à 0 °C, puis + 10 mV par °C.
    // Donc 1 mV = 0,1 °C : le résultat est en dixièmes de degré.
    return tension - 500;
}

int capteurs_humidite(void)
{
    // H = 190,8 - 0,0566 x ADC
    float h = HUM_B - HUM_A * valeur_hum;

    if (h < 0.0f)
    {
        h = 0.0f;
    }
    if (h > 100.0f)
    {
        h = 100.0f;
    }
    return (int)(h + 0.5f);   // arrondi à l'entier le plus proche
}
