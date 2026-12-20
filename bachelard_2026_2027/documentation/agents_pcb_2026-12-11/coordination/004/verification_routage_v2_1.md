# Carte 004 : vérification indépendante n° 1 du routage V2 (17.12.2026)

Vérificateur : agent Sonnet (effort high), sans MCP, lecture seule. Les copies de travail et toutes les sorties sont dans `COORD\004\routage_v2\verif_1\` (`projet\` = copie du projet, `out\`, `photos\`, `photos\zoom\`, `refill\`, `essai_quartz\`). Aucun fichier du projet n'a été écrit.

Fichier contrôlé : `004_Contrôleur_Direction.kicad_pcb`, SHA-256 `2F9193359CB69268EE59EFC2952FF63C04C341803D34FAC4A3446EBDFC7C7384` (identique au début, à la fin et à la copie). Schéma `4731296E…4ABA` et `.kicad_pro` `F9F60A16…F30B` identiques à la sauvegarde `_sauvegarde_2026-12-16_avant_routage_v2`. 0 `.lck` dans le dossier de la carte 004. Un `.lck` traîne dans `COORD\004\routage_v2\simulation\r3_lots\L1\projet\` (reste de simulation, hors projet, sans effet).

Scripts nouveaux (`COORD\scripts\`, py_compile 0, pyflakes 0, exécutés) : `004_verifrv2_lib.py`, `_textes.py`, `_gouttes.py`, `_fill.py`, `_geo.py`, `_detours.py`, `_c90.py`.

## Verdict : critères remplis (8 sur 8), avec 6 écarts mineurs non bloquants listés en fin de document

## Critère 1 : angles et coudes (OK)

FAITS (`angles_pistes.py`, puis ma propre analyse `004_verifrv2_geo.py`) :
- 234 segments, **0 hors 45 deg, 0 coude aigu, 0 coude hors 45 deg**, 9 segments < 0,3 mm. Origine du 16.12 : 234 / 0 / 2 aigus / 0 / 13.
- Avec `--tol 0.01` (au lieu de 0,5 deg) : même résultat. Mon calcul indépendant : écart angulaire maximal 2,0e-5 deg ; aucun segment avec écart latéral > 0,1 µm.
- Coudes (extrémités communes, même net et même couche) : 107 virages de 45 deg, 13 alignements, **2 coudes à 90 deg**. Ces 2 coudes (VDD `16f3552c`/`f4a27ce8` en (116,8 ; 68,4) et BUS_12V `a9d3d182`/`ff499da3` en (156,6 ; 72,9)) sont **d'origine** (uuid présents dans la sauvegarde générale) et ne sont pas touchés par le V2 (routage d'origine propre, à ne pas toucher).
- Segments < 0,5 mm : 16, **tous d'origine** (les 16 uuid sont dans la sauvegarde générale ; aucun segment créé par le V2 n'est < 0,5 mm ; le plus court des nouveaux : 0,635 mm, dans la pastille J9.4). Classes : 5 dans une pastille, 6 arrivées sur pastille, 2 arrivées sur via GND, 3 entre deux coudes (`d2c3b694` LED_ALARM 0,42 près de la pastille fine U3.5, `5f0133da` VDD 0,42 sous U3, `20dc8720` DB0 0,40 sous J1, couvert par D-004-04). Cohérent avec `revision_3\courts_r3_it4.json`.

## Critère 2 : détours (OK, une valeur limite justifiée)

Méthode : (a) mon graphe cuivre (`004_verifrv2_detours.py`, longueur centre à centre contre distance octilinéaire sans obstacle, borne très basse) sur tous les nets hors GND ; (b) `004_rv3_libre.py` (plus court chemin octilinéaire avec obstacles, A* sur grille) relancé sur le fichier final pour les nets repris A, B, OSC1, DIR (pas 0,05).

| Tronçon | Routé (final) | Avant V2 | Libre avec obstacles | Rapport | Verdict |
|---|---|---|---|---|---|
| A J11.3 -> TP4.1 | 7,94 | 18,00 | 7,99 | 0,994 | OK |
| A R5.2 -> TP4.1 | 2,50 | | 2,50 | 1,000 | OK |
| A J9.3 -> U2.6 | 9,87 | 14,18 | 10,72 (coût via 1 mm) | 0,92 | OK |
| A J11.3 -> U2.6 | 20,35 | | 21,47 | 0,95 | OK |
| B J9.4 -> U2.7 | 13,18 | 17,05 | 12,92 | 1,020 | OK |
| OSC1 Y1.1 -> C1.1 | 10,00 (mon graphe : 9,82) | 13,22 | 9,21 | 1,086 | OK |
| DIR R8.1 -> U2.2 | 22,88 | 22,27 | 18,7 à 20,7 avec 2 vias (égal au routé) ; 17,33 si 4 vias gratuits | 1,22 à 1,10 ; 1,32 borne théorique | OK, voir écart 4 |
| TX1 U3.44 -> U2.4 | 32,62 | 32,61 | non relancé (trop long) | 1,115 (plan) | d'origine, inchangé à 0,01 mm |
| LED_PEND U3.4 -> R13.1 | 30,53 | 30,53 | non relancé | 1,010 (plan) | d'origine, inchangé |
| PEND+ J4.2 -> U3.9 | 76,72 | 76,76 | | | inchangé |

Le quartz mérite une vérification de plus, car 9,8 mm contre 4,3 mm en ligne droite a l'air d'un détour. **Preuve du blocage** : une piste VDD F.Cu (y = 90,1, de x 126,1 à 131,7, `ab71f70f`) barre le chemin direct entre Y1.1 et C1.1 ; il faut passer par la B.Cu. J'ai testé sur copie (`essai_quartz\`) un via raccourci en (128,263 ; 91,15) : le DRC rend 2 `clearance` et 1 `hole_clearance` (3 erreurs). Le détour d'OSC1 est donc nécessaire, et plus court que l'avant (13,22 -> 10,00).

Parallélisme : sur B.Cu, A et B cheminent en diagonales parallèles (vérifié sur `zB_AB_U2.png`), le net B a une verticale x 149,6 ; les diagonales de PEND+ (y 72,5, 45 deg vers (123,05 ; 75,25)) et DIR (y 82,3, 45 deg) sont régulières.

## Critère 3 : netcompare, ERC, DRC, JLC, pcbcheck (OK)

- `netcompare.py --strict` : **0 différence** (52 composants / 52 empreintes / 165 pastilles / 58 nets).
- `drc_copie.py` (dru du projet, refill, parité, **canari OUI 44/44**) : **0 erreur, 0 non connecté, parité 0**, 29 avertissements (9 `silk_over_copper` de F1/F2/D2, règle U08, 0,090 à 0,094 mm, empreintes de bibliothèque ; 20 `silk_overlap` entre contours de LED à 0,010 mm). `004_drc_compare` contre le DRC d'avant V2 : 0 seulement avant, 0 seulement après (les 8 `lib_footprint_issues` de la base viennent d'un DRC lancé sans les tables de bibliothèques, pas du PCB).
- ERC : 0 erreur, 5 avertissements (3 `lib_symbol_mismatch`, 1 `multiple_net_names`, 1 `no_connect_connected`), inchangés.
- `audit_JLC.kicad_dru` (canari 44/44) : **0 erreur cuivre / perçage**, mêmes 29 avertissements de sérigraphie.
- `pcbcheck.py --card 004` : 15 violations ; `pcbcheck_derog.py` : **15 couvertes, 0 non couverte, code 0** ; D-004-04 5/5, D-004-06 5/5.
- Mesures `pcbcheck` : vias 44 en 0,7/0,3 ; R06 minimum **1,003 mm** ; anneau min 0,2 ; PTH min 0,76 ; largeurs {0,4 : 5 ; 0,508 : 181 ; 1,27 : 48}.
- Remplissage et gouttes : `kicad-cli pcb drc --refill-zones --save-board` sur copie (`refill\`) redonne **exactement le même fichier** (SHA identique) : remplissage et gouttes à jour (162 blocs `filled_polygon`, hash identique).

## Critère 4 : corrections du 16.12 conservées (OK)

`diff_pcb` entre la sauvegarde `_avant_routage_v2` et le projet : seulement les chaînes du plan (segments +40 -49, vias +11 -13), TP3 déplacée, 3 textes déplacés, 7 textes et 5 polygones ajoutés, gouttes. Aucune zone, aucun pad, aucune empreinte autre que TP3, aucun réglage modifié. `diff_sch` : 0 différence (même SHA). Contre la sauvegarde générale, le delta est celui du 16.12 (JP2, TP1-5, vias, textes, arrondis).

| Correction du 16.12 | Preuve |
|---|---|
| R06 >= 1,0 mm | pcbcheck : 0 via < 1,00 mm d'une pastille d'un autre net, minimum 1,003 |
| Largeurs 0,508 / 0,381 / 1,27, dérogations | histogramme ci-dessus ; tous les segments retirés et créés ont la même largeur (diff) ; D-004-04/05 couvertes |
| Vias 0,7/0,3 | 44/44 |
| TP requis | 5 TP : GND, VDD, 12V (BUS_12V_F), A, B ; liaisons : TP3 4,0 mm, TP5 3,3 mm, TP4 2,5 mm (F.Cu depuis R5.2) + 7,94 mm (B.Cu depuis J11.3) |
| JP2 / TERM_B | JP2 {1 : /TERM_B ; 2 : B} |
| Textes d'identification | « 004_Contrôleur_Direction V1 » et « BACNAT - 16.12.2026 » en B.Cu + B.SilkS miroir, jumeaux à 0,0 mm |
| Easter eggs | « 1 pas = 0,36° », « JP2 = fin de bus », « Tout droit ! » présents |
| Coins arrondis concentriques | 4 `gr_arc` Edge.Cuts R 5,000, centres (105/195 ; 65/109) = trous M3, écart 0,0000 mm ; trait 0,15 |
| Board Setup | `pro_board_setup.py --essai` : « Rien à changer » |
| Gouttes | 150 gouttes (156 avant) ; vias sans goutte : 14 (15 avant V2, des vias `free yes` du MCP) : pas de régression |
| Dérogations | `derogations.json` inchangé |

## Critère 5 : borniers (OK, avec réserves de formulation)

Pastilles lues dans le PCB, fonctions lues dans le schéma (export SVG, `crop_J2J3J4.png`, `crop_J10.png`) :

| Bornier | Borne (pastille) | Net / schéma | Libellé PCB | Position |
|---|---|---|---|---|
| J4 (schéma : « Entrée Données ») | 1 carré (193,9 ; 77,5) | ALARM + | ALM+ | texte y 77,5 : en face |
| J4 | 2 rond (193,9 ; 72,42) | PEND + | PEND+ | y 72,42 : en face |
| J3 (schéma : « Gestion Moteur ») | 1 carré (193,9 ; 89,5) | PULSE - | PUL- | y 89,5 |
| J3 | 2 rond (193,9 ; 84,42) | DIRECTION | DIR- | y 84,42 |
| J2 (schéma : « ALIM », +5V et GND) | 1 carré (193,9 ; 101,5) | VDD (+5V) | +5V | y 101,5 |
| J2 | 2 rond (193,9 ; 96,42) | GND | GND | y 96,42 |
| J10 (schéma : note « 5V alim : pin 8 weidmuller… GND : pin1… ») | 1 carré (114 ; 107,9) | GND | GND (vertical, x 113,9) | au-dessus de la pastille |
| J10 | 2 rond (119,08 ; 107,9) | 5V EXT (vers F1) | 5V EXT (vertical, x 118,8) | au-dessus de la pastille |

- Titres : DRIVER CL86T, RETOURS (J4), COMMANDE (J3), SORTIE 5V (J2), ENTREE 5V EXT + DU WEIDMULLER KART + PIN1=GND PIN8=+5V (J10). Les libellés de borne sont exacts (net par net). Les titres sont des reformulations des textes du schéma (« Entrée Données » -> RETOURS, « Gestion Moteur » -> COMMANDE, « ALIM » -> SORTIE 5V) : cohérentes, pas des citations.
- Lisibilité : tailles lues dans le fichier : borniers 1,5/0,3 (cuivre + sérigraphie, existants), titres 1,1 à 1,2/0,2, textes J10 1,0/0,15 à 1,0/0,2. `pcbcheck` : sérigraphie h min 1,0, trait min 0,15. Regardé sur `zF_BORNIERS.png`, `zF_J10.png` et le rendu 3D : tout se lit, hors du corps des borniers (texte x <= 188,25 contre corps à partir de 188,6 ; titre DRIVER CL86T au-dessus du corps de J4, y <= 68,3 contre 69,8) et hors des pastilles (0 nouveau `silk_over_copper`, 0 nouveau `silk_overlap`).
- Non fait, volontaire : lot L11 (où brancher +5V et GND sur le CL86T, hypothèse anode commune). Voir écart 1.

## Critère 6 : sérigraphie (OK)

- Aucun texte sur une pastille ni collé : DRC (règle U08 0,15 mm pastille, `min_silk_clearance` 0,15) : 29 avertissements, tous d'avant ; aucun ne concerne un texte ou un polygone du V2. Écarts d'encre mesurés sur `zF_J10.png` : Tout droit ! / ENTREE 5V EXT environ 1 mm ; ENTREE / DU WEIDMULLER et DU / PIN1 environ 0,4 mm (non collés).
- Têtes de vis M3 (disque Ø 7 mm = rayon 3,5 autour de (105/195 ; 65/109)) : aucun texte F.SilkS dans un disque ; DRIVER CL86T à 5,5 mm du trou (195 ; 65) ; en B, « 004_Contrôleur_Direction V1 » (boîte rendue x 158,85 à 190,75, y 105,45 à 107,5) à 4,5 mm du trou (195 ; 109) et BACNAT à plus de 6 mm. (Une boîte estimée à 1,0 x h par caractère les placerait dans le disque : c'est une surestimation, le rendu est la mesure.) Les textes BACNAT/V1 de 001 et 002 ne concernent pas cette carte.
- Peigne : 5 polygones aux positions du plan (barre x 178,65 à 178,75 ; traits y 69,0 / 79,95 / 91,65 / 104,0), mesurés dans le fichier.

## Critère 7 : fichier contrôlé = fichier enregistré (OK)

SHA du projet = SHA de ma copie = SHA du rapport d'exécution (`2F919335…C7384`) ; CRLF partout (938 365 octets, 0 LF seul) ; 0 `.lck` ; remplissage idempotent (voir critère 3).

## Critère 8 : visuel (OK)

Vues regardées : `photos\v1_vue_PCB_dessus.png`, `v1_vue_PCB_dessous.png`, `v1_3D_dessus.png` ; zooms F.Cu et B.Cu (`photos\zoom\zF_*.png`, `zB_*.png`) : QUARTZ, AB_U2, GAUCHE_HAUT, TX1, TP3, TP45, BORNIERS, J10, MID, DIRGND. Tous les segments touchés sont à 0/45/90/135 deg, sans zigzag ni arrivée de travers ; les diagonales A/B et PEND+/DIR sont parallèles et régulières ; l'arrivée du quartz sur C1.1 est dans l'axe ; les liaisons de TP3 (verticale) et TP4 (diagonale B.Cu) sont courtes et nettes. Les labels de borniers se lisent en 3D.

## Écarts mineurs (non bloquants)

1. **J2 : « quoi brancher » incomplet.** Le libellé dit +5V / GND mais pas à quelles bornes du CL86T (lot L11 en attente de la réponse de Nathanaël sur l'anode commune).
2. **Étiquette « B » de TP5 non déplacée** (limite du MCP, A_FAIRE_A_LA_MAIN). Mesure : « B » est à 2,25 mm du bord de TP5 mais à 0,7 mm au-dessus du bord de TP4 (A) ; le « A » de TP4 est à sa droite, donc on lit correctement, mais « B » est ambigu au coup d'oeil.
3. **« 12V » (TP3) à environ 0,45 mm de la barre du peigne** (x 178,65) : tendu mais pas collé.
4. **DIR R8.1 -> U2.2 : 1,32 contre la borne théorique** avec 4 vias gratuits ; 1,22 à 1,10 avec 2 vias (égal au routé, sans via neuf). Retenu OK ; l'avant était au même niveau (22,27 mm).
5. **Barre basse du bloc SORTIE 5V** posée sur la piste +5V (sérigraphie sur piste vernie : sans conséquence de fabrication).
6. **Quartz** : asymétrie OSC1 / OSC2 passée de 2,9 à environ 5,2 mm (l'exécution l'a signalée ; question 5 du plan à Nathanaël) ; le raccourcissement est impossible (voir critère 2).

Autres points ouverts du plan, inchangés : terminaison R5 en bout de bus (hypothèse à valider), titre « Tout droit ! » à garder ou éloigner, Gerbers / implantation / BOM du 16.12 périmés.
