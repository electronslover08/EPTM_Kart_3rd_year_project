# Carte 003 — plan de routage v2 (« routage esthétique »), 17.12.2026

Agent plan, **sans MCP**. Aucun fichier du projet n'a été modifié. Le PCB du projet a gardé le SHA-256 `B8BC585E…66EA` du début à la fin, contrôlé 5 fois (`copie_lecture`, simulation, zooms, photos). Tout le travail est dans `COORD\003\routage_v2\`.

- Plan d'appels MCP : `PLAN_MCP_V2.json`.
- Synthèse complète : `PLAN_ROUTAGE_V2.json`, qui contient aussi le plan MCP.
- Copie simulée : `simulation\projet\003_Contrôleur_Phares_Aileron_Urgence.kicad_pcb`, SHA `860CA133…EEF9`.

## 0. Reprise après la coupure

- Fichiers partiels trouvés : `angles_avant_actuel.json` et `angles_avant_origine.json`, du 16.12 à 23:04. Ils ont été recalculés (`*_v2.json`) et donnent des chiffres identiques.
- Le script partiel `scripts\003_rv2_inventaire.py` a été relu, puis contrôlé : py_compile 0, pyflakes 0, exécution réelle.
- Le PCB du projet n'a pas changé depuis les photos : `B8BC585E`, identique à `ETAT_REPRISE.md`.
- Le PCB d'origine `819A771B…D0EC` est identique au départ S1.

## 1. Inventaire avant (FAITS, `angles_pistes.py`, `003_rv2_inventaire.py`)

| | PCB actuel | PCB d'origine |
|---|---|---|
| segments | 444 | 436 |
| hors 45° | **15 (26,5 mm)** : GND 5, CMD_REL_URGENCE 3, DB1 2, RX1 2, TX1 1, DB0 1, DIR 1 | 0 |
| coudes aigus | **1** (DB1 B.Cu, 81,9° entre pistes, en (123,1 ; 91,2)) | 0 |
| coudes hors 45° | **8** (GND U3.29, RX1, DIR, DB1, DB0, CMD ×2, TX1) | 0 |
| segments < 0,3 mm | 5 | 5 (**les mêmes uuid** : 548a8522, 661c7935, ec5bbf03, f164e607, f42c61a9, tous VDD, routage d'origine) |

- **Origine** : 33 segments nouveaux et 25 retirés depuis l'origine. 14 vias ont été déplacés le 16.12 pour la règle A02 / R06, ce qui donne 31 chaînes touchées (`inventaire_chaines.json`).
- **Les 15 segments hors 45° viennent tous des vias « glissés »** :
  - 4 GND de la rangée Q ;
  - 1 GND sous U3.29 ;
  - 2 vias RX1, DIR, DB1 (tronçon aller-retour, angle aigu), DB0, CMD ×2 et TX1.
- **Liaisons des TP** : celles de TP1 à TP4 (coupes au centre des pistes B, A, BUS_12V_F, VDD) sont droites et sans défaut. La liaison de TP7 mesure **6,1 mm** (> 5 mm).
- **Détours** : les chaînes VDD (ratio 1,247 / 1,238), BUS_12V_F F2→TP3 (1,231) et DB0 J1→via (1,236) suivent le tracé **d'origine**. Seul le TP y est intercalé. Elles ne sont pas touchées (règle « ne pas toucher l'origine propre »).
- **Extrémités VDD c6ce949a/d618a545** (remplacées le 16.12 par 1b51e484/57b65fb0) : elles sont à 45°/90°, donc conformes. Pas de reprise.
- Le quartz (OSC1/OSC2) n'a **aucun** segment hors règle : rien n'y est touché (note du chef de projet, point 2).

## 2. Règles appliquées

