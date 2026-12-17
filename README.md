\# Serre intelligente – Projet Microcontrôleur A4 (CESI)



Mini serre intelligente sur carte Nucleo-32 \*\*STM32G031K8\*\*. Elle mesure la

température et l'humidité du sol, pilote une pompe et un ventilateur, affiche

l'état sur un écran LCD et se règle avec 4 boutons.



\*\*Auteurs :\*\* Loïc Fabregue et  Allan Zatar 



\## Matériel et brochage



| Composant | Rôle | Broches STM32 | Broches Nucleo |

|---|---|---|---|

| TMP235 | Température de l'air | PA0 (ADC) | A0 |

| Capteur capacitif Grove | Humidité du sol | PA1 (ADC) | A1 |

| Pompe, via MotoDriver2 (L298N, ENA) | Arrosage | PB0 (PWM, TIM3\_CH3) | D6 |

| Ventilateur, via MotoDriver2 (L298N, ENB) | Ventilation | PB1 (tout ou rien) | D3 |

| LCD 16x2 HD44780, mode 4 bits | Affichage | RS PB8, E PB9, D4 à D7 : PB2 à PB5 | D8, D10, D7, D13, D12, D11 |

| Boutons b1-1, b1-2, b2-1, b2-2 | Interface manuelle | PA15, PA10, PA9, PA8 | D2, D4, D5, D9 |

| LED RGB | État de la serre | PA4, PA5, PA12 | A2, A3, A4 |



La partie puissance (pompe et ventilateur) est alimentée par le bloc 5 V, la

carte Nucleo par le câble USB.



\## Arborescence



```

Tests/                        un projet CubeIDE par composant, testé seul

&#x20; Test\_Temperature/

&#x20; Test\_Humidite/

&#x20; Test\_LCD/

&#x20; Test\_Boutons/

&#x20; Test\_Puissance/             pompe et ventilateur

Projet\_Final/

&#x20; Serre\_Intelligente/         projet complet

&#x20;   Serre\_Intelligente.ioc    configuration STM32CubeMX

&#x20;   Core/Inc/                 fichiers .h

&#x20;   Core/Src/                 fichiers .c

```



\## Rôle de chaque fichier (`Core/`)



| Fichier | Rôle |

|---|---|

| `main.c` | Initialisations et boucle principale (un tour = 20 ms) |

| `serre.h` | Types, constantes et variables partagés (modes, seuils) |

| `capteurs.c/.h` | Lecture de l'ADC, conversion en °C et en % d'humidité |

| `boutons.c/.h` | Lecture des 4 boutons, changement de mode et réglage des seuils |

| `regulation.c/.h` | Mesure, décision pompe / ventilateur et affichage |

| `actionneurs.c/.h` | Commande de la pompe (PWM) et du ventilateur |

| `lcd.c/.h` | Pilote de l'écran LCD |

| `led.c/.h` | Pilote de la LED RGB |



Les autres fichiers sont générés par STM32CubeMX (HAL de ST).



\## Compiler et flasher



1\. Dans STM32CubeIDE : \*File > Import > Existing Projects into Workspace\*,

&#x20;  puis choisir `Projet\_Final/Serre\_Intelligente`.

2\. Compiler avec Ctrl+B.

3\. Brancher la carte en USB, puis lancer avec \*Run\*.



\## Fonctionnement



À chaque tour de boucle (20 ms), le programme lit les boutons et commande les

actionneurs. Toutes les 500 ms, il mesure, régule, puis met à jour l'écran et

la LED.



| Bouton | AUTO | MANU | REGLAGE |

|---|---|---|---|

| b1-1 | Changer de mode | Changer de mode | Changer de mode |

| b1-2 | – | – | Choisir le seuil (H\_min ou T\_max) |

| b2-1 | – | Pompe marche / arrêt | Diminuer le seuil |

| b2-2 | – | Ventilateur marche / arrêt | Augmenter le seuil |



| Seuil | Par défaut | Plage | Pas | Effet en AUTO |

|---|---|---|---|---|

| H\_min | 40 % | 10 à 90 % | 5 % | Pompe ON si H < H\_min, OFF si H > H\_min + 10 % |

| T\_max | 28 °C | 15 à 40 °C | 1 °C | Ventilateur ON si T > T\_max, OFF si T < T\_max - 1 °C |



Avec l'étalonnage du capteur (air = 45 %, eau = 100 %), H\_min doit être réglé

au-dessus de 45 % pour que l'arrosage automatique se déclenche.



| LED | Signification |

|---|---|

| Vert | AUTO, aucun actionneur en marche |

| Jaune | AUTO, pompe ou ventilateur en marche |

| Rouge | AUTO, pompe et ventilateur en marche |

| Bleu | Mode MANU ou REGLAGE |



La notice d'utilisation complète et le schéma de câblage sont en annexe du

rapport technique.

