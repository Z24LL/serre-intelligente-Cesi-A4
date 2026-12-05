

Chaque dossier est un projet STM32CubeIDE autonome (carte NUCLEO-G031K8, HAL ST) qui teste un seul composant de la serre.

Les mesures sont affichées sur le port série du ST-LINK (115200 bauds, 8N1), sauf pour le test LCD qui affiche directement sur l'écran.



| Projet | Composant | Broches Nucleo | Résultat attendu |

|---|---|---|---|

| `Test\_Humidite` | Capteur d'humidité du sol Grove 101020614 | A1 (PA1, ADC1\_IN1), alim 3,3 V | La valeur brute baisse quand le capteur est mouillé ; % calibré entre l'air (0 %) et l'eau (100 %) |

| `Test\_Temperature` | Capteur de température TMP235 | A0 (PA0, ADC1\_IN0), alim 3,3 V | Environ 20-25 °C dans la salle, monte quand on pince le capteur |

| `Test\_LCD` | Écran LCD 16x2 HD44780 (mode 4 bits) | RS = D8 (PB8), E = D10 (PB9), D4-D7 = D7/D13/D12/D11 (PB2-PB5), R/W à GND, alim 5 V | « Test LCD OK ! » sur la ligne 1, compteur qui augmente chaque seconde sur la ligne 2 |

| `Test\_Boutons` | 4 modules boutons | b1-1 = D2 (PA15), b1-2 = D4 (PA10), b2-1 = D5 (PA9), b2-2 = D9 (PA8), alim 3,3 V | Type de module (pull-up / pull-down) affiché au démarrage, puis APPUYE / relache à chaque appui ; LED verte LD3 allumée pendant l'appui |

| `Test\_Puissance` | Pompe et ventilateur via MotoDriver2 (L298N) | ENA / ENB | La pompe et le ventilateur démarrent et s'arrêtent sur commande |

