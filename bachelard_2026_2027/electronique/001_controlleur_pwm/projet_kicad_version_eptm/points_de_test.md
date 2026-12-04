# Points de test – 001_Contrôleur_PWM V1 (version EPTM)

Mis à jour le 03.12.2026 d'après le PCB corrigé (alimentation 48 V → 12 V → 5 V, TP3 déplacé, TP6 et TP7 retirés pendant le routage du 02.12).
Cotes en mm, repère KiCad (vue de dessus). Tous les CMS sont au BOTTOM (D2 compris depuis le 03.12).

## 1. Boucles de test

Empreinte : pastille ronde Ø2,2 mm, trou 1,0 mm. Une boucle Keystone 5000‑5004 ou un fil plié, soudé côté BOTTOM.
Chaque texte de repérage est en cuivre F.Cu avec le même texte en sérigraphie par-dessus.

| TP  | Signal     | Position (x ; y)  | Raccordement                                   | Mesure attendue                                         |
|-----|------------|-------------------|------------------------------------------------|---------------------------------------------------------|
| TP1 | GND        | 182,75 ; 108,00   | zone GND                                       | masse de la sonde (zone RS‑485)                         |
| TP2 | GND        | 131,50 ; 91,25    | zone GND                                       | masse de la sonde (zone entrées / PIC)                  |
| TP3 | VDD (+5 V) | 122,25 ; 79,25    | piste F.Cu vers le chemin VDD de J1.2          | 5,0 V ± 5 % (TSR 2-2450), ondulation < 50 mVcc          |
| TP4 | RS485_A    | 177,50 ; 108,00   | R3 / J9.3                                      | A − B au repos : 0,667 V (001 seul), 0,357 V (2 terminaisons de 120 Ω) |
| TP5 | RS485_B    | 185,25 ; 103,75   | R4 / J9.4                                      | trames différentielles pendant l'émission               |

TP3 était en (122,50 ; 83,75) : il touchait le cadre de sérigraphie. Sa place est occupée par une via VDD 0,8 / 0,4 mm, qui garde le passage B.Cu → F.Cu.

## 2. Signaux sans boucle : mesurer directement sur les pastilles existantes

Toutes ces pastilles sont au BOTTOM.

| Signal | Pastille à palper                        | Mesure attendue                                |
|--------|------------------------------------------|------------------------------------------------|
| STR    | C13 pastille 1                           | 1–2 ms / 20 ms, 0/5 V (après tampon + RC)      |
| THR    | C12 pastille 1                           | idem                                           |
| AUX1   | C11 pastille 1                           | idem                                           |
| AUX2   | C10 pastille 1                           | idem                                           |
| AUX3   | C9 pastille 1                            | idem                                           |
| AUX4   | C8 pastille 1                            | idem                                           |
| TX1    | U2 broche 4 (DI)                         | trames UART 0/5 V                              |
| RX1    | R7 pastille 2                            | 5 V au repos (tirage 10 k)                     |
| DIR    | R8 pastille 1                            | 0 V au repos, 5 V pendant l'émission           |
| /MCLR  | R1 pastille 2 (ou RESET : R2 pastille 1) | 5 V en fonctionnement                          |
| OSC1/2 | ne pas palper                            | une sonde de 10–15 pF fausse ou arrête le quartz 20 MHz |

## 3. Points d'alimentation (pastilles traversantes, accessibles côté TOP)

| Net       | Où mesurer                                   | Valeur attendue                                   |
|-----------|----------------------------------------------|---------------------------------------------------|
| +48V_IN   | J10 borne 2 (130,78 ; 151,40) ou F3 clip (116,0 ; 140,0) | tension batterie : 39,0–54,6 V (13S, 3,0–4,2 V/cellule) |
| +48V_F    | F3 clip (116,0 ; 125,0)                       | = +48V_IN (chute de F3 < 0,1 V)                   |
| +48V      | C14 borne + (130,20 ; 141,50) ou U5 broche 1 | +48V_F − 0,4 à 0,6 V (chute de D2)                |
| GND_BAT   | J10 borne 1 (125,70 ; 151,40)                 | relié à GND par R22 (0 Ω)                         |
| +12V      | F1 clip (155,0 ; 117,2) ou F2 clip (168,6 ; 115,6) | 12,0 V (TEN 60-4812WIN)                     |
| +12V_LOC  | F1 clip (140,0 ; 117,2) ou U6 broche 1        | 12,0 V                                            |
| VBUS      | F2 clip (168,6 ; 100,6) ou J9 broches 1 et 6  | 12,0 V vers les modules                           |
| VDD       | TP3 ou U6 broche 3 (132,33 ; 117,00)          | 5,0 V                                             |

Fusibles (03.12.2026) : F3 T3,15 A, F2 T1,6 A, F1 T1,25 A.
Pour mesurer un courant : retirer le fusible et placer l'ampèremètre entre ses deux clips (F1 : courant du 5 V local côté 12 V ; F2 : courant des modules ; F3 : courant batterie).
