#ifndef LCD_H
#define LCD_H

#include "main.h"

// Code du symbole ° dans la mémoire de l'écran.
#define LCD_DEGRE "\xDF"

// Prépare l'écran au démarrage
void lcd_init(void);

// Efface tout l'écran et remet le curseur en haut à gauche
void lcd_effacer(void);

// Place le curseur : ligne 0 ou 1, colonne 0 à 15
void lcd_curseur(uint8_t ligne, uint8_t colonne);

// Écrit un texte à partir de la position du curseur
void lcd_ecrire(const char *texte);

#endif
