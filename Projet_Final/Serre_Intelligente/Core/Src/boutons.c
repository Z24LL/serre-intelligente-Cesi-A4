/*
 * boutons.c
 * Figure 2 de l'algorigramme : lire les boutons.
 *   b1-1 : mode suivant (AUTO -> MANU -> REGLAGE -> AUTO)
 *   MANU    : b2-1 = pompe marche/arrêt, b2-2 = ventilo marche/arrêt
 *   REGLAGE : b1-2 = autre réglage, b2-1 = - 1 pas, b2-2 = + 1 pas
 */
#include "boutons.h"
#include "serre.h"

// Niveau lu sur la broche quand on appuie : À VÉRIFIER sur la carte.
// Si le mode change tout seul au démarrage, mettre GPIO_PIN_RESET.
#define APPUYE   GPIO_PIN_SET

// État des boutons au tour d'avant (0 = relâché, 1 = appuyé)
// Ordre : b1-1, b1-2, b2-1, b2-2
static int etat_avant[4] = {0, 0, 0, 0};

// Renvoie 1 si le bouton est appuyé, 0 sinon
static int bouton_appuye(GPIO_TypeDef *port, uint16_t broche)
{
    if (HAL_GPIO_ReadPin(port, broche) == APPUYE)
    {
        return 1;
    }
    return 0;
}

void boutons_lire(void)
{
    int etat[4];    // état des boutons maintenant
    int appui[4];   // 1 = le bouton vient d'être appuyé

    // 1. Lire les 4 boutons
    etat[0] = bouton_appuye(B1_1_GPIO_Port, B1_1_Pin);
    etat[1] = bouton_appuye(B1_2_GPIO_Port, B1_2_Pin);
    etat[2] = bouton_appuye(B2_1_GPIO_Port, B2_1_Pin);
    etat[3] = bouton_appuye(B2_2_GPIO_Port, B2_2_Pin);

    // 2. Un appui = appuyé maintenant ET relâché au tour d'avant
    for (int i = 0; i < 4; i++)
    {
        if (etat[i] == 1 && etat_avant[i] == 0)
        {
            appui[i] = 1;
        }
        else
        {
            appui[i] = 0;
        }
    }

    // 3. b1-1 : mode suivant, et on arrête pompe et ventilo
    if (appui[0] == 1)
    {
        mode = mode + 1;
        if (mode > MODE_REGLAGE)
        {
            mode = MODE_AUTO;
        }
        pompe = 0;
        ventilo = 0;
    }

    // 4. En MANU : b2-1 inverse la pompe, b2-2 inverse le ventilo
    if (mode == MODE_MANU)
    {
        if (appui[2] == 1)
        {
            if (pompe == 1) { pompe = 0; } else { pompe = 1; }
        }
        if (appui[3] == 1)
        {
            if (ventilo == 1) { ventilo = 0; } else { ventilo = 1; }
        }
    }

    // 5. En REGLAGE : b1-2 change de réglage, b2-1 = - 1 pas, b2-2 = + 1 pas
    if (mode == MODE_REGLAGE)
    {
        if (appui[1] == 1)
        {
            if (reglage == 1) { reglage = 2; } else { reglage = 1; }
        }

        if (appui[2] == 1)          // b2-1 : moins
        {
            if (reglage == 1)
            {
                H_min = H_min - H_MIN_PAS;
                if (H_min < H_MIN_BAS) { H_min = H_MIN_BAS; }
            }
            else
            {
                T_max = T_max - T_MAX_PAS;
                if (T_max < T_MAX_BAS) { T_max = T_MAX_BAS; }
            }
        }

        if (appui[3] == 1)          // b2-2 : plus
        {
            if (reglage == 1)
            {
                H_min = H_min + H_MIN_PAS;
                if (H_min > H_MIN_HAUT) { H_min = H_MIN_HAUT; }
            }
            else
            {
                T_max = T_max + T_MAX_PAS;
                if (T_max > T_MAX_HAUT) { T_max = T_MAX_HAUT; }
            }
        }
    }

    // 6. Mémoriser l'état des boutons pour le tour suivant
    for (int i = 0; i < 4; i++)
    {
        etat_avant[i] = etat[i];
    }
}
