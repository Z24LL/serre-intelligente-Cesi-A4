/*
 * lcd.c
 * Pilote de l'écran LCD 16x2 (HD44780) en mode 4 bits.
 * Branchement : RS = PB8, E = PB9, D4 à D7 = PB2 à PB5, R/W à la masse.
 */
#include "lcd.h"

// Envoie 4 bits sur D4-D7 puis une impulsion sur E.
// L'écran lit les 4 fils quand E repasse à 0.
static void lcd_envoyer_4bits(uint8_t valeur)
{
    HAL_GPIO_WritePin(LCD_D4_GPIO_Port, LCD_D4_Pin, (valeur >> 0) & 1);
    HAL_GPIO_WritePin(LCD_D5_GPIO_Port, LCD_D5_Pin, (valeur >> 1) & 1);
    HAL_GPIO_WritePin(LCD_D6_GPIO_Port, LCD_D6_Pin, (valeur >> 2) & 1);
    HAL_GPIO_WritePin(LCD_D7_GPIO_Port, LCD_D7_Pin, (valeur >> 3) & 1);

    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_RESET);
}

// Envoie un octet en 2 fois : les 4 bits du haut, puis les 4 bits du bas.
// rs = 0 : commande, rs = 1 : caractère à afficher.
static void lcd_envoyer_octet(uint8_t octet, uint8_t rs)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, rs);
    lcd_envoyer_4bits(octet >> 4);
    lcd_envoyer_4bits(octet & 0x0F);
}

void lcd_init(void)
{
    HAL_Delay(50);                    // attendre que l'écran démarre

    // Passage en mode 4 bits (datasheet HD44780, Figure 24)
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
    lcd_envoyer_4bits(0x3);
    HAL_Delay(5);
    lcd_envoyer_4bits(0x3);
    HAL_Delay(1);
    lcd_envoyer_4bits(0x3);
    HAL_Delay(1);
    lcd_envoyer_4bits(0x2);

    // Réglages (datasheet HD44780, Table 6)
    lcd_envoyer_octet(0x28, 0);       // 4 bits, 2 lignes, police 5x8
    lcd_envoyer_octet(0x08, 0);       // écran éteint
    lcd_effacer();
    lcd_envoyer_octet(0x06, 0);       // le curseur avance vers la droite
    lcd_envoyer_octet(0x0C, 0);       // écran allumé, curseur caché
}

void lcd_effacer(void)
{
    lcd_envoyer_octet(0x01, 0);       // commande "effacer"
    HAL_Delay(2);                     // l'effacement prend 1,5 ms
}

void lcd_curseur(uint8_t ligne, uint8_t colonne)
{
    // La ligne 0 commence à l'adresse 0x00, la ligne 1 à l'adresse 0x40
    uint8_t adresse = colonne;
    if (ligne == 1)
    {
        adresse = 0x40 + colonne;
    }
    lcd_envoyer_octet(0x80 + adresse, 0);   // commande "aller à l'adresse"
}

void lcd_ecrire(const char *texte)
{
    // On envoie les caractères un par un jusqu'à la fin du texte
    for (int i = 0; texte[i] != '\0'; i++)
    {
        lcd_envoyer_octet(texte[i], 1);
    }
}