- Directions 0/45/90/135° seulement, virages de 45°. Aucun virage à 90° n'est créé (0 dans la simulation).
- Aucun angle aigu. Segment neuf le plus court : 0,50 mm.
- Même couche et même largeur que la piste remplacée (0,508 partout).
- **Aucun via de plus** : 8 vias sont recréés à la place de 8 vias du 16.12.
- R06 ≥ 1,0 : minimum 1,05 mm (pcbcheck).
- Isolations du `.kicad_dru` du projet : U01 0,30, U12 0,25, U13 0,24, U10/U11. Marge minimale des objets neufs : 0,031 mm, sur les segments qui sortent des pastilles du TQFP, égale à l'existant ; DRC 0.
- Rapport de détour de toutes les chaînes touchées : **1,00**.
- **Choix de conception** (pas une règle KiCad) : un via reste à ≥ 0,2 mm de cuivre d'une pastille CMS du même net.
- Outils écrits pour ce travail (py_compile 0, pyflakes 0, exécutés) :
  - `scripts\003_rv2_geo.py` (géométrie) ;
  - `003_rv2_cherche.py` (recherche des positions de vias et des liaisons octilinéaires) ;
  - `003_rv2_tp.py` (position d'un TP) ;
  - `003_rv2_plan.py` (plan et simulation) ;
  - `003_rv2_valide.py` (contrôle des objets neufs) ;
  - `003_rv2_zoom.py` (zoom SVG kicad-cli + pymupdf) ;
  - `003_rv2_simule.ps1` (chaîne complète).

## 3. Chaînes : avant → après (coordonnées en mm, F = F.Cu, B = B.Cu)

| ID | Net | Avant (défaut) | Après | Via |
|---|---|---|---|---|
| C01 | GND Q5.2 | (133,85 ; 118,56)→via (132,951 ; 117,864), 217,9° | horizontale F 1,10 mm vers le via (132,75 ; 118,5625) | 2b6cf912 recréé |
| C02 | GND Q2.2 | idem, 217,9° | horizontale 1,10 mm, via (145,25 ; 118,5625) | 6addc7ed recréé |
| C03 | GND Q6.2 | idem | horizontale 1,10 mm, via (176,75 ; 118,5625) | 8fe205ae recréé |
| C04 | GND Q7.2 | 216,9° | horizontale 1,10 mm, via (188,25 ; 118,5625) (R06 D9.1 1,52) | 360302ea recréé |
| C05 | GND U3.29 | (130,8 ; 98,9)→(130,6 ; 99,4), 111,8° (virage 21,8°) | diagonale 135° de 0,85 mm, via (130,2 ; 99,5) ; R06 U3.28 1,050 | a048cfbe recréé |
| C06 | DB0 B | (123,9 ; 93,6)→(126 ; 92), 322,7° | (122,5 ; 93,6)→(124,4 ; 93,6)→(126 ; 92), 45° | gardés |
| C07 | TX1 | (136,8 ; 88)→(137,2 ; 87,2), 296,6° (virage 63,4°) | F (136,8 ; 88)→via (137,2 ; 87,6) 45° ; B (143,8 ; 87,2)→(137,6 ; 87,2)→via. La sortie de U3.44 reste dans l'axe | 3efa3c88 recréé (R06 U1.4 1,095) |
| C08 | DIR | (132,4 ; 88,9)→(133,9 ; 90,7), 50,2° | F (132,4 ; 86,3)→(132,4 ; 89,2)→(133,9 ; 90,7) | 282c1850 gardé |
| C09 | DB1 | tronçon aller-retour F et B, **angle aigu** | F (124,3 ; 91,2)→(122,95 ; 91,2)→(122,5 ; 90,75) ; B (121,7 ; 92,6)→(122,5 ; 91,8)→(122,5 ; 90,75) | 22a0a3c5 gardé |
| C10 | CMD_REL_URGENCE | F 228,8°, B 136,7° | F (129,2 ; 96,7)→via (128,25 ; 95,75) 45° ; B (130,2 ; 94,3)→(129,7 ; 94,3)→via | eb238ffd recréé |
| C11 | CMD_REL_URGENCE B | (135 ; 95,1)→(133,9 ; 94,3), 216° | (140,8 ; 95,1)→(134,7 ; 95,1)→(133,9 ; 94,3) | 1d07f7b4 gardé |
| C12 | RX1 | F 357,95° et B 181,65° (via glissé de 2,2 mm) | F U3.1 (134 ; 86,3)→(135,1 ; 85,2)→(138,8 ; 85,2) ; B (144,1 ; 85,6)→(139,2 ; 85,6)→via. Une ligne y = 85,6 est impossible : R06 C5.2 / U1.2 et pastilles du haut de U3 | cbe6a119 recréé (R06 C5.2 1,053) |

Justifications :
- **Sortie latérale des 4 pastilles Q.2 (SOT-23)** : vers le haut, R13/R10/R14/R15 .1 violent R06. Vers le bas, Q.3. Sur la diagonale, le via est à moins de 0,2 mm de la pastille. Les 4 vias sont alignés sur y = 118,5625, régulièrement placés.
- Le segment de 0,50 mm (C10, B.Cu) est entre un via et un coude ; il est égal au minimum.

## 4. Points de test

- **TP7 (DAC, PCB_ADC, optionnel)** : la liaison actuelle mesure 6,1 mm.
  - La seule zone possible avec une liaison ≤ 2,4 mm est (144,8 ; 94,0). Elle a été **essayée (tour 1) puis rejetée** : la référence de R8 tombe sur la pastille, l'étiquette « DAC » chevauche la référence de D1, et la zone est encombrée (image `tour_1\images\s1_TP7.png`).
  - **Retenu** : TP7 est déplacé de (144,0 ; 106,0) à **(142,9 ; 106,4)**, rotation 0. La liaison B.Cu droite fait **5,0 mm** jusqu'à fd377000.
  - Marge pastille–VDD : 0,058 mm au-dessus des 0,30 exigés (0,358 réels).
  - **Aucun TP retiré, schéma inchangé.**
- TP1 à TP6 : inchangés. TP1 à TP4 sont posés sur leur piste et TP5/TP6 sont reliés par la zone GND.

## 5. Borniers : fonction et libellés (sources : schéma `Relais.kicad_sch`, `idees.md`, netlist PCB)

| Bornier | Broches (net) | Titre posé (F.SilkS 1,0/0,15, centré, y 138,52) | Libellés des bornes (existants, 1,2/0,18) | Fonction |
|---|---|---|---|---|
| J4 | 1 V_IN, 2 GND_IN | **ALIM PHARES** | + / - | arrivée de l'alimentation des phares (LED). K4/K5 commutent + et - vers J5 (classe Charge_LED, ≤ 48 V) |
| J5 | 1 V_OUT, 2 GND_OUT | **VERS PHARES** | + / - | départ vers les phares |
| J2 | 1 GND, 2 CMD_MES, 3 Net-(J2-Pin_3) | **POT. AILERON** | GND / MES / 5V | potentiomètre manuel de l'aileron (« Commande POT Aileron ») |
| J3 | 1 GND, 2 CTRL_MES, 3 Net-(J2-Pin_3) | **CARTE AILERON** | GND / MES / 5V | vers la carte existante de l'aileron. K2 envoie le pot (manuel) ou le DAC (RC) |
| J6 | 1 IN_IN, 2 OUT_IN | **URG. ENTRÉE** | IN / OUT | boucle d'arrêt d'urgence, côté entrée |
| J7 | 1 IN_OUT, 2 OUT_OUT | **URG. SORTIE** | IN / OUT | boucle d'arrêt d'urgence, côté sortie (K6/K7) |
| J10 | 1 GND, 2 → F1 → LOC_5V | **ALIM 5V EXT.** (117,6 ; 96,0) | 0V / +5V | 5 V local du Weidmüller du contrôleur du kart (broche 8 = 5 V, broche 1 = GND, note du schéma), avec JP1 en 1-2 |

- Les anciens textes « ENTRÉE » / « SORTIE » (6) sont remplacés par ces titres.
- Les références J2 à J7 vont dans la bande libre du corps (y 142,6), pour libérer la ligne de titre. Elles sont lisibles sur la carte nue, cachées après montage.
- Les libellés des bornes sont inchangés.

Questions pour Nathanaël :
- **Q1** : `idees.md` dit « J2.3 / J3.3 reliés à la masse » et « 5 V sur J3.1 ». Le PCB et la netlist disent l'inverse : broche 1 = GND, broche 3 = 5 V, sur un net isolé J2.3–J3.3 qui n'est pas le 5 V de la carte. Les libellés suivent le PCB. Lequel est juste ?
- **Q2** : où est câblé le coup-de-poing, en amont de J6 ou en aval de J7 (audit, Q1) ?
- **Q3** : les abréviations « URG. » / « POT. » conviennent-elles ? Les blocs de 11,2 mm de large n'acceptent qu'environ 12 caractères en 1,0 mm.

## 6. Sérigraphie (défauts de `ETAT_REPRISE.md`)

- **« <- ICSPU3 »** : le texte cdd73f1b passe de (117,884 ; 91,8) à **(116,884 ; 93,0)**. Il est maintenant sur une autre ligne que « U3 » et à 0,4 mm du trait de J1.
- **« D8D9 »** : la référence de D8 passe de (184,15 ; 118,3) à **(182,6 ; 118,3)**, soit 1,9 mm d'écart avec D9.
- Contrôle : DRC 0 silk_overlap et 0 silk_over_copper de plus ; zooms et rendu 3D regardés.

## 7. Simulation (copie, tour 2 retenu ; le tour 1 avait +1 silk_overlap et +1 silk_over_copper dus à TP7 en (144,8 ; 94))

- **angles_pistes** : 447 segments, **0 hors 45°, 0 coude aigu, 0 coude hors 45°**. Les 5 segments < 0,3 mm sont ceux d'origine.
- **Objets neufs** : 26 segments et 8 vias. Marge minimale +0,031 mm ; longueur minimale 0,50 mm ; 17 chaînes de ratio 1,00.
- **drc_copie, règles du projet** : canari OUI 68/68, **0 erreur, 0 non connecté, parité 0**. Il reste 12 avertissements, **liste identique à l'actuel** (`004_drc_compare.py` : 0 seulement après, 0 description changée) : 11 silk_over_copper de bibliothèque (F1 ×4, F2 ×4, D2, U4 ×2 ; Q2 / D-003) et 1 lib_footprint_mismatch C7 (arrondi de 2 µm).
- **audit_JLC** : 12 avertissements (les mêmes), **0 cuivre/perçage**, 0 non connecté. **ERC** : 0 erreur, 11 avertissements (inchangés).
- **netcompare** : **0** (73 / 73 / 252 / 86). **pcbcheck** : 20 violations ; **pcbcheck_derog : 20 couvertes, 0 non couverte, code 0**. R06 min 1,05 ; 139 trous ; pistes {0,381 : 10 ; 0,508 : 268 ; 1,27 : 169}.
- **diff_pcb** actuel → copie après MCP : segment +26 −23, via +8 −8, gr_text +7 −6 ~1, footprint ~8 (7 champs Reference + position de TP7). Rien d'autre.
- **Gouttes et remplissage** : kicad-cli `pcb drc … --refill-zones --save-board` sur la copie, code 0.

## 8. Plan d'appels MCP (`PLAN_MCP_V2.json`, uuid réels du PCB `B8BC585E`)

Préalables (2 appels de lecture) :
- 0 `.lck` ;
- `JETON_MCP.txt` pris ;
- SHA-256 du PCB = `B8BC585E…66EA` ;
- sauvegarde de série `_sauvegarde_2026-12-16_avant_routage_v2` (nom libre ; ne pas confondre avec l'ancienne `_sauvegarde_2026-12-09_avant_routage_v2`, déjà présente dans le projet) ;
- copie de `_drc_violations.json` ;
- `get_backend_state`, puis `open_project`.

| Lot | Contenu | Appels | Contrôle après le lot |
|---|---|---|---|
| L1 | GND rangée Q (C01–C04) | 16 | `diff_pcb --types via,segment` = 4 vias et 4 segments ; `size` 0,7 dans chaque réponse `add_via` ; drc_copie : 0 non connecté |
| L2 | GND U3.29, DB0, TX1, DIR (C05–C08) | 19 | idem + angles_pistes sur les segments du lot |
| L3 | DB1, CMD_REL_URGENCE ×2 (C09–C11) | 19 | idem |
| L4 | RX1 (C12) + TP7 | 12 | idem + netcompare 0 |
| L5 | 6 `delete_graphic` puis 7 `add_board_text` | 13 | `diff_pcb --types gr_text` −6 +7 ; DRC 0 silk_overlap de plus ; zoom PNG regardé |
| L6 | 7 `move_footprint_text` (J2–J7, D8) + 1 `update_graphic` (ICSP) | 8 | footprint ~7, gr_text ~1 ; DRC |
| L7 | `refill_zones`, `save_board` (sans argument), `is_dirty`, `close_project(save=false)` | 4 | — |

- **Total : 91 appels** (+2 de lecture au départ). Il faut ajouter au plus 8 `modify_trace(<uuid rendu>, width=0.7)` si un `add_via` rend une taille de 0,6.
- Les lots sont indépendants : chacun ne touche que ses propres uuid. Dans chaque chaîne, l'ordre est le suivant : suppressions, puis via, puis segments.
- Après L7 :
  - `pro_board_setup.py` (piège ARR-4 : le MCP réécrit le Board Setup) ;
  - gouttes et remplissage par kicad-cli sur une COPIE, puis Copy-Item (exception b) ;
  - contrôle final : drc_copie projet + JLC, netcompare, pcbcheck + derog, angles_pistes (0 / 0 / 0) ;
  - photos.

## 9. Images (toutes regardées)

- Avant : `images_avant\` (rendu_U3, rendu_rangeeQ, rendu_Q5, rendu_TP7, rendu_carte, z_U3, z_rangeeQ, z_borniers, z_J10, z_ICSP, z_D8D9, z_TP7).
- Tour 1 : `simulation\tour_1\images\` (s1_TP7 = rejet, s1_borniers, s1_J10_ICSP, s1_D8D9).
- Tour 2 : `simulation\tour_2\images\` (rendu_U3_apres, rendu_rangeeQ_apres, rendu_TP7_apres, s2_borniers, s2_J10_ICSP, s2_D8D9, s2_TP7).
- Photos : `simulation\tour_2\photos\003_sim_v2_{vue_PCB_dessus, vue_PCB_dessous, 3D_dessus, 3D_dessous}.png`.

## 10. Risques et hypothèses

- **H1** : la simulation suppose que `add_board_text` pose un texte centré, comme celle du 16.12. À vérifier sur le zoom après L5.
- **H2** : `move_footprint_text` sans rotation garde la rotation du champ.
- Il restera 14 vias `(free yes)` sans goutte (8 recréés + 6 gardés), comme aujourd'hui (à la main, V1-04).
- Sur le rendu 3D, le haut des corps de bornier masque en partie les libellés de bornes existants. Ils restent lisibles vu de dessus.
- La marge TP7–VDD est faible : 0,058 mm au-dessus de l'exigence.
