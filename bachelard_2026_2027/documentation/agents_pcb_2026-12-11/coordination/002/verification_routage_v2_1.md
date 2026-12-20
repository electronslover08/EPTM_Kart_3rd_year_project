# Carte 002 : vérification indépendante n° 1 du routage V2 (17.12.2026)

Vérificateur : agent Sonnet (high), **sans MCP**, lecture seule. Copies et sorties dans `COORD\002\routage_v2\verif_1\` (`projet\` = copie figée des 5 fichiers du projet, `controles\`, `photos\`, `refill_test\`, `diff_*`, `mesures_verif1.*`, `ratios_nets.txt`). Nouveau script : `COORD\scripts\002_verif_rv2_1.py` (py_compile 0, pyflakes 0, exécuté). Le projet n'a pas été écrit (SHA du PCB relu après chaque série de contrôles : identique).

## Verdict
**criteres_ok = false**, à cause d'un seul point : la règle « TP optionnel raccordé par une liaison > 5 mm : déplacé près de son net ou retiré » n'est pas respectée pour TP7 « MP » (14,69 mm), TP11 « RE1 » (15,82 mm, B.Cu sous U3) et, de justesse, TP9 « 5VL » (5,30 mm, inchangé). Le plan l'a signalé et posé en question à Nathanaël (D4), mais ce n'est pas résolu. Tout le reste est conforme : angles, DRC, ERC, netcompare, JLC, pcbcheck, corrections du 16.12 conservées, borniers, remplissage, SHA. Le rendu est propre et esthétique partout où le routage a été touché.

## FAITS (avec source)

### Identité du fichier (critère 7)
- PCB du projet : SHA-256 `C95564273CA7493B8BE9FB49985CD9F702FCBA95476511B68D89F0A7A494315B` (1 289 405 o) = valeur annoncée par l'exécution (`correction.md`, `execution\final\sha256_pcb.txt`). `.kicad_pro` `AB1C369D…C82A`, `.kicad_sch` `DC8A93E6…A5AB`, `Relais.kicad_sch` `C08E7C5C…16BA9` (= sauvegarde générale), `.kicad_dru` `2386A195…36FB` : tous égaux à l'annonce.
- `*.lck` : 0 pour la carte 002 (recherche sur tout `Inf-Z_PROJET` : les 6 `.lck` trouvés sont ceux de 005, 999 et 004\simulation, pas du 002).
- **Remplissage à jour** : `kicad-cli pcb drc --refill-zones --save-board` sur une copie (`refill_test\`) rend un fichier **identique octet pour octet** (même SHA, 137 polygones remplis, 26 102 points, mêmes gouttes). DRC sans refill (`controles\drc_sans_refill.json`) = DRC avec refill : 9 avertissements, 0 non connecté, parité 0.
- Board Setup relu dans le `.kicad_pro` : min_track_width 0,381 ; min_hole_clearance 0,35 ; min_hole_to_hole 0,5 ; min_silk_clearance 0,15 ; min_text_height 1,0 ; min_text_thickness 0,15 ; min_copper_edge_clearance 0,5 ; trait/texte silk 0,15 ; `pro_board_setup.py --essai` : « Rien à changer ». Gouttes : 123 `zone_goutte`.

### Critère 1 : angles
- `angles_pistes.py` sur le fichier du projet (`controles\angles.txt`) : **439 segments, 0 hors 45° (0,0 mm), 0 coude aigu, 0 coude hors 45°**, 42 segments < 0,3 mm, 0 arc.
- Recalcul indépendant (`002_verif_rv2_1.py`, `mesures_verif1.txt`) : 0 segment hors 0/45/90/135° (tolérance 0,01°), 181 coudes, **0 aigu, 0 coude à 90°**, 69 segments < 0,5 mm. Un seul « autre » (GND (138,863 ; 107,562), intérieur 134,88°) : c'est un artefact d'arrondi de coordonnées à 0,12° de 135°, sans effet (angles_pistes le compte à 0).
- Segments < 0,5 mm entre deux nœuds de degré 2 (sans pastille ni via) : 7, tous examinés. 4 sont des nœuds colinéaires (alignés : VDD 0,200 ×2, VDD 0,283, A 0,400, TX1 0,424 : un seul vrai virage de 45°), 1 est le **chanfrein du quartz OSC1 32fd6e8a (0,424 mm, 2 virages de 45° de même sens, non touché)**, 1 est un chanfrein VDD 7b475177 (0,424 mm, un seul vrai virage). Aucun S-jog. Concordant avec `courts.txt` de l'exécution (63 sorties de pastille/via, 4 alignés, 2 crochets dont 881c2b0b B 0,100 mm d'origine).
- Largeurs : seulement 0,508 (301) et 1,27 (138) ; **aucun net ne change de largeur** par rapport à l'avant-V2 (vérifié net par net).

### Critère 2 : détours
- Longueur de cuivre (avant V2 → après) : total 1 130,09 → 1 102,81 mm (−27,27). Baisses : BUS_12V −9,42 (TP14 retiré), A −8,49, CMD_MES −6,76, DIR −3,58, VDD −0,98. Hausses > 0,5 mm : CMD_REL_DIR_MAN_RC +1,28, TX1 +0,77, PCB_OUT +0,67 (déplacement des vias R06 ; aucune hausse isolée > 1,4 mm sur un trajet pastille à pastille d'après `004_verifrv2_detours.py`).
- Liaisons de TP (cuivre du TP jusqu'au premier nœud de degré ≥ 3, pastille ou via) : TP2 2,19 ; TP3 0 ; TP4 0 (sur la piste A, avant 8,4) ; TP5 4,35 ; TP6 1,30 ; **TP7 14,69 (avant 21,45, ratio 1,00 sur le plus court octilinéaire)** ; TP8 3,99 ; TP9 5,30 ; TP10 0 ; **TP11 15,82 (avant 14,71, B.Cu)** ; TP13 2,26 ; TP16 4,90. Ces liaisons sont directes (pas de détour) mais longues.
- Nets à rapport long/MST octilinéaire des pastilles > 1,3 (`ratios_nets.txt`) : DIR 2,25 (43,60 contre 19,40 ; avant 2,43), PCB_OUT 1,80, TX1 1,63, OSC1 1,70 (non touché), PCB_IN 1,66 et CMD_OUT 2,64 (non touchés). **Ces rapports viennent de boucles en B.Cu d'origine** (DIR : U3.3 contourne le TQFP par le dessous puis rejoint U2/R8 ; le plan écrit « aucun détour sur le routage d'origine »). La V2 n'a pas créé ces boucles et ne les a pas aggravées de plus de 0,8 mm (DIR a baissé). HYPOTHÈSE : la topologie U3 / U2 impose le passage par le dessous (F.Cu saturé) ; NON VÉRIFIÉ par un essai de reroutage.

### Critère 3 : contrôles automatiques
- `netcompare.py` : **0 différence** (64 composants, 209 pastilles, 73 nets).
- ERC (`drc_copie.py`, kicad-cli sch erc) : **0 erreur, 7 avertissements** (lib_symbol_mismatch 6, multiple_net_names 1 VDD/+5V), les mêmes qu'avant.
- DRC projet (`drc_copie.py`, `.kicad_dru` du projet, **canari OUI 78/78**, refill, parité) : **0 erreur, 0 non connecté, parité 0, 9 avertissements** = 9 `silk_over_copper` de bibliothèque (F1 ×4 sur pastille Net-(J10-Pin_2), F2 ×4 sur BUS_12V, D2 ×1 sur BUS_12V_F), justifiés (traits des empreintes). `silk_overlap` 0, `courtyards_overlap` 0, `track_angle` 0 (sévérités silk/texte en « warning », courtyard/angle/clearance/bord en « error » dans le `.kicad_pro`).
- `audit_JLC.kicad_dru` : canari OUI, **0 violation cuivre/perçage** (mêmes 9 avertissements), 0 non connecté.
- `pcbcheck.py --rules regles_unifiees.json --card 002` : contour 74,00 × 82,00 fermé {4 droites, 4 arcs}, pistes 439 (0,508 : 301 ; 1,27 : 138), vias 78 tous 0,7/0,3, 0 piste < 508 µm, trous 146 (78 + 58 + 10), **24 violations**. `pcbcheck_derog.py` (`002\derogations.json`) : **24 couvertes, 0 non couverte, code 0** (D-002-01 1, 02 1, 03 1, 04 2, 05 3, 06 2, 07 2, 08 14).
- R06 : 7 vias à moins de 1,00 mm d'une pastille d'un autre net (min 0,627 mm), tous couverts par D-002-04/05/06 (quartz/SPI1_SCK, inchangés).

### Critère 4 : corrections du 16.12 conservées (diff contre la sauvegarde générale et contre `_sauvegarde_2026-12-16_avant_routage_v2`)
- `diff_pcb` avant V2 → actuel : footprints −2 (TP14, TP15) ~17 (références déplacées de J2, J3, J4, J5, J10, C5, C7, Q4, Q5, U3, F1 ; positions de TP3, TP4, TP7, TP8, TP13, TP16) ; gr_text +17 −16 (titres/libellés des borniers) ; segments +90 −124 ; vias +14 −14 ; gouttes régénérées. **Aucun objet Edge.Cuts** (coins arrondis concentriques conservés : 4 arcs R5 + 4 droites ; vs générale : +4 gr_arc, +4 gr_line, gr_rect 2 → 1, 5 gr_poly de la finition conservés), **aucun texte BACNAT / V1**, aucun objet OSC1/OSC2 (ni segment, ni via, ni composant Y1/C1/C2) touché, JP1 et JP2 (valeur TERM_RS485) non modifiés.
- `diff_sch` avant V2 → actuel : −2 symboles (TP14, TP15) et −2 global_label (BUS_12V, DIR) seulement ; contre la générale : +16 TP (moins TP14/15 retirés), +étiquettes, U3 valeur « PIC18F45K22-I/PT » (16.12) ; `Relais.kicad_sch` : 0 / 0 / 0. Les notes du schéma ne sont pas touchées. Remarque : le `.kicad_sch` enregistré par le MCP est en fins de ligne LF (13 176 LF, 0 CRLF) alors que la sauvegarde générale est en CRLF ; sans effet pour KiCad.
- Largeurs 0,508 / 1,27 : conservées. Vias 78, tous 0,7/0,3. TP requis présents : GND (TP1, TP12), VDD (TP2), BUS_12V_F (TP3), A (TP4), B (TP5). 14 TP au total.
- Incident déclaré par l'exécution (4 dossiers `lib_*` parasites créés puis supprimés dans `Conceptions électroniques\`) : constaté, les dossiers n'existent plus et les bibliothèques du projet sont intactes. Contraire à la règle « rien n'est supprimé » (copies exactes de fichiers existants, sans perte) ; à garder en mémoire.

### Critère 5 : borniers (positions lues dans le PCB, nets lus dans les pastilles)
| Bornier | Titre (1,2 / 0,2) | Libellés (1,0 / 0,15) | Pastilles (net) | Verdict |
|---|---|---|---|---|
| J4 | INV AV/AR (x 114,26, y 138,42) | IN (111,74) / OUT (116,82), y 140,15 | 1 CMD_IN, 2 CMD_OUT | exact |
| J5 | CTRL SENS (127,93) | IN (123,11) / OUT (128,19) | 1 CTRL_IN, 2 CTRL_OUT | exact |
| J2 | PÉDALE (140,685) | GND (134,48) / MES (139,56) / 5V PÉD. (145,24) | 1 GND, 2 CMD_MES, 3 Net-(J2-Pin_3) | exact |
| J3 | CTRL ACCÉL. (157,14) | GND (150,93) / MES (156,01) / 5V CTRL (161,69) | 1 GND, 2 CTRL_MES, 3 Net-(J2-Pin_3) | exact |
| J10 | ALIM 5V (1,0 / 0,15, x 112,175, y 106,51) | 0V (y 97,84, borne GND) / +5V (y 102,92) | 1 GND, 2 Net-(J10-Pin_2) = 5 V | exact |
- Cohérence avec le schéma : la feuille Relais contient « Commande POT Moteur » (GND / MES / SORTIE / 5V), « Commande Avant Arrière » (GND / ENTREE / MES / 5V), « IN entrée / OUT entrée » et « IN sortie / OUT sortie » ; le schéma racine : « 5V alim : pin 8 weidmuller du controlleur sur le kart ; GND : pin 1 ». Le PCB d'avant portait ENTRÉE (J2, J4) et SORTIE (J3, J5) : les titres sont compatibles. J2.3 et J3.3 sont sur le **même net** Net-(J2-Pin_3) mais portent deux libellés différents (« 5V PÉD. » et « 5V CTRL ») : choix de l'exécution, **NON VÉRIFIÉ** (« CTRL = contrôleur BAC-0501 », « INV = inverseur avant/arrière »), correctement posé en question pour Nathanaël.
- Tailles : tous les libellés 1,0 × 1,0 / 0,15 ; titres 1,2 / 0,2 sauf « ALIM 5V » 1,0 / 0,15 : ≥ minimum exigé. Libellés au-dessus du corps de chaque bornier (0,3 à 0,5 mm), pas dans le corps ; 0 texte sur pastille (`002_rv2_silk.py`, DRC `silk_over_copper` sans texte).

### Critère 6 : sérigraphie
- `002_rv2_silk.py` : **0 texte sous une tête de vis** (disque de 3,5 mm de rayon autour des 4 trous NPTH de 3,2 mm), **0 texte sur pastille**, **2 paires à moins de 0,30 mm** : TP13 « 5VB » / TP3 « 12V » **0,279 mm** (TP3 déplacé par la V2 ; les deux boîtes sont voisines) et JP2 / « BUS RS-485 » 0,29 mm (d'avant). Aucune ne se touche (DRC `silk_overlap` 0) ; à surveiller.
- Textes BACNAT et V1 non déplacés et pas sous une tête de vis (d'après les photos : BACNAT et V1 s'arrêtent à environ x 155 mm, très loin des trous M3 en x 105 et 169 ; l'étiquette « B » de TP5 est à environ 5,5 mm du trou M3 en haut à droite).

### Critère 8 : visuel (photos et zooms regardés un par un)
Photos : `verif_1\photos\002_v1_vue_PCB_dessus.png`, `..._dessous.png`, `002_v1_3D_dessus.png`, `002_v1_3D_dessous.png` (photos_pcb.py sur le fichier figé, SHA avant/après identique). Zooms que j'ai découpés : `zoom_Z1_borniers_bas`, `Z2_gauche_J10_F1_K4`, `Z3_haut_droite_U1_U2_R7`, `Z4_centre_U3_Y1`, `Z5_relais_droite_TP7_TP8`, `Z6_droite_A_B_JP2`.
- Routage F.Cu : **uniquement 0 / 45 / 90 / 135°, coins nets, pistes parallèles régulières (CTRL_OUT/PCB_OUT sous les relais, GND/VDD de J10 à F1, A/B vers J9/J11), pas de crochet visible, arrivées dans l'axe des pastilles** (BUS_12V/F2/D2, J2/J3). TP4 « A » posé sur la piste A (liaison nulle), TP5 « B » droit, TP16 « RX » en vertical droit sur le via. Le quartz (Y1, C1, C2) est propre et inchangé.
- Plan GND en B.Cu (vue dessous) : plan plein, sans île de cuivre isolée ; DRC 0 non connecté et `isolated_copper` sans avertissement.
- Points d'attention visuels : (a) TP7 « MP » : piste de 1,27 mm de 14,7 mm (diagonale puis horizontale à y 135,15) qui traverse la zone de relais jusqu'au pied de J2 ; propre mais longue ; (b) TP11 « RE1 » : liaison B.Cu verticale de 10 mm environ sous U3 (propre mais visible sur la face B) ; (c) des pistes (halos blancs du rendu) passent sous les textes « AV/AR » (J4), « OUT » (J4), « J3 » : lisibles car la sérigraphie est imprimée sur le vernis ; (d) **« J10 ALIM 5V » est coincé entre le bornier J10 et le porte-fusible F1 (≈ 0,3 mm de chaque côté)** : en 3D le « J » est dans l'ombre du bornier et la ligne est partiellement masquée par le corps de F1 ; (e) en 3D, « 5V PÉD. » est proche de « GND » de J3 (≈ 1 mm).

## HYPOTHÈSES
- H1 : la boucle B.Cu de DIR (U3.3 → dessous du TQFP → U2/R8) est une contrainte de saturation du F.Cu et non un défaut de reprise ; NON VÉRIFIÉ.
- H2 : l'ombre sur « J10 » en 3D est un artefact du rendu ; l'encre blanche est réellement à 0,3 mm du corps du bornier, ce qui reste imprimable.
- H3 : le MCP peut avoir tronqué d'autres coordonnées décimales de 1e-6 mm ; tous les segments contrôlés (angles à 0,01°) sont corrects.

## ÉCARTS
1. **TP7 « MP » 14,69 mm, TP11 « RE1 » 15,82 mm, TP9 « 5VL » 5,30 mm** (optionnels, liaison > 5 mm) : la règle du chef de projet impose déplacement près du net ou retrait ; le plan a posé la question à Nathanaël (D4 : 5 940 positions essayées pour TP7 sans solution) et n'a pas retiré. Non conforme tant que Nathanaël n'a pas tranché.
2. Rapports longueur/MST > 1,3 sur DIR (2,25), PCB_OUT (1,80), TX1 (1,63) : boucles d'origine, non justifiées au-delà de « routage d'origine » dans le plan.
3. « J10 ALIM 5V » serré entre J10 et F1 (0,3 mm), partiellement dans l'ombre en 3D.
4. TP13 « 5VB » / TP3 « 12V » à 0,279 mm (paire de sérigraphie la plus serrée).
5. `.kicad_sch` réécrit en fins de ligne LF (anodin) ; 4 dossiers `lib_*` créés et supprimés par l'exécution.

## RECOMMANDATIONS
- Faire trancher Nathanaël : retirer TP7 (la tension de la pédale se mesure sur J2.2 et sur la pastille K2.3) et TP11 (CMD_REL_DIR_MAN_RC se mesure sur U3.26 / Q5.1 / R13.1), ce qui supprime 30,5 mm de cuivre ; sinon accepter les 2 liaisons et le noter en dérogation nommée.
- TP9 : déplacer de 0,3 mm vers F1 (liaison ≤ 5 mm) ou accepter 5,30 mm.
- Si une retouche est faite par le MCP : refaire `pro_board_setup.py --essai`, régénérer gouttes et remplissage sur copie, puis refaire cette vérification (les 4 SHA ci-dessus changeraient).
- Optionnel : décaler « 12V » ou « 5VB » de 0,1 mm pour passer au-dessus de 0,30 mm ; si possible, agrandir l'écart de « J10 ALIM 5V » (ex. titre à droite de la pastille 2).
