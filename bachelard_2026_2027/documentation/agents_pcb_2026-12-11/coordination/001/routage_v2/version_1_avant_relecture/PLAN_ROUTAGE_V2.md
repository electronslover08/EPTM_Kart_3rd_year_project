# Carte 001 - PLAN DE ROUTAGE V2 (exigences de Nathanael du 16.12, 22:55) - 17.12.2026

Agent plan (sans MCP). Aucun fichier du projet modifie ; tout est dans `COORD\001\routage_v2\`. PCB du projet au depart : SHA-256 `D2C812142DA7F126500142D80343C793311270B5C8B83DC24CA64B05DFD8FCF9` (= fin de la FINITION du 16.12, `correction.md`) ; schema `5F15980C...EB70` ; **schema non modifie** (aucun TP retire).

## 1. Inventaire avant (FAITS, `angles_pistes.py` + `001_rv2_inventaire.py`)

| PCB | segments | hors 45 deg | longueur hors 45 | coudes aigus | coudes hors 45 | segments < 0,3 mm |
|---|---|---|---|---|---|---|
| origine (sauvegarde generale, routage de Nathanael) | 531 | 166 | 176.9 mm | 16 | 156 | 14 |
| actuel (apres le 16.12) | 534 | 187 | 240.8 mm | 16 | 170 | 14 |
| **simulation (apres)** | 432 | **0** | 0.0 mm | **0** | **0** | 17 (tous justifies, section 6) |

Chaines (segments entre pastilles, vias et jonctions) du PCB actuel : 326, dont **198 a reprendre** (314 segments) ; defauts {'hors45': 186, 'virage_hors45': 30, 'court<0.5': 10, 'detour': 6} ; 186 coudes mauvais aux noeuds. Hors 45 par net : GND 38, VDD 29, RS485_B 10, RS485_A 7, Net-(J7-Pin_1) 6, GND_BAT 5, VBUS 5, DIR 5, STR 5, AUX3 5, +48V 5, RESET 4, AUX4 4, Net-(J6-Pin_1) 4.

Constat : la plupart des defauts sont des **bouts de piste de travers dans les pastilles** (la piste arrive au bord de la pastille puis un petit segment de 0,5 a 1 mm rejoint le centre a 20-40 deg), des coudes a 40-50 deg, et les liaisons recreees en S2 vers les vias deplaces (R06). 11 segments etaient **en double exact** dans le routage d origine (GND pres de R14, VDD pres de C3).

## 2. Regles appliquees

- directions 0/45/90/135 deg ; virages de 45 deg ; virage > 90 deg interdit ; 90 deg seulement si justifie
- segment interieur >= 0,5 mm sauf 2e segment depuis une pastille du TQFP U3 (>= 0,2 mm)
- arrivee dans l axe : TQFP/SOIC = grand axe ; pastilles >= 1 mm = 2 axes (diagonale tolerée avec penalite) ; rondes, vias : 8 directions
- meme couche, meme largeur que la piste remplacee (0,508 / 1,27 ; 0,381 et 1,00 des derogations D-001-10 et D-001-04 non touches)
- isolations du .kicad_dru du projet (0,30 ; 0,40 Alim_1A ; 0,60 48 V ; 0,24 pastilles U3 ; 0,25 pistes B.Cu sur le courtyard de U3) + 0,005 mm ; bord 0,5 ; trou-cuivre 0,35
- aucun via ajoute ; 2 vias de S2 deplaces sur l axe de leurs pistes (R06 >= 1,0 verifie par pcbcheck)
- routage d origine propre garde (uuid conserves) : 155 segments gardes
- quartz : seulement les segments fautifs, longueurs <= origine (OSC1 et OSC2 plus courts)

## 3. Methode (FAITS)

Routeur ecrit pour la carte (`COORD\scripts\001_rv2_routeur.py`, py_compile + pyflakes 0, execute) : pour chaque chaine fautive, (1) **redressement** du trace de Nathanael (directions arrondies a 45 deg, longueurs par moindres carres, fenetre la plus petite possible autour du defaut : le reste de la chaine garde ses sommets et ses uuid) ; (2) coude unique ; (3) A* octilineaire (grille 0,1 mm, cout de coude, isolations des regles) si (1) et (2) echouent ; variantes d arret dans le cuivre de la pastille sur l axe de la piste (supprime les petits crochets de bout). Choix au cout (longueur, coudes, ecart au trace d origine, arrivee hors axe). 7 lots dessines a la main quand le routeur ne trouvait pas de solution propre (section 4). Chaque trace est controle : angles, segments interieurs, isolation, recouvrement d une piste du meme net, angle aux noeuds.

## 4. Chaines reprises (avant -> apres)

136 chaines reprises par le routeur + 7 lots manuels + 11 doublons supprimes + 2 vias deplaces + TP3 deplace. Segments : 155 gardes (uuid conserves), 379 supprimes, 277 crees ; longueur totale de cuivre 1368.2 -> 1331.7 mm.

### 4.1 Lots dessines a la main

- **M1 GND U1.8-U1.10 vers R14.2** : Les 3 pastilles GND U1.8/U1.9/U1.10 arrivaient de travers (8 a 14 deg) sur 3 noeuds differents dans R14.2 ; remplacees par une fourche symetrique : 3 sorties horizontales dans l'axe des pastilles, 2 diagonales a 45 deg qui rejoignent la sortie de U1.9, puis R14.2 (arret dans la pastille, 0,155 mm sous le centre, sur l'axe de U1.9). (supprime 7 segments, cree 6 ; marges d isolation [0.842, 0.739, 0.272, 0.272, 0.739, 0.691] mm)
- **M2 THR R17.2** : Deux pistes THR quittaient le centre de R17.2 a 50 deg l'une de l'autre (coude aigu). Vers U3.35 : sortie a 45 deg puis verticale existante. Vers C12.1 : une seule diagonale a 45 deg (x - y = 42,9), qui supprime le crochet de 0,1 mm et les 2 bouts de travers ; arrets dans les pastilles a 0,21 mm (R17.2) et 0,044 mm (C12.1) du centre ; 0,329 mm de C12.2 (comme a l'origine). (supprime 7 segments, cree 3 ; marges d isolation [0.245, 0.126, 0.133] mm)
- **M3 Net-(J6-Pin_1) R12.1** : Deux pistes quittaient le centre de R12.1 vers le bas a 22 deg l'une de l'autre, la boucle vers J6.1 avait un crochet de 0,4 mm et une arrivee a 40 deg. Nouveau : R12.1 -> verticale 0,5 -> 45 deg -> horizontale sous R13.1 (0,346 mm, comme a l'origine) -> 45 deg (x - y = 33,8 ; 0,382 mm du coin de R13.1) -> verticale 0,5 -> 45 deg (x - y = 34,3 ; 0,425 mm du coin de J5.1) -> J6.1 (arret a 0,085 mm du centre). Le cran vertical de 0,5 mm est impose : la diagonale doit etre <= 33,97 pres de R13.1 et >= 34,12 pres de J5.1. U1.5 : sortie horizontale dans l'axe de U1.5, 45 deg, verticale existante, diagonale existante prolongee jusqu'a la verticale de R12.1 (jonction dans la pastille). (supprime 11 segments, cree 9 ; marges d isolation [0.746, 0.398, 0.046, 0.186, 0.323, 0.125, 0.111, 0.111, 0.182] mm)
- **M4 RS485_A cran 0,1 mm** : Cran vertical de 0,1 mm entre deux diagonales paralleles (x + y = 246,9 puis 246,8) sur RS485_A F.Cu. Le segment protege e51783ac (D-001-10, 0,381) est garde ; la diagonale suivante est prolongee sur le meme axe x + y = 246,9 jusqu'a l'horizontale y = 94,3 (fin en (152,6 ; 94,3)) ; l'horizontale est recreee a partir de 152,6. Isolation : 0,41 mm de la piste AUX3 parallele (0,48 avant). (supprime 3 segments, cree 2 ; marges d isolation [0.015, 0.392] mm)
- **M5 VDD TP3 et J1.2** : TP3 descendu de 0,25 mm (etiquette VDD hors de la tete de vis M3). Reseau VDD F.Cu refait : via a4e5dbe2 -> verticale x = 122,5 -> 45 deg court dans la pastille -> centre de TP3 ; TP3 -> diagonale x + y = 201,75 -> horizontale y = 76,7 -> diagonale x - y = 54,5 jusqu'a J1.2 (arret a 0,127 mm du centre). Supprime le coude a 16 deg (via), la liaison a 73 deg vers l'ancien centre de TP3 et l'arrivee a 35 deg sur J1.2. (supprime 7 segments, cree 5 ; marges d isolation [9.0, 9.0, 0.828, 0.216, 0.355] mm)
- **M6 boucles J7 J8 abaissees de 0,25 mm** : TP3 descend de 0,25 mm : les sommets horizontaux des 2 boucles B.Cu Net-(J7-Pin_1) (y 81,0 -> 81,25) et Net-(J8-Pin_1) (y 82,0 -> 82,25) descendent d'autant, sur les memes diagonales (x + y = 202,3 et 203,7 a gauche ; x - y = 43,1 et 41,7 a droite) : ecart TP3 - J7 0,396 mm (comme a l'origine), J7 - J8 0,492 mm (comme a l'origine), via VDD a4e5dbe2 - J8 0,846 mm. Sans ce lot, le routeur contournait TP3 par le haut (+4,6 mm). (supprime 6 segments, cree 6 ; marges d isolation [0.182, 0.096, 0.182, 0.182, 0.182, 0.182] mm)
- **M7 OSC1 arrivee sur Y1.1 (quartz)** : Quartz : seul le dernier segment OSC1 (166,1 ; 106,7)-(169,94 ; 107,6) etait a 13,2 deg (dans le cuivre de Y1.1). Correction minimale : la diagonale existante a 45 deg partant de (165,4 ; 106,0) est prolongee jusqu'a (167,0 ; 107,6), sur l'axe de la pastille Y1.1 (7,875 x 2,0 mm), 1,0 mm a l'interieur de son bord gauche. Longueur OSC1 U3.30 -> Y1.1 : 16,709 -> 14,042 mm (plus courte, critere quartz 'longueur <=' respecte) ; aucun autre segment du quartz deplace. (supprime 2 segments, cree 1 ; marges d isolation [9.0] mm)

### 4.2 Vias deplaces (R06 verifie par pcbcheck : 3 violations R06 = les 3 de D-001-05/06, comme avant)

- via AUX4 7d5c12fd : (160.635 ; 84.886) -> (160.9 ; 85.3). Via AUX4 deplace en S2 (R06) hors des axes de ses 2 pistes (F.Cu a 0,56 deg, B.Cu a 49 deg). Nouvelle position sur l'axe a 45 deg x - y = 75,6 (milieu du couloir entre les diagonales VDD x - y = 74,2 et AUX2 x - y = 77,1) : B.Cu = une diagonale de 0,99 mm puis la verticale existante vers U3.8 ; F.Cu (A*) = 45 deg depuis le via 1c4d995d, horizontale y = 85,1 puis 45 deg de 0,28 mm dans le via (sous son cuivre). R06 : 1,471 mm de C3.1 (VDD) ; la position (160,4 ; 84,8), sur l'horizontale, donnait 0,766 mm (refusee).
- via GND 830205f0 : (131.35 ; 106.1) -> (131.35 ; 105.95). Via GND deplace en S2 (R06) : piste F.Cu (135,0 ; 109,6) a 44,5 deg et bout B.Cu de 0,47 mm a 58 deg. Nouvelle position sur l'axe x - y = 25,4, commun a la diagonale F.Cu et a la diagonale B.Cu venant de (129,0 ; 103,6) : les 2 pistes deviennent exactement a 45 deg ; deplacement 0,150 mm vers le haut.

### 4.3 Doublons supprimes (routage d origine)

- GND B.Cu [129.0, 103.6]-[131.1, 105.7] : 29f3217c supprime, 01ec69f0 garde
- GND B.Cu [129.0, 103.6]-[131.1, 105.7] : 481291c3 supprime, 01ec69f0 garde
- GND B.Cu [129.8, 100.4]-[129.5, 100.7] : 74f01df2 supprime, 6ea36cf3 garde
- GND B.Cu [129.5, 100.7]-[129.0, 101.2] : 9e4c5910 supprime, 75a3f687 garde
- GND B.Cu [129.5, 100.7]-[129.0, 101.2] : b3135257 supprime, 75a3f687 garde
- GND B.Cu [129.0, 101.2]-[129.0, 103.6] : cc29c86d supprime, bcec726e garde
- GND B.Cu [129.0, 101.2]-[129.0, 103.6] : cf79d421 supprime, bcec726e garde
- VDD B.Cu [158.6, 84.4]-[158.6, 83.6] : 60451141 supprime, 5952fc05 garde
- VDD B.Cu [160.8, 88.3]-[160.8, 86.6] : a1b4e523 supprime, 24cc564c garde
- VDD B.Cu [158.6, 83.6]-[158.3, 83.3] : d48c4130 supprime, 486885d8 garde
- VDD B.Cu [160.8, 86.6]-[158.6, 84.4] : df695b6f supprime, 62315b4f garde

### 4.4 Table des chaines reprises par le routeur

| net | couche | de -> a | defauts | methode | L avant -> apres (mm) | ecart moyen au trace d origine | marge isolation |
|---|---|---|---|---|---|---|---|
| GND | B.Cu | jonction -> via 830205f0 | via_deplace | redressement fenetre 0-0 | 0.35 -> 0.35 | 0.000 | 0.396 |
| Net-(J3-Pin_1) | B.Cu | pastille R9.1 -> jonction (dans R9.1) | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R9.1 retire | 0.78 -> 0.71 | 0.048 | 0.846 |
| RESET | B.Cu | pastille R1.1 -> jonction (dans R1.1) | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R1.1 retire | 0.78 -> 0.71 | 0.048 | 0.356 |
| GND | B.Cu | pastille U1.1 -> via 5d0e6ac6 | hors45 | A* lam=0.3 marge=0.02 | 1.02 -> 1.14 | 0.107 | 0.382 |
| GND | B.Cu | pastille C4.2 -> via dec634fe | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C4.2 retire | 1.10 -> 0.76 | 0.138 | 0.392 |
| GND | B.Cu | pastille C5.2 -> via 8173bfa0 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C5.2 retire | 1.10 -> 0.76 | 0.138 | 0.394 |
| STR | B.Cu | pastille R16.2 -> via bedb6862 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R16.2 retire | 1.12 -> 0.90 | 0.107 | 0.323 |
| GND | B.Cu | pastille U2.5 -> via 26f6f9b9 | hors45 | redressement fenetre 0-0 | 1.12 -> 1.16 | 0.056 | 0.392 |
| GND | B.Cu | pastille R8.2 -> via a49fa380 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R8.2 retire | 1.13 -> 0.58 | 0.175 | 0.232 |
| GND | B.Cu | pastille C10.2 -> via 170e648a | hors45 | redressement fenetre 0-0 + bout decale dans C10.2 | 1.14 -> 1.06 | 0.234 | 0.394 |
| GND | B.Cu | pastille R12.2 -> via 63080104 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R12.2 retire | 1.14 -> 0.80 | 0.140 | 1.146 |
| VDD | B.Cu | pastille C7.1 -> via a86bd27f | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C7.1 retire | 1.14 -> 1.07 | 0.041 | 0.454 |
| GND | B.Cu | pastille C7.2 -> via e100dddf | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C7.2 retire | 1.15 -> 1.09 | 0.037 | 0.469 |
| GND | B.Cu | pastille C5.2 -> via 6d502e89 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C5.2 retire | 1.15 -> 1.04 | 0.061 | 0.449 |
| GND | B.Cu | pastille C2.2 -> via c932cb54 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C2.2 retire | 1.20 -> 1.19 | 0.008 | 0.457 |
| VDD | B.Cu | pastille C4.1 -> via c333017d | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C4.1 retire | 1.20 -> 0.86 | 0.144 | 0.175 |
| VDD | B.Cu | pastille R2.2 -> via 40f79290 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R2.2 retire | 1.20 -> 1.10 | 0.057 | 0.392 |
| Net-(J4-Pin_1) | B.Cu | pastille R10.1 -> via 04ffd414 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R10.1 retire | 1.20 -> 1.10 | 0.057 | 0.438 |
| GND | B.Cu | pastille C13.2 -> via 308741f1 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C13.2 retire | 1.21 -> 1.04 | 0.087 | 0.508 |
| GND | B.Cu | pastille C9.2 -> via 7b48de0a | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C9.2 retire | 1.21 -> 1.04 | 0.087 | 0.394 |
| RS485_B | B.Cu | pastille R5.1 -> via 5627d104 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R5.1 retire | 1.22 -> 1.00 | 0.103 | 0.492 |
| GND | B.Cu | pastille R4.1 -> via 573c7f70 | hors45 | redressement fenetre 0-0 + bout decale dans R4.1 | 1.23 -> 1.18 | 0.223 | 0.451 |
| RX1 | B.Cu | pastille U2.1 -> via 5a6fd4d9 | hors45 | redressement fenetre 0-0 | 1.24 -> 1.34 | 0.124 | 0.394 |
| GND | B.Cu | pastille R14.2 -> via cf8fefd9 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R14.2 retire | 1.25 -> 0.85 | 0.160 | 1.346 |
| DIR | B.Cu | pastille U2.3 -> pastille U2.2 | arrivee | redressement fenetre 0-0 | 1.27 -> 1.27 | 0.000 | 0.449 |
| AUX4 | B.Cu | pastille C8.1 -> via 1c4d995d | hors45 | redressement fenetre 0-0 | 1.28 -> 1.38 | 0.131 | 0.684 |
| DIR | B.Cu | via 15e4f837 -> pastille R8.1 | hors45, virage_hors45 | redressement fenetre 0-0 + bout decale dans R8.1 | 1.28 -> 1.20 | 0.056 | 0.192 |
| GND | B.Cu | pastille C12.2 -> via 33ac1498 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C12.2 retire | 1.32 -> 0.86 | 0.173 | 0.449 |
| RX1 | B.Cu | pastille R7.2 -> via b91d1f12 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R7.2 retire | 1.33 -> 0.88 | 0.172 | 0.451 |
| VDD | B.Cu | pastille U2.8 -> via 631d9a6e | hors45 | A* lam=0.3 marge=0.02 | 1.36 -> 1.72 | 0.202 | 0.256 |
| GND | B.Cu | pastille C8.2 -> via b8ceba32 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C8.2 retire | 1.46 -> 1.41 | 0.026 | 0.485 |
| Net-(J8-Pin_1) | B.Cu | pastille R14.1 -> via 320e5735 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de R14.1 retire | 1.51 -> 1.40 | 0.024 | 0.182 |
| GND | B.Cu | pastille R9.2 -> via da8029eb | hors45 | redressement fenetre 0-0 + bout dans le cuivre de R9.2 retire | 1.56 -> 1.10 | 0.179 | 0.451 |
| GND | B.Cu | pastille D1.1 -> via afbec79a | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de D1.1 retire | 1.56 -> 1.40 | 0.050 | 0.606 |
| AUX3 | B.Cu | via 73ace7a1 -> pastille C9.1 | hors45 | redressement fenetre 0-0 + bout dans le cuivre de C9.1 retire | 1.77 -> 1.33 | 0.119 | 0.430 |
| GND | B.Cu | pastille U1.19 -> via b40b6429 | hors45, virage_hors45 | redressement fenetre 0-1 | 1.92 -> 2.05 | 0.119 | 0.416 |
| Net-(J7-Pin_1) | B.Cu | pastille U1.6 -> via 13a40136 | hors45, virage_hors45 | coude unique + bout dans le cuivre de U1.6 retire | 2.08 -> 1.81 | 0.047 | 0.181 |
| VDD | B.Cu | pastille R7.1 -> via 2d588fe6 | hors45, virage_hors45 | redressement fenetre 0-0 | 2.18 -> 2.21 | 0.012 | 0.156 |
| GND | B.Cu | pastille C7.2 -> via a83f88f2 | hors45, virage_hors45 | redressement fenetre 0-0 | 2.20 -> 1.80 | 0.120 | 0.593 |
| GND | B.Cu | pastille C6.2 -> via fc26cc3b | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de C6.2 retire | 2.22 -> 1.95 | 0.094 | 1.299 |
| RS485_A | B.Cu | pastille J9.3 -> jonction | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de J9.3 retire | 2.26 -> 2.16 | 0.016 | 0.079 |
| STR | B.Cu | via 4acdc6e3 -> pastille C13.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 2.34 -> 2.14 | 0.069 | 0.469 |
| RS485_A | B.Cu | pastille R3.1 -> pastille TP4.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 2.38 -> 2.57 | 0.250 | 0.748 |
| VDD | B.Cu | pastille U2.8 -> pastille C5.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 2.41 -> 2.48 | 0.106 | 0.226 |
| RS485_B | B.Cu | pastille R4.2 -> pastille TP5.1 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de TP5.1 retire | 2.45 -> 2.40 | 0.007 | 0.721 |
| STR | F.Cu | via bedb6862 -> via 4acdc6e3 | hors45 | redressement fenetre 0-0 | 2.51 -> 2.55 | 0.051 | 0.508 |
| AUX3 | B.Cu | pastille R20.2 -> via cdeec3f1 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de R20.2 retire | 2.67 -> 2.30 | 0.017 | 0.192 |
| Net-(J5-Pin_1) | B.Cu | pastille R11.1 -> via 335862ea | hors45, virage_hors45 | trace d origine + bout decale dans R11.1 | 2.87 -> 2.86 | 0.054 | 0.182 |
| GND | B.Cu | pastille C1.2 -> via 0abf1bb2 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de C1.2 retire | 2.88 -> 2.69 | 0.029 | 0.449 |
| RS485_B | B.Cu | via dbaf4cb2 -> pastille R4.2 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de R4.2 retire | 2.91 -> 2.55 | 0.000 | 0.115 |
| GND | B.Cu | pastille R11.2 -> via a55b8295 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de R11.2 retire | 3.04 -> 2.97 | 0.011 | 0.846 |
| Net-(J3-Pin_1) | B.Cu | pastille U1.2 -> pastille R9.1 | hors45, virage_hors45 | trace d origine + 2 bouts decales | 3.05 -> 3.01 | 0.060 | 0.161 |
| Net-(J7-Pin_1) | F.Cu | via 13a40136 -> via 34dd3037 | hors45 | redressement fenetre 0-0 | 3.08 -> 3.09 | 0.017 | 0.263 |
| Net-(J8-Pin_1) | B.Cu | pastille U1.7 -> pastille R14.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 3.15 -> 3.24 | 0.130 | 0.416 |
| AUX2 | B.Cu | pastille R19.2 -> pastille C10.1 | hors45, virage_hors45 | redressement fenetre 0-1 | 3.20 -> 3.18 | 0.215 | 0.846 |
| AUX4 | B.Cu | pastille R21.2 -> via 1c4d995d | hors45, virage_hors45 | coude unique | 3.22 -> 2.90 | 0.151 | 0.684 |
| AUX4 | B.Cu | via 7d5c12fd -> pastille U3.8 | via_deplace | redressement fenetre 0-1 | 3.29 -> 3.29 | 0.000 | 0.031 |
| Net-(U1-Y4) | B.Cu | pastille R20.1 -> pastille U1.14 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de R20.1 retire | 3.43 -> 3.06 | 0.012 | 0.416 |
| AUX3 | B.Cu | pastille U3.39 -> via 1a1e5207 | hors45, virage_hors45 | redressement fenetre 1-2 | 3.44 -> 3.50 | 0.039 | 0.031 |
| GND | B.Cu | jonction -> pastille C4.2 | hors45, virage_hors45 | trace d origine + bout decale dans C4.2 | 3.50 -> 3.49 | 0.004 | 0.021 |
| +48V | B.Cu | pastille D2.2 -> jonction | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de D2.2 retire | 3.62 -> 3.30 | 0.098 | 9.000 |
| Net-(J8-Pin_1) | B.Cu | jonction -> pastille J8.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 3.65 -> 3.63 | 0.005 | 0.182 |
| RESET | B.Cu | pastille R2.1 -> pastille J1.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 3.69 -> 3.46 | 0.114 | 0.465 |
| AUX1 | B.Cu | pastille R18.2 -> pastille C11.1 | hors45, virage_hors45 | trace d origine + 2 bouts decales | 3.81 -> 3.78 | 0.035 | 0.121 |
| VBUS | F.Cu | pastille TP8.1 -> jonction | hors45 | redressement fenetre 0-0 + bout dans le cuivre de TP8.1 retire | 3.81 -> 3.50 | 0.148 | 0.480 |
| VDD | B.Cu | pastille U3.28 -> pastille C4.1 | hors45, virage_hors45 | redressement fenetre 0-1 | 3.92 -> 3.95 | 0.252 | 0.031 |
| Net-(U1-Y1) | B.Cu | pastille R17.1 -> pastille U1.17 | hors45, virage_hors45 | A* lam=0.3 marge=0.05 | 3.98 -> 4.04 | 0.302 | 0.051 |
| GND | B.Cu | pastille R10.2 -> via f44083c1 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de R10.2 retire | 4.11 -> 4.00 | 0.007 | 0.692 |
| VDD | B.Cu | pastille J8.2 -> via a4e5dbe2 | hors45, virage_hors45 | redressement fenetre 0-2 | 4.14 -> 4.29 | 0.104 | 0.692 |
| Net-(U1-Y0) | B.Cu | pastille R16.1 -> pastille U1.18 | hors45, virage_hors45 | A* lam=1.0 marge=0.05 | 4.30 -> 4.25 | 0.088 | 0.058 |
| OSC1 | B.Cu | pastille Y1.1 -> pastille C1.1 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de Y1.1 retire | 4.45 -> 4.42 | 0.031 | 0.933 |
| Net-(J3-Pin_1) | B.Cu | jonction -> pastille J3.1 | hors45, virage_hors45 | trace d origine + bout decale dans J3.1 | 4.67 -> 4.67 | 0.007 | 0.056 |
| DIR | B.Cu | pastille U2.2 -> pastille R8.1 | hors45, virage_hors45 | redressement fenetre 0-1 | 5.01 -> 5.33 | 0.356 | 0.449 |
| GND | B.Cu | pastille C11.2 -> via ec38170f | hors45, virage_hors45 | redressement fenetre 0-1 | 5.01 -> 5.07 | 0.144 | 0.355 |
| OSC2 | B.Cu | pastille C2.1 -> pastille U3.31 | hors45, virage_hors45 | redressement fenetre 0-2 | 5.05 -> 5.02 | 0.076 | 0.031 |
| OSC2 | B.Cu | pastille Y1.2 -> pastille C2.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 5.20 -> 4.73 | 0.317 | 0.934 |
| +48V_F | B.Cu | pastille F3.2 -> pastille D2.1 | hors45, virage_hors45 | trace d origine + 2 bouts decales | 5.41 -> 5.37 | 0.047 | 9.000 |
| VBUS | F.Cu | pastille J9.6 -> jonction | hors45, virage_hors45 | trace d origine + bout decale dans J9.6 | 5.47 -> 5.45 | 0.036 | 0.277 |
| Net-(J7-Pin_1) | B.Cu | jonction -> pastille J7.1 | hors45, virage_hors45 | trace d origine + bout decale dans J7.1 | 5.57 -> 5.57 | 0.006 | 0.056 |
| GND | F.Cu | via 26f6f9b9 -> via 6d502e89 | hors45 | redressement fenetre 0-0 | 5.73 -> 5.79 | 0.074 | 0.501 |
| VBUS | F.Cu | pastille F2.2 -> pastille J9.1 | hors45, virage_hors45 | redressement fenetre 0-0 + bout dans le cuivre de F2.2 retire | 5.74 -> 4.71 | 0.061 | 0.745 |
| GND_BAT | B.Cu | pastille D3.2 -> pastille U5.2 | hors45, virage_hors45 | redressement fenetre 0-0 | 5.76 -> 5.86 | 0.095 | 9.000 |
| +48V | B.Cu | pastille D3.1 -> pastille U5.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 5.77 -> 5.86 | 0.105 | 9.000 |
| {slash}MCLR | B.Cu | pastille U3.18 -> pastille R1.2 | hors45, virage_hors45 | redressement fenetre 1-2 + bout dans le cuivre de R1.2 retire | 5.90 -> 5.58 | 0.012 | 0.031 |
| STR | B.Cu | pastille C13.1 -> via 367e0845 | hors45, virage_hors45 | trace d origine + bout decale dans C13.1 | 5.96 -> 5.94 | 0.016 | 0.274 |
| RX1 | B.Cu | pastille U3.1 -> via 5a6fd4d9 | arrivee, court<0.5 | A* lam=0.3 marge=0.02 | 6.01 -> 6.10 | 0.071 | 0.031 |
| RS485_B | B.Cu | via 7c7e45d0 -> via 8061c796 | hors45, virage_hors45 | redressement fenetre 0-1 | 6.02 -> 5.96 | 0.055 | 0.200 |
| VDD | B.Cu | via 4c927da7 -> pastille C6.1 | hors45, virage_hors45 | redressement fenetre 0-1 | 6.04 -> 5.69 | 0.667 | 1.107 |
| RS485_A | B.Cu | pastille R5.2 -> pastille TP4.1 | hors45, virage_hors45 | redressement fenetre 0-1 | 6.13 -> 5.92 | 0.286 | 0.677 |
| DIR | B.Cu | pastille U3.3 -> via 81807eb8 | hors45, virage_hors45 | A* lam=0.3 marge=0.02 | 6.19 -> 6.18 | 0.154 | 0.012 |
| RS485_B | B.Cu | pastille U2.7 -> via 544069e2 | hors45, virage_hors45 | A* lam=0.3 marge=0.02 | 6.28 -> 6.24 | 0.014 | 0.072 |
| VDD | B.Cu | pastille U1.20 -> pastille C7.1 | hors45, virage_hors45 | A* lam=1.0 marge=0.02 | 6.49 -> 6.44 | 0.059 | 0.089 |
| Net-(D1-A) | B.Cu | pastille R6.2 -> pastille D1.2 | hors45, virage_hors45 | trace d origine + 2 bouts decales | 6.50 -> 6.45 | 0.020 | 0.071 |
| VBUS | F.Cu | jonction -> pastille J9.1 | hors45, virage_hors45 | trace d origine + bout decale dans J9.1 | 6.81 -> 6.81 | 0.005 | 0.107 |
| RS485_B | F.Cu | via 7c7e45d0 -> via 544069e2 | hors45, virage_hors45 | redressement fenetre 0-1 | 6.99 -> 7.04 | 0.022 | 0.518 |
| DIR | F.Cu | via 15e4f837 -> via 81807eb8 | hors45, virage_hors45 | redressement fenetre 1-2 | 7.00 -> 7.02 | 0.004 | 0.296 |
| RX1 | F.Cu | via 5a6fd4d9 -> via b91d1f12 | hors45, virage_hors45 | redressement fenetre 0-1 | 7.11 -> 7.08 | 0.004 | 0.470 |
| VDD | B.Cu | pastille C4.1 -> via 4cbc8d6a | hors45, virage_hors45 | redressement fenetre 0-2 | 7.17 -> 7.14 | 0.019 | 0.089 |
| Net-(J7-Pin_1) | B.Cu | pastille R13.1 -> pastille J7.1 | hors45, virage_hors45 | trace d origine + 2 bouts decales | 7.51 -> 7.50 | 0.008 | 0.056 |
| RS485_A | B.Cu | pastille U2.6 -> jonction | detour, hors45, virage_hors45 | redressement fenetre 0-1 | 7.95 -> 8.11 | 0.051 | 0.152 |
| GND | B.Cu | jonction -> jonction | court<0.5 | redressement fenetre 1-1 | 8.48 -> 8.48 | 0.000 | 0.086 |
| VDD | F.Cu | pastille J1.2 -> via 40f79290 | hors45, virage_hors45 | trace d origine + bout decale dans J1.2 | 8.49 -> 8.44 | 0.014 | 1.240 |
| GND | B.Cu | pastille R22.2 -> via f44c7b04 | hors45, virage_hors45 | redressement fenetre 0-0 | 8.53 -> 9.07 | 0.780 | 0.511 |
| AUX3 | F.Cu | via 4b56235b -> via 1a1e5207 | hors45, virage_hors45 | redressement fenetre 0-1 | 8.86 -> 8.83 | 0.030 | 0.104 |
| VDD | B.Cu | jonction -> via b7608555 | hors45, virage_hors45 | redressement fenetre 1-3 | 9.01 -> 9.07 | 0.011 | 0.592 |
| GND | B.Cu | pastille U3.6 -> via f0757b3a | hors45, virage_hors45 | redressement fenetre 1-3 | 9.40 -> 8.61 | 0.161 | 0.031 |
| GND_BAT | B.Cu | pastille U5.2 -> pastille C14.2 | hors45, virage_hors45 | redressement fenetre 0-0 | 9.95 -> 10.10 | 0.205 | 0.895 |
| +48V | F.Cu | pastille U5.1 -> pastille C14.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 10.21 -> 10.13 | 0.169 | 1.015 |
| RS485_A | B.Cu | jonction -> pastille R5.2 | hors45, virage_hors45 | trace d origine + bout decale dans R5.2 | 10.27 -> 10.27 | 0.004 | 0.107 |
| RS485_B | B.Cu | pastille J9.4 -> via dbaf4cb2 | hors45, virage_hors45 | trace d origine + bout decale dans J9.4 | 10.54 -> 10.48 | 0.011 | 0.392 |
| VDD | B.Cu | pastille R6.1 -> via 4c927da7 | hors45, virage_hors45 | redressement fenetre 0-1 | 10.94 -> 10.90 | 0.012 | 1.346 |
| Net-(J4-Pin_1) | F.Cu | via 04ffd414 -> pastille J4.1 | hors45, virage_hors45 | redressement fenetre 0-1 | 11.07 -> 11.05 | 0.003 | 0.201 |
| VDD | F.Cu | via 2d588fe6 -> via a86bd27f | court<0.5, hors45, virage_hors45 | redressement fenetre 1-4 | 11.64 -> 11.45 | 0.208 | 0.496 |
| AUX4 | F.Cu | via 1c4d995d -> via 7d5c12fd | hors45, virage_hors45, via_deplace | A* lam=0.3 marge=0.02 | 11.66 -> 11.60 | 0.103 | 0.096 |
| VDD | B.Cu | pastille C6.1 -> pastille C7.1 | hors45, virage_hors45 | redressement fenetre 0-1 | 11.90 -> 12.06 | 0.312 | 0.246 |
| VDD | B.Cu | pastille R3.2 -> pastille R6.1 | hors45, virage_hors45 | trace d origine + 2 bouts decales | 12.14 -> 12.12 | 0.008 | 0.171 |
| VDD | B.Cu | pastille U6.3 -> pastille U1.20 | hors45, virage_hors45 | trace d origine + 2 bouts decales | 13.19 -> 13.18 | 0.008 | 0.196 |
| Net-(J4-Pin_1) | B.Cu | pastille U1.3 -> via 04ffd414 | hors45, virage_hors45 | A* lam=1.0 marge=0.02 | 13.91 -> 13.78 | 0.053 | 0.102 |
| +12V | F.Cu | pastille F1.1 -> pastille F2.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 14.20 -> 14.26 | 0.500 | 0.915 |
| +12V_LOC | B.Cu | pastille F1.2 -> pastille U6.1 | hors45, virage_hors45 | A* lam=0.3 marge=0.02 | 15.22 -> 15.18 | 0.164 | 0.082 |
| +48V_IN | B.Cu | pastille J10.2 -> pastille F3.1 | hors45, virage_hors45 | redressement fenetre 0-0 | 15.27 -> 15.45 | 0.513 | 1.031 |
| Net-(J5-Pin_1) | F.Cu | via 335862ea -> pastille J5.1 | detour, hors45, virage_hors45 | A* lam=0.3 marge=0.02 | 15.34 -> 14.83 | 0.050 | 0.056 |
| GND | F.Cu | via 830205f0 -> via e100dddf | via_deplace | redressement fenetre 0-1 | 15.79 -> 15.81 | 0.017 | 0.500 |
| GND_BAT | F.Cu | pastille J10.1 -> pastille C14.2 | hors45, virage_hors45 | redressement fenetre 0-1 | 16.67 -> 16.76 | 0.934 | 0.603 |
| AUX2 | B.Cu | pastille U3.9 -> pastille C10.1 | hors45, virage_hors45 | redressement fenetre 4-5 | 17.41 -> 17.39 | 0.003 | 0.021 |
| AUX1 | B.Cu | pastille U3.10 -> pastille C11.1 | hors45, virage_hors45 | trace d origine + bout decale dans C11.1 | 18.05 -> 17.96 | 0.004 | 0.031 |
| Net-(U1-Y5) | B.Cu | pastille R21.1 -> pastille U1.13 | hors45, virage_hors45 | A* lam=0.3 marge=0.05 | 20.32 -> 20.19 | 0.117 | 0.047 |
| RS485_B | F.Cu | via 8061c796 -> via b9c325d8 | hors45, virage_hors45 | redressement fenetre 0-1 | 21.96 -> 22.00 | 0.003 | 0.296 |
| RS485_B | B.Cu | via b9c325d8 -> pastille J9.4 | hors45, virage_hors45 | trace d origine + bout decale dans J9.4 | 23.68 -> 23.64 | 0.002 | 0.111 |
| VDD | F.Cu | via 1f5183c0 -> via 4cbc8d6a | hors45, virage_hors45 | redressement fenetre 0-3 | 24.47 -> 24.30 | 0.066 | 0.211 |
| Net-(U1-Y3) | B.Cu | pastille R19.1 -> pastille U1.15 | hors45, virage_hors45 | A* lam=0.3 marge=0.05 | 26.06 -> 25.41 | 0.144 | 0.053 |
| Net-(U1-Y2) | B.Cu | pastille R18.1 -> pastille U1.16 | hors45, virage_hors45 | A* lam=0.3 marge=0.02 | 30.61 -> 30.64 | 0.010 | 0.153 |
| Net-(J7-Pin_1) | B.Cu | via 34dd3037 -> jonction | hors45, virage_hors45 | redressement fenetre 0-1 | 32.02 -> 32.01 | 0.000 | 0.139 |
| +12V | B.Cu | pastille F2.1 -> pastille U5.4 | hors45, virage_hors45 | redressement fenetre 0-1 | 34.12 -> 34.26 | 0.567 | 5.222 |
| RESET | B.Cu | jonction -> pastille R2.1 | hors45, virage_hors45 | redressement fenetre 5-6 | 38.29 -> 38.26 | 0.002 | 0.045 |
| DB1 | B.Cu | pastille U3.16 -> pastille J1.5 | detour, hors45, virage_hors45 | trace d origine + bout decale dans J1.5 | 54.47 -> 54.37 | 0.001 | 0.021 |

Points avant / apres et uuid de chaque chaine : `PLAN_ROUTAGE_V2.json`, cle `chaines`.

## 5. Quartz, detours, coudes a 90 deg

- Quartz (OSC1 / OSC2) : seules les chaines fautives (bouts de travers a 13-22 deg) sont reprises ; longueurs OSC1 Y1.1->C1.1 4,453 -> 4,425 ; OSC1 U3.30->Y1.1 16,709 -> 14,042 (lot M7) ; OSC2 C2.1->U3.31 5,053 -> 5,016 ; OSC2 Y1.2->C2.1 5,200 -> 4,733 mm : **toutes plus courtes**. Symetrie : arrivee verticale sur C1.1 et C2.1, arrivee a 45 deg dans les grandes pastilles Y1.1 / Y1.2.
- Detours (longueur / plus court chemin octilineaire LIBRE, A* sans penalite d ecart, `001_rv2_libre.py`) :
  - GND B.Cu pastille U3.29 -> pastille C4.2 : 8.72 mm, droite octilineaire 5.85, plus court libre None -> ratio None
  - Net-(J5-Pin_1) F.Cu via 335862ea -> pastille J5.1 : 14.25 mm, droite octilineaire 10.64, plus court libre 14.146 -> ratio 1.008
  - Net-(J7-Pin_1) B.Cu via 34dd3037 -> pastille J7.1 : 49.92 mm, droite octilineaire 17.35, plus court libre 49.249 -> ratio 1.014
  - Net-(J8-Pin_1) B.Cu via b66591a5 -> pastille J8.1 : 39.38 mm, droite octilineaire 20.00, plus court libre 36.282 -> ratio 1.085
  - RS485_A B.Cu pastille U2.6 -> via b4c974a2 : 11.13 mm, droite octilineaire 7.48, plus court libre 10.764 -> ratio 1.034
  - GND U3.29 -> C4.2 (routage d origine, segment protege D-001-10 0,381) : contourne C4.1 (VDD) ; A* libre sans solution au depart de la pastille fine du TQFP ; la ligne directe traverse C4.1 : detour necessaire (HYPOTHESE : GND aussi relie par les zones).
  - Toutes les chaines reprises ont un ratio libre <= 1,085 (critere 1,3). Les boucles J7/J8 autour des embases sont necessaires sur B.Cu (plus court chemin libre 49,2 et 36,3 mm).
- Coude a 90 deg restant (1) : DIR B.Cu en [157.6, 87.044] : a 0,5 mm au-dessus de U3.3 (pas 0,8 mm) : un chanfrein a 45 deg passerait a 0,113 mm de U3.2 (< 0,24) ; le via 81807eb8 impose l'horizontale y = 87,044.

## 6. Segments courts (< 0,5 mm) restants, tous justifies

Classes : {'bout': 14, 'dans_pastille': 6, 'entre_coudes': 3}.

- GND F.Cu 0.216 mm [143.4, 95.4]-[143.247, 95.247] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- GND B.Cu 0.276 mm [132.7, 110.82375]-[132.7, 111.1] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- GND B.Cu 0.354 mm [131.1, 105.7]-[131.35, 105.95] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- RS485_A B.Cu 0.283 mm [147.0, 99.9]-[147.2, 99.7] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- VDD B.Cu 0.424 mm [158.6, 83.6]-[158.3, 83.3] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- VDD B.Cu 0.100 mm [158.3, 83.3]-[158.3, 83.2] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- Net-(J7-Pin_1) F.Cu 0.050 mm [131.3, 104.2]-[131.25, 104.2] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- Net-(J7-Pin_1) B.Cu 0.495 mm [129.1, 106.35]-[128.75, 106.7] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- DB1 B.Cu 0.283 mm [166.8, 93.2]-[167.0, 93.0] : 2e segment depuis une pastille fine du TQFP U3 (pas 0,8 mm) : exception de la regle, >= 0,2 mm
- AUX3 F.Cu 0.100 mm [148.3, 99.8]-[148.4, 99.8] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- AUX3 B.Cu 0.200 mm [148.3, 99.6]-[148.3, 99.8] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- DIR B.Cu 0.443 mm [153.118, 87.044]-[152.805, 87.357] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- RX1 B.Cu 0.129 mm [151.028571, 90.5]-[150.9, 90.5] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- AUX1 B.Cu 0.283 mm [163.2, 87.2]-[163.4, 87.0] : 2e segment depuis une pastille fine du TQFP U3 (pas 0,8 mm) : exception de la regle, >= 0,2 mm
- AUX4 F.Cu 0.283 mm [160.7, 85.1]-[160.9, 85.3] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm
- THR B.Cu 0.283 mm [153.0, 97.4]-[153.2, 97.2] : 2e segment depuis une pastille fine du TQFP U3 (pas 0,8 mm) : exception de la regle, >= 0,2 mm
- STR F.Cu 0.150 mm [149.5, 108.2]-[149.5, 108.05] : segment terminal (pastille ou via a un bout, pas entre 2 coudes) ; pour un via : sous son cuivre de 0,35 mm de rayon s il fait <= 0,35 mm

## 7. Borniers et connecteurs

- **J10** (bornier a vis) : entree batterie 48 V (schema : J10 : 2 = +48 V batterie, 1 = GND_BAT ; F3 T6,3 A, D2 anti-inversion, D3 TVS 58 V). Bornes : 1 (gauche, pastille carree) = GND_BAT = 0V batterie (-); 2 (droite) = +48V_IN = +48 V batterie (+). Avant : '0V' et '+48V' (1,2/0,18) DANS le contour du corps (caches une fois le bornier monte) ; aucun titre. Apres : titre 'BATTERIE 48 V' (1,2/0,2) et la polarite '[ 0V | +48V ]' (1,2/0,2, meme disposition que les 2 vis) a droite du bornier, hors du corps, lisibles apres montage ; 0V/+48V d'origine gardes dans le corps (aide au montage).
- **J2-J8** (connecteur) : embases du recepteur Spektrum enfiche (BATT/PROG alim 5 V, STR volant, THR accel., AUX1 phares, AUX2 avant/arriere, AUX3 aileron, AUX4 arret d urgence).  Apres : inchange : libelles AUX4..BATT/PROG existants (sous le recepteur une fois monte, ce qui est normal pour un recepteur enfiche) ; fonctions proposees a Nathanael (question).
- **J9** (connecteur) : RJ12 bus RS-485 + VBUS 12 V (1/6 VBUS, 2/5 GND, 3 A, 4 B).  Apres : inchange ('BUS RS-485', A, B, GND).
- **J1** (connecteur) : RJ12 ICSP du PIC.  Apres : 'ICSP' deplace de 2,3 mm vers J1 (hors du disque de tete de vis).

## 8. Serigraphie

- 'ICSP' (3459bde8) : (119,5 ; 70,4) -> (121,8 ; 70,4) : 1,9 mm du disque de tete de vis M3 (0,5 avant), plus pres de J1.
- TP6 : la 2e etiquette '48V' (serigraphie ${VALUE}, decalee en S1) est masquee ; l etiquette cuivre '48V' reste (une seule etiquette, comme TP1-TP5, TP7, TP8). La remettre sur l etiquette cuivre donnait silk_overlap 0,115 mm avec le contour de U5 (essai iter8).
- TP3 : etiquette 'VDD' sortie du disque de tete de vis (TP3 descendu de 0,25 mm, section 4).
- J10 : titre et polarite (section 7).
- 'BACNAT - 27.11.2026' et '001_Contrôleur_PWM V1' (cuivre + serigraphie) : non deplaces (consigne) ; le '1' de 'V1' est dans le disque de tete de vis du trou M3 haut-droit (184 ; 75) : SIGNALE a Nathanael
- 2e '*' de U2, 15 traits d empreintes (001-C04), logo U4 : A LA MAIN (inchange, hors routage)

## 9. Points de test

- Retires : aucun. Deplaces : TP3 VDD (122,25 ; 79,25) -> (122,25 ; 79,5) : etiquette VDD hors du disque de tete de vis M3 ; liaisons refaites (lot M5). Liaisons : {'TP1': 'zone GND', 'TP2': 'zone GND', 'TP3': '0,35 + 4,0 (via) et 3,96 (J1.2)', 'TP4': '1,27 et 4,53', 'TP5': '2,4', 'TP6': 'sur la piste +48V (D-001-04)', 'TP7': '3,1', 'TP8': '3,5'}. aucun TP optionnel relie par > 5 mm ou par un detour : aucun retrait, schema inchange

## 10. Simulation chiffree (COPIE `simulation\final\001_Controlleur_PWM\`, remplissage regenere sur la copie)

- angles_pistes.py : **0 hors 45 deg, 0 coude aigu, 0 coude hors 45 deg** ; 17 segments < 0,3 mm (section 6).
- drc_copie.py (regles du projet, canari OUI, refill, parite) : **0 erreur, 0 non connecte, parite 0**, {'lib_footprint_issues': {'warning': 14}, 'lib_footprint_mismatch': {'warning': 1}, 'silk_over_copper': {'warning': 16}} ; ERC {'footprint_link_issues': {'warning': 14}, 'lib_symbol_issues': {'warning': 13}, 'lib_symbol_mismatch': {'warning': 1}}, 0 erreur. **Liste identique a la copie de depart** (0 en plus, 0 en moins). 14 lib_footprint_issues + 27 avertissements ERC de bibliotheque = artefacts de la copie hors projet (memes 31 DRC / 28 ERC dans la copie de depart identique au projet) ; dans le projet : 17 DRC = 16 silk_over_copper + 1 lib_footprint_mismatch (correction.md, FINITION)
- audit_JLC.kicad_dru : {'courtyards_overlap': {'error': 6}, 'lib_footprint_issues': {'warning': 14}, 'lib_footprint_mismatch': {'warning': 1}, 'silk_overlap': {'warning': 42}, 'silk_over_copper': {'warning': 16}} ; 6 courtyards_overlap = D-001-08, 42 silk_overlap = D-001-09, 0 cuivre / percage.
- netcompare : **0** difference ; pcbcheck : 24 violations (= avant) ; pcbcheck_derog : {'violations': 24, 'couvertes': 24, 'non_couvertes': 0, 'anomalies': 0, 'code': 0}.
- Le plan MCP rejoue sur la copie simulee : `001_prep_verif_lot.py --tout` = 659 verifications OK, 2 "ECHEC" attendus (les 2 vias deplaces gardent leur uuid dans la simulation ; le MCP leur donnera un nouvel uuid).

## 11. Plan d appels MCP (dans `PLAN_ROUTAGE_V2.json`, format de PLAN_MCP.json, lu par `001_prep_verif_lot.py`)

**46 lots, 675 appels** : {'get_backend_state': 3, 'open_project': 1, 'set_design_rules': 1, 'get_design_rules': 1, 'delete_trace': 381, 'route_trace': 277, 'move_component': 1, 'add_via': 2, 'update_graphic': 1, 'move_footprint_text': 1, 'add_board_text': 2, 'refill_zones': 1, 'save_board': 1, 'is_dirty': 1, 'close_project': 1}. Lots paralleles de 20 appels au plus ; une chaine n est jamais coupee entre 2 lots ; ordre : doublons, lots manuels (M6 avant M5), vias, chaines, serigraphie, fin. Schema : **aucun appel** (inchange).

| lot | appels | contenu |
|---|---|---|
| RV2-00 | 5 | Ouverture et taille de via de session (sequence) |
| RV2-01 | 11 | Segments en double exact (meme net, couche, largeur, extremites) : 11 supprimes, l autre exemplaire garde |
| RV2-M6 | 12 | M6 boucles J7 J8 abaissees de 0,25 mm |
| RV2-M1 | 13 | M1 GND U1.8-U1.10 vers R14.2 |
| RV2-M2 | 10 | M2 THR R17.2 |
| RV2-M3 | 20 | M3 Net-(J6-Pin_1) R12.1 |
| RV2-M4 | 5 | M4 RS485_A cran 0,1 mm |
| RV2-M5 | 13 | M5 VDD TP3 et J1.2 |
| RV2-M7 | 3 | M7 OSC1 arrivee sur Y1.1 (quartz) |
| RV2-V1 | 9 | Via AUX4 7d5c12fd deplace sur l axe de ses pistes + ses chaines |
| RV2-V2 | 8 | Via GND 830205f0 deplace sur l axe de ses pistes + ses chaines |
| RV2-C01 | 18 | 3 chaines : B.Cu +12V, B.Cu +12V_LOC, B.Cu +48V |
| RV2-C02 | 20 | 4 chaines : B.Cu +48V, B.Cu +48V_F, B.Cu +48V_IN, B.Cu AUX1 |
| RV2-C03 | 20 | 5 chaines : B.Cu AUX1, B.Cu AUX2, B.Cu AUX3 |
| RV2-C04 | 14 | 4 chaines : B.Cu AUX3, B.Cu AUX4, B.Cu DB1 |
| RV2-C05 | 18 | 4 chaines : B.Cu DIR |
| RV2-C06 | 19 | 6 chaines : B.Cu GND |
| RV2-C07 | 19 | 7 chaines : B.Cu GND |
| RV2-C08 | 18 | 8 chaines : B.Cu GND |
| RV2-C09 | 19 | 6 chaines : B.Cu GND |
| RV2-C10 | 17 | 4 chaines : B.Cu GND, B.Cu GND_BAT |
| RV2-C11 | 18 | 5 chaines : B.Cu Net-(D1-A), B.Cu Net-(J3-Pin_1), B.Cu Net-(J4-Pin_1) |
| RV2-C12 | 19 | 4 chaines : B.Cu Net-(J4-Pin_1), B.Cu Net-(J5-Pin_1), B.Cu Net-(J7-Pin_1) |
| RV2-C13 | 19 | 5 chaines : B.Cu Net-(J7-Pin_1), B.Cu Net-(J8-Pin_1) |
| RV2-C14 | 13 | 2 chaines : B.Cu Net-(U1-Y0), B.Cu Net-(U1-Y1) |
| RV2-C15 | 10 | 1 chaines : B.Cu Net-(U1-Y2) |
| RV2-C16 | 15 | 2 chaines : B.Cu Net-(U1-Y3), B.Cu Net-(U1-Y4) |
| RV2-C17 | 15 | 2 chaines : B.Cu Net-(U1-Y5), B.Cu OSC1 |
| RV2-C18 | 17 | 3 chaines : B.Cu OSC2, B.Cu RESET |
| RV2-C19 | 18 | 5 chaines : B.Cu RESET, B.Cu RS485_A |
| RV2-C20 | 17 | 4 chaines : B.Cu RS485_A, B.Cu RS485_B |
| RV2-C21 | 19 | 5 chaines : B.Cu RS485_B |
| RV2-C22 | 17 | 4 chaines : B.Cu RX1, B.Cu STR |
| RV2-C23 | 20 | 5 chaines : B.Cu STR, B.Cu VDD |
| RV2-C24 | 19 | 5 chaines : B.Cu VDD |
| RV2-C25 | 13 | 2 chaines : B.Cu VDD |
| RV2-C26 | 16 | 3 chaines : B.Cu VDD |
| RV2-C27 | 20 | 4 chaines : B.Cu VDD, B.Cu {slash}MCLR |
| RV2-C28 | 18 | 4 chaines : F.Cu +12V, F.Cu +48V, F.Cu AUX3, F.Cu DIR |
| RV2-C29 | 13 | 3 chaines : F.Cu GND, F.Cu GND_BAT, F.Cu Net-(J4-Pin_1) |
| RV2-C30 | 19 | 3 chaines : F.Cu Net-(J5-Pin_1), F.Cu Net-(J7-Pin_1), F.Cu RS485_B |
| RV2-C31 | 18 | 6 chaines : F.Cu RS485_B, F.Cu RX1, F.Cu STR, F.Cu VBUS |
| RV2-C32 | 15 | 3 chaines : F.Cu VBUS, F.Cu VDD |
| RV2-C33 | 7 | 1 chaines : F.Cu VDD |
| RV2-S1 | 4 | Serigraphie : bornier J10, ICSP, 2e etiquette 48V de TP6 |
| RV2-F | 5 | Fin (sequence) |

Controle apres chaque lot : `python COORD\scripts\001_prep_verif_lot.py --plan COORD\001\routage_v2\PLAN_ROUTAGE_V2.json --pcb <PCB du projet> --lot <id>` (0 ECHEC ; pour RV2-V1/V2 le via doit etre absent a l ancienne position et present a la nouvelle, 0,7/0,3) ; `diff_pcb.py --types segment,via` ; `angles_pistes.py` (les defauts ne font que baisser). Fin : refill_zones, save_board, close_project ; puis FINITION (Board Setup `pro_board_setup.py --essai`, gouttes / remplissage par l exception b sur copie) ; resultat attendu = simulation (0 / 0 / 0, DRC identique, netcompare 0, derog code 0).

## 12. Risques et HYPOTHESES

- NON VERIFIE : nom de net pour route_trace de /MCLR : le fichier ecrit '{slash}MCLR', le plan passe '/MCLR' (nom interne KiCad) : lire get_nets_list avant le lot RV2-C27 ; si refus, essayer '{slash}MCLR'.
- NON VERIFIE : move_footprint_text(TP6, field 'value', visible false) doit masquer le texte F.SilkS '${VALUE}' (en S1 le champ 'value' a vise ce texte pour TP6) ; si la reponse vise la propriete Value (F.Fab) : rien a faire de plus par MCP, A LA MAIN (masquer le texte F.SilkS de TP6).
- add_via : taille de session (0,6 par defaut) -> set_design_rules(viaDiameter 0.7, viaDrill 0.3) au lot RV2-00, lire size/drill dans chaque reponse, sinon modify_trace(width 0.7). Les 2 vias recrees sont (free yes) sans gouttes, comme les 22 vias reposes le 16.12 (la carte n a aucune goutte).
- Les vias deplaces recoivent un nouvel uuid (delete + add) ; aucune derogation ne les vise (D-001-05/06 = vias 4b56235b et 1f54d28a, non touches). Les 9 segments de D-001-10 et la moitie basse +48V de D-001-04 ne sont pas touches (uuid gardes, controle pcbcheck_derog code 0).
- Ordre des lots a respecter (M6 avant M5 : TP3 ne descend qu apres l abaissement des boucles J7/J8 ; lots manuels et vias avant les chaines : le routeur a calcule les chaines avec ces lots deja appliques). Entre deux lots, la carte reste connectee (chaque lot remplace des chaines entieres).
- Coordonnees a 1e-6 mm (ex. 151.028571) : le MCP arrondit au nm (constate le 16.12, 1 nm) ; verif a 0,0005 mm.
- Etiquette VDD de TP3 : marge au disque de tete de vis estimee a 0,11 mm (boite de texte approchee) ; plus de marge = descendre TP3 et les boucles J7/J8 davantage.
- Largeur des textes de J10 estimee (police KiCad) ; le DRC de la simulation (0 silk_overlap, 0 silk_over_copper nouveau) fait foi.
- 675 appels MCP (S2 du 16.12 : 611) ; .mcp-backups grandit ; sauvegarde de serie avant le lot RV2-00 obligatoire.
- INCIDENT (FAIT, 17.12 07:55:58) : une erreur de variable PowerShell (noms insensibles a la casse) a copie les 5 dossiers lib_* du projet a la racine de CE ; detecte aussitot, contenu verifie identique aux sources (SHA-256), deplace dans la copie de simulation COORD\001\routage_v2\simulation\depart\001_Controlleur_PWM\ ; la liste de CE est revenue a l identique ; aucun fichier du projet touche (SHA du PCB D2C81214 inchange).

### Questions pour Nathanael

- J10 : libelles 'BATTERIE 48 V' et '[ 0V | +48V ]' a droite du bornier : formulation OK ?
- J2-J8 (recepteur) : ajouter la fonction de chaque canal (STR volant, THR accel., AUX1 phares, AUX2 av/ar, AUX3 aileron, AUX4 arret d urgence) ? Les libelles actuels sont sous le recepteur une fois monte.
- Le '1' de 'V1' (texte 001_Contrôleur_PWM V1, non deplace sur consigne) est dans le disque de tete de vis M3 haut-droit : le deplacer ?

## 13. Images (regardees)

- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\apres\001_rv2_3D_dessous.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\apres\001_rv2_3D_dessus.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\apres\001_rv2_vue_PCB_dessous.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\apres\001_rv2_vue_PCB_dessus.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B1_U1_R9-R14.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B2_U2.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B3_U3haut.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B4_U3gauche.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B5_U3droite_quartz.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B6_J9.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B7_J1_TP3_boucles.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\BCu_B8_puissance.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\FCu_F1_haut.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\FCu_F2_bas.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\FCu_F3_TP3_J1.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\FCu_F4_AUX4_RS485A.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\SilkF_S1_J10_bornier.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\SilkF_S2_TP3_ICSP.png`
- `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\images\avant_apres\SilkF_S3_TP6.png`

## 14. Fichiers et scripts

- Entrees du plan : `manuel_lots.json`, `vias_deplaces.json`, `empreintes_deplacees.json`, `serigraphie.json`, `inventaire\essai15.json` (plan de chaines du routeur, journal `essai15.txt`).
- Copie simulee : `simulation\final\001_Controlleur_PWM\` (+ `drc\`, `drc_jlc\`, `netcompare.json`, `pcbcheck.json`, `derog.json`, `angles.json`, `controle.json`, `detours_libre.json`, `chaines_final.*`) ; iterations `simulation\iter1..iter11\` gardees.
- Scripts (COORD\scripts\, py_compile + pyflakes 0, executes) : 001_rv2_lib.py, 001_rv2_inventaire.py, 001_rv2_routeur.py, 001_rv2_applique.py, 001_rv2_zoom.py, 001_rv2_avant_apres.py, 001_rv2_controle.py, 001_rv2_voisins.py, 001_rv2_libre.py, 001_rv2_plan.py, 001_rv2_rapport.py, 001_rv2_md.py.
