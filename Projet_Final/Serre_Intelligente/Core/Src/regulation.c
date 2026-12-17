/*
 * regulation.c
 * Figure 3 de l'algorigramme : mesurer, réguler, afficher.
 */
#include <stdio.h>
#include "regulation.h"
#include "serre.h"
#include "capteurs.h"
#include "lcd.h"

static int temperature = 0;   // en dixièmes de °C (245 = 24,5 °C)
static int humidite = 0;      // en %

// Écrit l'écran du mode en cours (2 lignes de 16 caractères)
static void afficher(void)
{
    // 48 cases : assez grand pour que snprintf ne coupe jamais le texte
    // (l'écran n'affiche que les 16 premiers caractères de chaque ligne)
    char ligne1[48];
    char ligne2[48];

    if (mode == MODE_REGLAGE)
    {
        snprintf(ligne1, sizeof(ligne1), "REGLAGE      %d/2", reglage);
        if (reglage == 1)
        {
            snprintf(ligne2, sizeof(ligne2), "Seuil hum.   %2d%%", H_min);
        }
        else
        {
            snprintf(ligne2, sizeof(ligne2), "Seuil temp. %2d" LCD_DEGRE "C", T_max);
        }
    }
    else
    {
        // Ligne 1 : "T:24.5°C  H: 52%"
        snprintf(ligne1, sizeof(ligne1), "T:%2d.%d" LCD_DEGRE "C  H:%3d%%",
                 temperature / 10, temperature % 10, humidite);

        // Ligne 2 : "AUTO P:off V:ON "
        char *nom_mode = "AUTO";
        char *etat_pompe = "off";
        char *etat_ventilo = "off";
        if (mode == MODE_MANU)  { nom_mode = "MANU"; }
        if (pompe == 1)         { etat_pompe = "ON "; }
        if (ventilo == 1)       { etat_ventilo = "ON "; }
        snprintf(ligne2, sizeof(ligne2), "%s P:%s V:%s", nom_mode, etat_pompe, etat_ventilo);
    }

    lcd_curseur(0, 0);
    lcd_ecrire(ligne1);
    lcd_curseur(1, 0);
    lcd_ecrire(ligne2);
}

void regulation_executer(void)
{
    // 1. Mesurer T (A0) et H (A1)
    capteurs_mesurer();
    temperature = capteurs_temperature();
    humidite = capteurs_humidite();

    // 2. Réguler, sauf en MANU (en MANU, c'est l'utilisateur qui décide)
    if (mode != MODE_MANU)
    {
        // Ventilo : marche si T > T_max, arrêt si T < T_max - 1
        // (temperature est en dixièmes, d'où le * 10)
        if (temperature > T_max * 10)
        {
            ventilo = 1;
        }
        else if (temperature < (T_max - ECART_TEMP) * 10)
        {
            ventilo = 0;
        }

        // Pompe : marche si H < H_min, arrêt si H > H_min + 10
        if (humidite < H_min)
        {
            pompe = 1;
        }
        else if (humidite > H_min + ECART_HUM)
        {
            pompe = 0;
        }
    }

    // 3. Afficher l'écran du mode
    afficher();
}
