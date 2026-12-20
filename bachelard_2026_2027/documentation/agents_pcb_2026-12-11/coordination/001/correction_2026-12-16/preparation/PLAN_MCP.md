# PLAN MCP de la carte 001_Controlleur_PWM — 2026-12-16 (preparation SANS MCP)

Fichier machine : `PLAN_MCP.json` (meme dossier). Ce document en est la version lisible, generee par `COORD\scripts\001_prep_plan_md.py`. Rien n a ete ecrit dans le projet : le plan a ete construit sur le fichier reel (lecture seule) et simule sur une copie (`simulation\`).

## 0. Mode d emploi pour l agent qui a le jeton MCP

- Verifier d abord que le `.kicad_pcb` du projet a le SHA-256 `47BE458E9A4DCD5EAFFD02594EB6628E97215ED051C7B114DA119EDCC3259CE1` (1026097 octets). Sinon le plan est perime : relancer `001_prep_sim.py` puis `001_prep_plan.py` (environ 2 min, sans MCP).
- Executer les lots dans l ordre. Lot **parallele = oui** : tous ses appels peuvent partir dans un meme message (uuid differents, aucun appel n attend le resultat d un autre). Lot **parallele = non** : un appel apres l autre.
- Avant chaque lot qui touche le PCB : copier le `.kicad_pcb` (`Copy-Item`) en `<etape>\<lot>_avant.kicad_pcb` ; apres le lot : `diff_pcb.py --avant <copie> --apres <pcb>` puis `001_prep_verif_lot.py --plan PLAN_MCP.json --pcb <pcb> --lot <id>` (code 0 attendu). Le verificateur a ete teste : 629/629 appels OK sur la carte simulee, 629/629 ECHEC sur le fichier actuel (donc il detecte un appel non fait).
- Les uuid des objets crees par le MCP (vias, segments, gr_text, gr_poly) ne sont pas connus d avance : le verificateur les retrouve par geometrie. Les uuid de la simulation ne valent pas pour le vrai fichier.
- HYPOTHESE (NON VERIFIE) : le serveur MCP traite les appels d un meme message l un apres l autre (stdio). Si un lot parallele donne un ECHEC, refaire seulement les appels en ECHEC, un par un.

## 1. Nombre d appels

| Etape | Appels | Lots | dont paralleles | Detail par outil |
|---|---|---|---|---|
| S1 | 23 | 6 | 2 | add_schematic_component 3, add_schematic_net_label 3, add_schematic_text 3, create_netclass 1, edit_schematic_component 1, get_backend_state 2, move_component 3, move_footprint_text 2, open_project 1, run_erc 1, set_schematic_rectangle 1, sync_schematic_to_board 2 |
| S2 | 611 | 34 | 31 | add_via 20, delete_trace 52, get_design_rules 1, modify_trace 499, refill_zones 1, route_trace 35, set_design_rules 3 |
| S3 | 35 | 5 | 2 | add_board_text 3, close_project 1, delete_graphic 2, get_backend_state 1, import_svg_logo 2, move_footprint_text 22, refill_zones 1, reload_board 2, save_board 1 |
| **Total** | **669** | | | |

## 2. Regles : `001_FINAL.kicad_dru`

Validation sur les fichiers ACTUELS (`drc_copie.py --dru`, sous-copie) : canari **OUI** (118 assertions = 118 vias), SHA-256 du projet inchange : True.

| Type DRC | Regles actuelles du projet | 001_FINAL | Cause de la difference |
|---|---|---|---|
| courtyards_overlap | 6 | 0 | J01 courtyard_clearance -1,1 mm entre J2-J8 (D-001-08) |
| lib_footprint_mismatch | 1 | 1 | identique (U4 logo) |
| silk_over_copper | 24 | 42 | U08 serigraphie-pastille 0,15 mm (projet : min_silk_clearance 0) |
| silk_overlap | 51 | 15 | J02 silk_clearance -1,0 mm entre J2-J8 : 36 exemptes (D-001-09) |
| text_height | 0 | 2 | U09 1,0 mm (projet 0,8) : "ICSP ->" et "BUS RS-485" (h 0,8) |
| text_thickness | 0 | 1 | U09 0,15 mm (projet 0,08) : valeur de J2 (0,125) |
| track_width | 0 | 199 | U02 track_width 0,381 (le projet n a aucune regle de largeur, min_track_width 0,2) : 341 segments a 0,30 (pcbcheck) ; kicad-cli plafonne a 199 dans ce type |

Regles sans effet mesure sur la carte actuelle (0 violation dans les 2 cas) : U04 trou-cuivre 0,25 -> 0,35 (minimum reel 0,5485, audit A8) ; U05 trou-trou 0,25 -> 0,50 ; U06 anneau 0,175 -> 0,20 ; U07 anneau PTH 0,25 ; U10 Alim_1A 0,40 (deja la classe) ; U11 48 V 0,60 (le projet ne testait que A.NetClass, U11 teste A ou B) ; U12 B.Cu + courtyard U3 0,25 et U13 pastilles de U3 0,24 (le projet : pastilles qui touchent le courtyard).

## 3. Corrections du plan de l audit trouvees par la simulation (FAITS)

- Via 2bd598ce : position de l audit [144.958, 109.06] refusee (R06 R16.1 1.001, trou-trou via 53bbf1b2) -> **[144.9, 109.275]**.
- Via 47ae4d47 : position de l audit [144.001, 80.117] refusee (R06 R18.1 1.001) -> **[144.0, 80.125]**.
- Via 064368ff : position de l audit [129.315, 111.281] refusee (R06 R9.1 1.001) -> **[129.25, 111.225]**.
- Via de5a8ebd : position de l audit [131.351, 106.113] refusee (R06 U1.4 1.000) -> **[131.35, 106.1]**.
- Via f3cf9e6f : position de l audit [145.3, 87.1] refusee (R06 R21.1 1.000) -> **[145.3, 87.125]**.
- Via c50895c5 : position de l audit [146.677, 95.836] refusee (R06 R7.1 1.001) -> **[146.675, 95.825]**.
- Via 24ed22fb : position de l audit [184.013, 105.448] refusee (R06 TP5.1 1.001) -> **[183.975, 105.425]**.
- Via 8249f9b9 : position de l audit [167.051, 99.109] refusee (R06 F2.2 1.000) -> **[167.075, 99.075]**.
- Via 94277965 : position de l audit [145.638, 109.632] refusee (R06 R16.1 1.002) -> **[145.625, 109.65]**.
- Via 29d496bf : a [152.547, 91.729], isolation < regle avec la piste elargie (DRC) -> **[152.525, 91.875]** (0.326 mm de l origine).
- Via GND d5494267 (137,20 ; 129,70) + son segment : deplace en (137,20 ; 128,15) car l etiquette cuivre de TP6 (fixe a 3,9 mm du centre) le recouvre ; aucune position de TP6 sur cff5e279 ne l evite (courtyard de C14 sous y 130,9, via GND 4b18f9bd et reference de C14 a gauche).
- Valeurs des TP en 3 caracteres : TP6 `48V`, TP7 `12V`, TP8 `BUS` (et non `+48V`, `+12V`, `VBUS`) : avec 4 caracteres, l etiquette cuivre `${VALUE}` de la bibliotheque est a 0,16 / 0,21 mm de sa propre pastille (regles 0,60 / 0,40, DRC de simulation), et le MCP ne sait deplacer que la PREMIERE etiquette `${VALUE}` (lu dans `component.py::_find_footprint_text` du serveur).
- Reference de C14 deplacee (130,2 ; 130,9) -> (130,2 ; 144,1) et etiquette F.SilkS de TP6 en (135,0 ; 132,1) : sinon silk_over_copper C14/TP6.1 et silk_overlap etiquette/trait de U5.
- TP8 VBUS : position B01 (172,50 ; 90,00) refusee (etiquette et raccord) ; retenu **(171.0 ; 90.0), 90 deg** (1,50 mm), cuivre nu d un autre net a 3.450 mm (U3.12) >= 2,5 (R28). TP6 : 4.629 mm (C14.2). TP7 : 5.075 mm (D1.2).
- Largeurs : 332 segments 0,30 -> 0,508 et 9 -> 0,381 (audit : 331/10 ; TX1 5cf3e57d passe a 0,508 apres le recalage du via 29d496bf) ; 133 segments 0,50 -> 0,508 ; 59 segments 1,27 dont 2 raccords et la moitie haute de cff5e279 ; la moitie basse (130,0 -> 139,1) reste a 1,00 (0,565 mm de C14.2 a 1,27 : D-001-04, 1 segment). Les segments recrees sont routes directement a leur largeur finale (pas de modify_trace apres coup).
- Easter eggs : E3 remonte de 1,0 mm (y 80,25-83,25) a cause de l etiquette de TP8 ; E2 dessine en points de 0,25 mm deja en miroir et importe par `import_svg_logo` (aucun texte miroir reutilisable : la face B n a aucun gr_text) ; contour 0,15 mm sur les polygones (contour 0 = 146 traits < 0,15 pour pcbcheck).
- Vias VDD 5b88b4a0 et 8249f9b9 : 0,8/0,4 (R05) ; `add_via` n a pas de parametre de taille : `set_design_rules(viaDiameter 0.8, viaDrill 0.4)` juste avant (viaDrill NON VERIFIE par la sonde).

## 4. Lots et appels

### S1 — regles, bibliotheque, schema, sync, placement

#### S1-00 — Controles de depart et ouverture (sequence) (parallele : non, 3 appels)

Controle apres le lot : hors MCP AVANT ce lot : 0 fichier *.lck dans le projet ; JETON_MCP.txt = 001 ; sauvegarde <projet>\_sauvegarde_2026-12-16_avant_corrections_001\ (sans *-backups, .mcp-backups) ; copie de 001_Controlleur_PWM_drc_violations.json dans la sauvegarde ; SHA-256 du .kicad_pcb = 47BE458E9A4DCD5EAFFD02594EB6628E97215ED051C7B114DA119EDCC3259CE1 (sinon le plan est perime : relancer 001_prep_sim.py puis 001_prep_plan.py)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | get_backend_state | `{}` | aucune carte chargee, ou une carte autre que le 001 : alors close_project(save=false) d abord |
| 2 | open_project | `{"filename": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_pro"}` | success ; carte = N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\001_Controlleur_PWM\Projet KICAD 10.0\001_Controlleur_PWM\001_Controlleur_PWM.kicad_pcb |
| 3 | get_backend_state | `{}` | boardPath = N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\001_Controlleur_PWM\Projet KICAD 10.0\001_Controlleur_PWM\001_Controlleur_PWM.kicad_pcb ; dirty false ; diskChangedExternally false |

#### S1-01 — Regles (A01/A02, C01 en partie) (parallele : non, 1 appels)

Controle apres le lot : hors MCP AVANT l appel : copier N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\001_FINAL.kicad_dru sur <projet>\001_Controlleur_PWM.kicad_dru (ancien fichier dans la sauvegarde ; 0 CR, 4 520 octets). APRES : drc_copie.py sans --dru sur le projet : "DRU charge par KiCad (canari) : OUI {vias 118}" et 260 violations = 199 track_width (plafond, 341 segments 0,30) + 42 silk_over_copper + 15 silk_overlap + 2 text_height + 1 text_thickness + 1 lib_footprint_mismatch ; 0 courtyards_overlap ; 0 non connecte. Diff JSON du .kicad_pro : 1 cle (classes[0].track_width). NE PAS appeler set_design_rules(clearance) (ecrit min_clearance).

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | create_netclass | `{"name": "Default", "traceWidth": 0.508, "clearance": 0.3, "viaDiameter": 0.7, "viaDrill": 0.3}` | persisted: true ; .kicad_pro : classes[0] track_width 0,3 -> 0,508 ; clearance 0,3 et via 0,7/0,3 deja en place (seule track_width change) |

#### S1-02 — Schema : U3 (Q9), TP6 +48V, TP7 +12V, TP8 VBUS (A04, A05, B01 retenu par Q4) (parallele : non, 12 appels)

Controle apres le lot : diff_sch.py --avant <sauvegarde>\001_Controlleur_PWM.kicad_sch --apres <schema> : +3 symboles TP, +3 global_label, +3 textes, ~U3 (Value), ~rectangle 148de823 (end) ; 0 reference en double ; schema passe en LF (attendu, F5). find_wires_crossing_symbols : 0 broche au milieu d un fil.

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | edit_schematic_component | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "reference": "U3", "value": "PIC18F45K22-I/PT"}` | Value PIC18F45K22-IP -> PIC18F45K22-I/PT (Q9 ; DS40001412G : suffixe /PT = TQFP-44) |
| 2 | add_schematic_component | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP6", "value": "48V", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 232.41, "y": 148.59}, "angle": 0}` | TP6 pose en (232.41 ; 148.59), broche 1 en (232.41 ; 148.59) (meme symbole et orientation que TP1-TP5, colonne x 232,41) |
| 3 | add_schematic_net_label | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "netName": "+48V", "labelType": "global_label", "componentRef": "TP6", "pinNumber": "1"}` | global_label +48V sur la broche 1 de TP6 (snapped_to_pin present ; le net +48V est porte par des global_label) |
| 4 | add_schematic_component | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP7", "value": "12V", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 232.41, "y": 152.4}, "angle": 0}` | TP7 pose en (232.41 ; 152.4), broche 1 en (232.41 ; 152.4) (meme symbole et orientation que TP1-TP5, colonne x 232,41) |
| 5 | add_schematic_net_label | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "netName": "+12V", "labelType": "global_label", "componentRef": "TP7", "pinNumber": "1"}` | global_label +12V sur la broche 1 de TP7 (snapped_to_pin present ; le net +12V est porte par des global_label) |
| 6 | add_schematic_component | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP8", "value": "BUS", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 232.41, "y": 156.21}, "angle": 0}` | TP8 pose en (232.41 ; 156.21), broche 1 en (232.41 ; 156.21) (meme symbole et orientation que TP1-TP5, colonne x 232,41) |
| 7 | add_schematic_net_label | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "netName": "VBUS", "labelType": "global_label", "componentRef": "TP8", "pinNumber": "1"}` | global_label VBUS sur la broche 1 de TP8 (snapped_to_pin present ; le net VBUS est porte par des global_label) |
| 8 | set_schematic_rectangle | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "uuid": "148de823-f4b6-4ea4-b25f-884b209381cd", "end": [281.94, 158.75]}` | cadre "Points de test" agrandi : fin (281,94 ; 147,32) -> (281,94 ; 158,75) ; U4 (209,55 ; 161,29) reste dehors |
| 9 | add_schematic_text | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "text": "raccord : piste +48V F.Cu (C14.1 - U5.1), apres F3 et D2", "position": {"x": 252.73, "y": 148.59}}` | note sans effet electrique, comme les 5 notes "raccord : ..." de TP1-TP5 (x 252,73) |
| 10 | add_schematic_text | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "text": "raccord : piste +12V B.Cu (U5.4 - F1/F2)", "position": {"x": 252.73, "y": 152.4}}` | note sans effet electrique, comme les 5 notes "raccord : ..." de TP1-TP5 (x 252,73) |
| 11 | add_schematic_text | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "text": "raccord : piste VBUS F.Cu (apres F2, vers J9)", "position": {"x": 252.73, "y": 156.21}}` | note sans effet electrique, comme les 5 notes "raccord : ..." de TP1-TP5 (x 252,73) |
| 12 | run_erc | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch"}` | 0 erreur ; avertissements : lib_symbol_mismatch #FLG01 (existant) + eventuellement TestPoint_EPTM:TP (copie embarquee, MCP_CAPACITES piege 9) |

#### S1-03 — Mise a jour du PCB depuis le schema (dryRun puis reel) (parallele : non, 2 appels)

Controle apres le lot : netcompare.py --pcb <pcb> --sch <schema> --kicad-cli <kicad-cli> : 0 difference (72 composants)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | sync_schematic_to_board | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_pcb", "dryRun": true}` | rien ecrit (taille et date du .kicad_pcb inchangees) ; liste : +3 empreintes TP6 (48V, +48V), TP7 (12V, +12V), TP8 (BUS, VBUS) ; U3 value -> PIC18F45K22-I/PT ; RIEN d autre (si d autres champs changent : les noter avant le reel) |
| 2 | sync_schematic_to_board | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_sch", "boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_pcb"}` | exactement le dryRun ; nouvelles empreintes posees en (0 ; 0) |

#### S1-04 — Placement des TP (independants) (parallele : oui, 3 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : 3 empreintes deplacees, rien d autre

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | move_component | `{"reference": "TP6", "position": {"x": 132.6, "y": 130.0, "unit": "mm"}, "rotation": 0, "layer": "F.Cu"}` | TP6 en (132.6 ; 130.0), 0 deg, F.Cu ; get_component_pads TP6 : pastille 1 +48V en (132.6 ; 130.0) |
| 2 | move_component | `{"reference": "TP7", "position": {"x": 177.5, "y": 119.25, "unit": "mm"}, "rotation": 90, "layer": "F.Cu"}` | TP7 en (177.5 ; 119.25), 90 deg, F.Cu ; get_component_pads TP7 : pastille 1 +12V en (177.5 ; 119.25) |
| 3 | move_component | `{"reference": "TP8", "position": {"x": 171.0, "y": 90.0, "unit": "mm"}, "rotation": 90, "layer": "F.Cu"}` | TP8 en (171.0 ; 90.0), 90 deg, F.Cu ; get_component_pads TP8 : pastille 1 VBUS en (171.0 ; 90.0) |

#### S1-05 — Etiquettes : TP6 (F.SilkS) et reference de C14 (independants) (parallele : oui, 2 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; puis drc_copie.py (projet) : non connectes = 2 (TP7, TP8 : raccords en S2) ; violations nouvelles attendues autour de TP6 jusqu a S2 : clearance + hole_clearance etiquette cuivre TP6 / via GND d5494267, via_dangling d5494267 (traites en S2-02)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | move_footprint_text | `{"reference": "TP6", "field": "${VALUE}", "x": 135.0, "y": 132.1, "unit": "mm"}` | reponse text.layer = "F.Silkscreen" (le MCP deplace la PREMIERE etiquette "${VALUE}" de l empreinte, F.SilkS dans la bibliotheque) ; si la reponse dit F.Cu : remettre cette etiquette en (136,5 ; 130,0) par le meme outil et noter A LA MAIN (etiquette F.SilkS de TP6 sur le trait de U5) |
| 2 | move_footprint_text | `{"reference": "C14", "field": "reference", "x": 130.2, "y": 144.1, "unit": "mm"}` | reference C14 (130,2 ; 130,9) -> (130,2 ; 144,1) : libere TP6 (DRC simulation : silk_over_copper C14/TP6.1 sinon) |

### S2 — cuivre : vias, pistes, largeurs, raccords des TP

#### S2-00 — Taille des vias de la session (parallele : non, 2 appels)

Controle apres le lot : aucun changement de fichier attendu (set_design_rules n ecrit que min_clearance si clearance est passe)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | set_design_rules | `{"viaDiameter": 0.7, "viaDrill": 0.3}` | via par defaut 0,7/0,3 en memoire (NE PAS passer clearance) ; perdu au rechargement ou apres une sync |
| 2 | get_design_rules | `{}` | viaDiameter 0,7 ; viaDrill 0,3 |

#### S2-01-01 — Suppression des vias a deplacer, de leurs segments et de cff5e279 (independants) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : uuid du lot absents, rien d autre (non connectes temporaires normaux)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | delete_trace | `{"traceUuid": "20447bfb-c568-4c27-9dff-3ed579d19c52"}` | via DIR 20447bfb (152.6 ; 87.5) supprime |
| 2 | delete_trace | `{"traceUuid": "d47d8281-108e-4f07-8e29-67b9e92ff16c"}` | segment DIR F.Cu 0.3 ((152.6, 87.5))-((152.0, 88.1)) supprime |
| 3 | delete_trace | `{"traceUuid": "88ec7d45-8c64-4aeb-afdb-b045d412ceaf"}` | segment DIR B.Cu 0.3 ((154.9, 87.5))-((152.6, 87.5)) supprime |
| 4 | delete_trace | `{"traceUuid": "0c4274bd-552f-496d-b452-e887abfb0acf"}` | via AUX4 0c4274bd (160.4 ; 84.8) supprime |
| 5 | delete_trace | `{"traceUuid": "c1decf42-65da-4ff8-b413-d46ce46ed8bf"}` | segment AUX4 F.Cu 0.3 ((151.8, 84.8))-((160.4, 84.8)) supprime |
| 6 | delete_trace | `{"traceUuid": "0cad56be-c6e7-4481-9140-ffc10beabd6e"}` | segment AUX4 B.Cu 0.3 ((160.4, 84.8))-((161.6, 86.0)) supprime |
| 7 | delete_trace | `{"traceUuid": "2bd598ce-ff0c-4048-85bc-87b2bb4e7c90"}` | via GND 2bd598ce (146.6 ; 109.5) supprime |
| 8 | delete_trace | `{"traceUuid": "4c60e682-0f28-45c7-9fcf-1b15986ecbda"}` | segment GND B.Cu 0.5 ((146.0, 110.1))-((146.6, 109.5)) supprime |
| 9 | delete_trace | `{"traceUuid": "47ae4d47-faa0-4b32-9a4a-03cef0c22da5"}` | via RS485_B 47ae4d47 (144.2 ; 80.1) supprime |
| 10 | delete_trace | `{"traceUuid": "a91a665e-9820-406f-937b-618ecaa9ddad"}` | segment RS485_B F.Cu 0.3 ((144.2, 80.1))-((144.8, 79.5)) supprime |
| 11 | delete_trace | `{"traceUuid": "13f9056c-712e-41b4-af39-2621497e526a"}` | segment RS485_B B.Cu 0.3 ((140.4, 83.9))-((144.2, 80.1)) supprime |
| 12 | delete_trace | `{"traceUuid": "064368ff-8158-4b74-8be4-f1c2117a9aea"}` | via GND 064368ff (129.4 ; 111.1) supprime |
| 13 | delete_trace | `{"traceUuid": "62ace9a8-0726-476d-a069-fdc0c46c2976"}` | segment GND B.Cu 0.5 ((130.6, 112.0))-((129.4, 111.1)) supprime |
| 14 | delete_trace | `{"traceUuid": "5b88b4a0-1788-4416-a86e-8de361f01ffe"}` | via VDD 5b88b4a0 (147.9 ; 109.5) supprime |
| 15 | delete_trace | `{"traceUuid": "94f02b86-f29d-488d-a834-811ee9ae9d5e"}` | segment VDD F.Cu 0.5 ((147.9, 108.9))-((147.9, 109.5)) supprime |
| 16 | delete_trace | `{"traceUuid": "5832057c-a27c-4f45-b11a-659339aed4f5"}` | segment VDD B.Cu 0.5 ((147.9, 109.5))-((147.6375, 110.8)) supprime |
| 17 | delete_trace | `{"traceUuid": "c1b2e9f4-756e-4d1b-97fb-dbdc8b0b291f"}` | via GND c1b2e9f4 (144.3 ; 108.5) supprime |
| 18 | delete_trace | `{"traceUuid": "b76d9d3e-2bd1-4b41-9b6b-370f13f75ed1"}` | segment GND B.Cu 0.5 ((144.0, 108.8))-((144.3, 108.5)) supprime |
| 19 | delete_trace | `{"traceUuid": "f12687a6-1d47-46f0-9731-8e8c3fcd1d54"}` | via GND f12687a6 (149.0 ; 89.8) supprime |
| 20 | delete_trace | `{"traceUuid": "133b058c-6feb-4921-b0b9-147dfdd3d302"}` | segment GND B.Cu 0.5 ((149.15, 88.6))-((149.0, 89.8)) supprime |

#### S2-01-02 — Suppression des vias a deplacer, de leurs segments et de cff5e279 (independants) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : uuid du lot absents, rien d autre (non connectes temporaires normaux)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | delete_trace | `{"traceUuid": "e4fb2a72-358e-4c1d-b1f7-b3da900b542b"}` | via GND e4fb2a72 (143.4 ; 89.8) supprime |
| 2 | delete_trace | `{"traceUuid": "e01eaa68-ca09-4710-ab59-d4a1f8387674"}` | segment GND F.Cu 0.5 ((143.4, 95.4))-((143.4, 89.8)) supprime |
| 3 | delete_trace | `{"traceUuid": "0799f191-042f-436d-a319-9fb565dee419"}` | segment GND B.Cu 0.5 ((143.4, 89.8))-((142.1, 89.5625)) supprime |
| 4 | delete_trace | `{"traceUuid": "29d496bf-5326-4fbb-b144-e22d35e967a9"}` | via AUX3 29d496bf (152.7 ; 91.6) supprime |
| 5 | delete_trace | `{"traceUuid": "1050735b-246c-414f-93d6-ae962cd7d425"}` | segment AUX3 F.Cu 0.3 ((152.7, 91.6))-((147.2, 97.1)) supprime |
| 6 | delete_trace | `{"traceUuid": "0cca65c0-07be-4da4-b303-48795d40a564"}` | segment AUX3 B.Cu 0.3 ((152.7, 93.5))-((152.7, 91.6)) supprime |
| 7 | delete_trace | `{"traceUuid": "de5a8ebd-65e7-43ab-b40f-13a65a6ac16d"}` | via GND de5a8ebd (131.5 ; 106.1) supprime |
| 8 | delete_trace | `{"traceUuid": "1bfa8b7b-38eb-44af-8c37-4f333e0e0b7e"}` | segment GND F.Cu 0.5 ((131.5, 106.1))-((135.0, 109.6)) supprime |
| 9 | delete_trace | `{"traceUuid": "33194422-3d20-4c02-961d-9037605d9109"}` | segment GND B.Cu 0.5 ((131.1, 105.7))-((131.5, 106.1)) supprime |
| 10 | delete_trace | `{"traceUuid": "f3cf9e6f-0316-47a1-80df-a851de748cea"}` | via RS485_B f3cf9e6f (145.3 ; 87.0) supprime |
| 11 | delete_trace | `{"traceUuid": "393cc5eb-0dfb-4104-ae39-5e56ed7a169e"}` | segment RS485_B F.Cu 0.3 ((145.3, 87.0))-((142.7, 87.0)) supprime |
| 12 | delete_trace | `{"traceUuid": "88a43682-97cb-4bdc-94a0-88feb39f7912"}` | segment RS485_B B.Cu 0.3 ((145.8, 87.5))-((145.3, 87.0)) supprime |
| 13 | delete_trace | `{"traceUuid": "c50895c5-6903-4a14-bf4a-0dad29e4ade9"}` | via RX1 c50895c5 (146.6 ; 95.9) supprime |
| 14 | delete_trace | `{"traceUuid": "2cf780a2-63f3-4b77-aa01-84a3903edf8a"}` | segment RX1 F.Cu 0.3 ((146.6, 94.8))-((146.6, 95.9)) supprime |
| 15 | delete_trace | `{"traceUuid": "b11bc916-fd3f-4d96-bf33-85703baf44ec"}` | segment RX1 B.Cu 0.3 ((146.6, 95.9))-((147.3, 97.0)) supprime |
| 16 | delete_trace | `{"traceUuid": "3320e0e7-dbf8-4f13-86dc-b4fb1b6f708e"}` | via GND 3320e0e7 (175.0 ; 103.3) supprime |
| 17 | delete_trace | `{"traceUuid": "8513b35e-9d1f-4508-8c16-8b5b466efebb"}` | segment GND B.Cu 0.5 ((172.6, 103.3))-((175.0, 103.3)) supprime |
| 18 | delete_trace | `{"traceUuid": "7051e488-4c63-4846-aa19-a8e9219756ae"}` | via GND 7051e488 (153.3 ; 106.35) supprime |
| 19 | delete_trace | `{"traceUuid": "e4ffcbf7-4bbc-4343-bde5-491fed6e71b2"}` | segment GND B.Cu 0.5 ((152.6, 107.5625))-((153.3, 106.35)) supprime |
| 20 | delete_trace | `{"traceUuid": "24ed22fb-bacb-4aad-9b9d-7c557b6054c8"}` | via GND 24ed22fb (184.0 ; 105.4) supprime |

#### S2-01-03 — Suppression des vias a deplacer, de leurs segments et de cff5e279 (independants) (parallele : oui, 12 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : uuid du lot absents, rien d autre (non connectes temporaires normaux)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | delete_trace | `{"traceUuid": "0b464971-c4e4-4ea1-a7b8-77df8e7978ea"}` | segment GND B.Cu 0.5 ((182.8, 105.8))-((184.0, 105.4)) supprime |
| 2 | delete_trace | `{"traceUuid": "8249f9b9-5372-4ba7-871e-c91f89e2c414"}` | via VDD 8249f9b9 (167.1 ; 99.1) supprime |
| 3 | delete_trace | `{"traceUuid": "4c7a6602-8cca-432e-9c68-5823962a0ada"}` | segment VDD F.Cu 0.3 ((171.3, 94.9))-((167.1, 99.1)) supprime |
| 4 | delete_trace | `{"traceUuid": "b84134f5-8ffd-4d66-9d62-32dcebf0660c"}` | segment VDD B.Cu 0.3 ((167.1, 99.1))-((164.7, 101.5)) supprime |
| 5 | delete_trace | `{"traceUuid": "ea29e43d-e35b-4638-868b-3c920b0e5e7a"}` | via GND ea29e43d (152.9 ; 86.1) supprime |
| 6 | delete_trace | `{"traceUuid": "0d9955a5-08f6-46c0-86fa-6c77226e9b9d"}` | segment GND B.Cu 0.5 ((156.1, 86.1))-((152.9, 86.1)) supprime |
| 7 | delete_trace | `{"traceUuid": "94277965-3120-41ed-88da-55b13f3ad142"}` | via GND 94277965 (145.6 ; 109.6) supprime |
| 8 | delete_trace | `{"traceUuid": "b4884b58-a63e-4c6f-be5d-0feb911179ce"}` | segment GND F.Cu 0.5 ((135.0, 109.6))-((145.6, 109.6)) supprime |
| 9 | delete_trace | `{"traceUuid": "83849070-0ffb-48ee-b85c-c1def6bc7541"}` | segment GND B.Cu 0.5 ((145.6, 109.6))-((145.5625, 110.8)) supprime |
| 10 | delete_trace | `{"traceUuid": "d5494267-e5af-4e38-8666-4d805f83a3f6"}` | via GND d5494267 (137.2 ; 129.7) supprime |
| 11 | delete_trace | `{"traceUuid": "68ba2e64-5a55-4013-87fc-2657beb3439d"}` | segment GND B.Cu 0.5 ((144.9, 129.7))-((137.2, 129.7)) supprime |
| 12 | delete_trace | `{"traceUuid": "cff5e279-668b-48a4-86b6-7ff4ff5b3d87"}` | segment +48V F.Cu 1.0 ((132.6, 127.6))-((132.6, 139.1)) supprime (coupe au centre de TP6) |

#### S2-02-01 — Nouveaux vias 0,7/0,3 (independants) (parallele : oui, 18 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : 1 via par appel, position exacte, 0,7/0,3, (free yes)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | add_via | `{"net": "DIR", "position": {"x": 152.805, "y": 87.357, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net DIR (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 2 | add_via | `{"net": "AUX4", "position": {"x": 160.635, "y": 84.886, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net AUX4 (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 3 | add_via | `{"net": "GND", "position": {"x": 144.9, "y": 109.275, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 4 | add_via | `{"net": "RS485_B", "position": {"x": 144.0, "y": 80.125, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net RS485_B (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 5 | add_via | `{"net": "GND", "position": {"x": 129.25, "y": 111.225, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 6 | add_via | `{"net": "GND", "position": {"x": 144.493, "y": 108.552, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 7 | add_via | `{"net": "GND", "position": {"x": 148.74, "y": 89.65, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 8 | add_via | `{"net": "GND", "position": {"x": 143.247, "y": 89.671, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 9 | add_via | `{"net": "AUX3", "position": {"x": 152.525, "y": 91.875, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net AUX3 (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 10 | add_via | `{"net": "GND", "position": {"x": 131.35, "y": 106.1, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 11 | add_via | `{"net": "RS485_B", "position": {"x": 145.3, "y": 87.125, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net RS485_B (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 12 | add_via | `{"net": "RX1", "position": {"x": 146.675, "y": 95.825, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net RX1 (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 13 | add_via | `{"net": "GND", "position": {"x": 174.903, "y": 103.326, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 14 | add_via | `{"net": "GND", "position": {"x": 153.209, "y": 106.392, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 15 | add_via | `{"net": "GND", "position": {"x": 183.975, "y": 105.425, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 16 | add_via | `{"net": "GND", "position": {"x": 152.95, "y": 86.1, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 17 | add_via | `{"net": "GND", "position": {"x": 145.625, "y": 109.65, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |
| 18 | add_via | `{"net": "GND", "position": {"x": 137.2, "y": 128.15, "unit": "mm"}}` | reponse : size 0.7, drill 0.3, net GND (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.7) ; un percage faux = supprimer et reposer) |

#### S2-03 — Nouveaux vias VDD 0,8/0,4 (sequence) (parallele : non, 4 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : 2 vias VDD 0,8/0,4. NON VERIFIE par la sonde : viaDrill de set_design_rules (seul viaDiameter l a ete). Si le percage rendu = 0,3 : supprimer le via et A LA MAIN (via 0,8/0,4) a la meme position ; pcbcheck refuse 0,8/0,3

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | set_design_rules | `{"viaDiameter": 0.8, "viaDrill": 0.4}` | via par defaut 0,8/0,4 (VDD, R05) |
| 2 | add_via | `{"net": "VDD", "position": {"x": 147.708, "y": 109.661, "unit": "mm"}}` | reponse : size 0.8, drill 0.4, net VDD (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.8) ; un percage faux = supprimer et reposer) |
| 3 | add_via | `{"net": "VDD", "position": {"x": 167.075, "y": 99.075, "unit": "mm"}}` | reponse : size 0.8, drill 0.4, net VDD (sinon : lire l uuid du via a cette position dans le fichier et modify_trace(traceUuid, width=0.8) ; un percage faux = supprimer et reposer) |
| 4 | set_design_rules | `{"viaDiameter": 0.7, "viaDrill": 0.3}` | retour a 0,7/0,3 |

#### S2-04-01 — Pistes re-tendues et raccords des TP (independants ; largeur finale directement) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : 1 segment par appel (extremites exactes) ; apres le dernier lot : drc_copie.py 0 non connecte, 0 via_dangling, 0 track_dangling

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | route_trace | `{"start": {"x": 152.0, "y": 88.1, "unit": "mm"}, "end": {"x": 152.805, "y": 87.357, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DIR"}` | segment DIR F.Cu 0.508 re-tendu (remplace d47d8281) |
| 2 | route_trace | `{"start": {"x": 154.9, "y": 87.5, "unit": "mm"}, "end": {"x": 152.805, "y": 87.357, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "DIR"}` | segment DIR B.Cu 0.508 re-tendu (remplace 88ec7d45) |
| 3 | route_trace | `{"start": {"x": 151.8, "y": 84.8, "unit": "mm"}, "end": {"x": 160.635, "y": 84.886, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "AUX4"}` | segment AUX4 F.Cu 0.508 re-tendu (remplace c1decf42) |
| 4 | route_trace | `{"start": {"x": 161.6, "y": 86.0, "unit": "mm"}, "end": {"x": 160.635, "y": 84.886, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "AUX4"}` | segment AUX4 B.Cu 0.508 re-tendu (remplace 0cad56be) |
| 5 | route_trace | `{"start": {"x": 146.0, "y": 110.1, "unit": "mm"}, "end": {"x": 144.9, "y": 109.275, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 4c60e682) |
| 6 | route_trace | `{"start": {"x": 144.8, "y": 79.5, "unit": "mm"}, "end": {"x": 144.0, "y": 80.125, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "RS485_B"}` | segment RS485_B F.Cu 0.508 re-tendu (remplace a91a665e) |
| 7 | route_trace | `{"start": {"x": 140.4, "y": 83.9, "unit": "mm"}, "end": {"x": 144.0, "y": 80.125, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "RS485_B"}` | segment RS485_B B.Cu 0.508 re-tendu (remplace 13f9056c) |
| 8 | route_trace | `{"start": {"x": 130.6, "y": 112.0, "unit": "mm"}, "end": {"x": 129.25, "y": 111.225, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 62ace9a8) |
| 9 | route_trace | `{"start": {"x": 147.9, "y": 108.9, "unit": "mm"}, "end": {"x": 147.708, "y": 109.661, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "VDD"}` | segment VDD F.Cu 0.508 re-tendu (remplace 94f02b86) |
| 10 | route_trace | `{"start": {"x": 147.6375, "y": 110.8, "unit": "mm"}, "end": {"x": 147.708, "y": 109.661, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "VDD"}` | segment VDD B.Cu 0.508 re-tendu (remplace 5832057c) |
| 11 | route_trace | `{"start": {"x": 144.0, "y": 108.8, "unit": "mm"}, "end": {"x": 144.493, "y": 108.552, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace b76d9d3e) |
| 12 | route_trace | `{"start": {"x": 149.15, "y": 88.6, "unit": "mm"}, "end": {"x": 148.74, "y": 89.65, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 133b058c) |
| 13 | route_trace | `{"start": {"x": 143.4, "y": 95.4, "unit": "mm"}, "end": {"x": 143.247, "y": 89.671, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | segment GND F.Cu 0.508 re-tendu (remplace e01eaa68) |
| 14 | route_trace | `{"start": {"x": 142.1, "y": 89.5625, "unit": "mm"}, "end": {"x": 143.247, "y": 89.671, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 0799f191) |
| 15 | route_trace | `{"start": {"x": 147.2, "y": 97.1, "unit": "mm"}, "end": {"x": 152.525, "y": 91.875, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "AUX3"}` | segment AUX3 F.Cu 0.508 re-tendu (remplace 1050735b) |
| 16 | route_trace | `{"start": {"x": 152.7, "y": 93.5, "unit": "mm"}, "end": {"x": 152.525, "y": 91.875, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "AUX3"}` | segment AUX3 B.Cu 0.508 re-tendu (remplace 0cca65c0) |
| 17 | route_trace | `{"start": {"x": 135.0, "y": 109.6, "unit": "mm"}, "end": {"x": 131.35, "y": 106.1, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | segment GND F.Cu 0.508 re-tendu (remplace 1bfa8b7b) |
| 18 | route_trace | `{"start": {"x": 131.1, "y": 105.7, "unit": "mm"}, "end": {"x": 131.35, "y": 106.1, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 33194422) |
| 19 | route_trace | `{"start": {"x": 142.7, "y": 87.0, "unit": "mm"}, "end": {"x": 145.3, "y": 87.125, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "RS485_B"}` | segment RS485_B F.Cu 0.508 re-tendu (remplace 393cc5eb) |
| 20 | route_trace | `{"start": {"x": 145.8, "y": 87.5, "unit": "mm"}, "end": {"x": 145.3, "y": 87.125, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "RS485_B"}` | segment RS485_B B.Cu 0.508 re-tendu (remplace 88a43682) |

#### S2-04-02 — Pistes re-tendues et raccords des TP (independants ; largeur finale directement) (parallele : oui, 15 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : 1 segment par appel (extremites exactes) ; apres le dernier lot : drc_copie.py 0 non connecte, 0 via_dangling, 0 track_dangling

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | route_trace | `{"start": {"x": 146.6, "y": 94.8, "unit": "mm"}, "end": {"x": 146.675, "y": 95.825, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "RX1"}` | segment RX1 F.Cu 0.508 re-tendu (remplace 2cf780a2) |
| 2 | route_trace | `{"start": {"x": 147.3, "y": 97.0, "unit": "mm"}, "end": {"x": 146.675, "y": 95.825, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "RX1"}` | segment RX1 B.Cu 0.508 re-tendu (remplace b11bc916) |
| 3 | route_trace | `{"start": {"x": 172.6, "y": 103.3, "unit": "mm"}, "end": {"x": 174.903, "y": 103.326, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 8513b35e) |
| 4 | route_trace | `{"start": {"x": 152.6, "y": 107.5625, "unit": "mm"}, "end": {"x": 153.209, "y": 106.392, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace e4ffcbf7) |
| 5 | route_trace | `{"start": {"x": 182.8, "y": 105.8, "unit": "mm"}, "end": {"x": 183.975, "y": 105.425, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 0b464971) |
| 6 | route_trace | `{"start": {"x": 171.3, "y": 94.9, "unit": "mm"}, "end": {"x": 167.075, "y": 99.075, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "VDD"}` | segment VDD F.Cu 0.508 re-tendu (remplace 4c7a6602) |
| 7 | route_trace | `{"start": {"x": 164.7, "y": 101.5, "unit": "mm"}, "end": {"x": 167.075, "y": 99.075, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "VDD"}` | segment VDD B.Cu 0.508 re-tendu (remplace b84134f5) |
| 8 | route_trace | `{"start": {"x": 156.1, "y": 86.1, "unit": "mm"}, "end": {"x": 152.95, "y": 86.1, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 0d9955a5) |
| 9 | route_trace | `{"start": {"x": 135.0, "y": 109.6, "unit": "mm"}, "end": {"x": 145.625, "y": 109.65, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | segment GND F.Cu 0.508 re-tendu (remplace b4884b58) |
| 10 | route_trace | `{"start": {"x": 145.5625, "y": 110.8, "unit": "mm"}, "end": {"x": 145.625, "y": 109.65, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 83849070) |
| 11 | route_trace | `{"start": {"x": 144.9, "y": 129.7, "unit": "mm"}, "end": {"x": 137.2, "y": 128.15, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "GND"}` | segment GND B.Cu 0.508 re-tendu (remplace 68ba2e64) |
| 12 | route_trace | `{"start": {"x": 132.6, "y": 127.6, "unit": "mm"}, "end": {"x": 132.6, "y": 130.0, "unit": "mm"}, "layer": "F.Cu", "width": 1.27, "net": "+48V"}` | TP6 : moitie de cff5e279 coupee au centre de TP6 |
| 13 | route_trace | `{"start": {"x": 132.6, "y": 139.1, "unit": "mm"}, "end": {"x": 132.6, "y": 130.0, "unit": "mm"}, "layer": "F.Cu", "width": 1.0, "net": "+48V"}` | TP6 : moitie de cff5e279 coupee au centre de TP6 |
| 14 | route_trace | `{"start": {"x": 177.5, "y": 119.25, "unit": "mm"}, "end": {"x": 174.4, "y": 119.25, "unit": "mm"}, "layer": "B.Cu", "width": 1.27, "net": "+12V"}` | TP7 : raccord du TP7 |
| 15 | route_trace | `{"start": {"x": 171.0, "y": 90.0, "unit": "mm"}, "end": {"x": 174.8, "y": 90.3, "unit": "mm"}, "layer": "F.Cu", "width": 1.27, "net": "VBUS"}` | TP8 : raccord du TP8 |

#### S2-05-01 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "04439c70-9bff-43bd-a3e3-e572bd171e2d", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 2 | modify_trace | `{"traceUuid": "05f3c27d-7588-4914-b338-1fba77213468", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 3 | modify_trace | `{"traceUuid": "09b79e07-7fe8-43b2-a649-184f3b3b8e7b", "width": 1.27}` | +12V_LOC F.Cu : 1.0 -> 1.27 |
| 4 | modify_trace | `{"traceUuid": "0dd4f7d8-db51-4f0f-9236-b7fbcc19da07", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 5 | modify_trace | `{"traceUuid": "0e28624d-029b-466e-a3a8-34b3d61f33d1", "width": 1.27}` | +48V_IN B.Cu : 1.0 -> 1.27 |
| 6 | modify_trace | `{"traceUuid": "0fac60f4-040f-4a77-9719-0432359d9795", "width": 1.27}` | GND_BAT F.Cu : 1.0 -> 1.27 |
| 7 | modify_trace | `{"traceUuid": "1ac8d08a-f01c-4344-917b-85d957939810", "width": 1.27}` | +48V_F B.Cu : 1.0 -> 1.27 |
| 8 | modify_trace | `{"traceUuid": "21ee0480-d844-40dc-8998-99eb9355bcfd", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 9 | modify_trace | `{"traceUuid": "23370735-7450-47da-882c-ffa6f3ee5dae", "width": 1.27}` | +48V_F B.Cu : 1.0 -> 1.27 |
| 10 | modify_trace | `{"traceUuid": "366f0efd-1ab8-4223-8d47-e5e148393c2b", "width": 1.27}` | GND_BAT F.Cu : 1.0 -> 1.27 |
| 11 | modify_trace | `{"traceUuid": "38b2b808-cb32-40ea-9f60-c86d6da3c189", "width": 1.27}` | +12V_LOC B.Cu : 1.0 -> 1.27 |
| 12 | modify_trace | `{"traceUuid": "3a4350b0-269e-4f0f-9909-43f57a80180e", "width": 1.27}` | +48V B.Cu : 1.0 -> 1.27 |
| 13 | modify_trace | `{"traceUuid": "3d6f81c8-2351-4f7b-a711-25cd09c55c84", "width": 1.27}` | +48V F.Cu : 1.0 -> 1.27 |
| 14 | modify_trace | `{"traceUuid": "3e38553d-7dfe-4dcd-9462-47cd9a5fde9c", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 15 | modify_trace | `{"traceUuid": "3f629382-3a4a-424c-acd7-7da1f979b584", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 16 | modify_trace | `{"traceUuid": "49831600-2b06-419a-bfdd-2700d63c9c2b", "width": 1.27}` | +12V F.Cu : 1.0 -> 1.27 |
| 17 | modify_trace | `{"traceUuid": "4e525026-146b-4124-8f80-64fbf5cb931f", "width": 1.27}` | +48V B.Cu : 1.0 -> 1.27 |
| 18 | modify_trace | `{"traceUuid": "55e3eb71-4aa5-4e23-9e25-006b782a431f", "width": 1.27}` | +12V F.Cu : 1.0 -> 1.27 |
| 19 | modify_trace | `{"traceUuid": "5da732af-03d6-4776-9b9c-8561a95099cc", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 20 | modify_trace | `{"traceUuid": "5f29c44b-5dcb-4667-907d-5ceef3ffe0b4", "width": 1.27}` | +12V B.Cu : 1.0 -> 1.27 |

#### S2-05-02 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "61c4321b-aa48-41a2-a36d-fd4456163218", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 2 | modify_trace | `{"traceUuid": "62528d6b-1b4f-420c-a73d-4d3b4268d735", "width": 1.27}` | GND_BAT F.Cu : 1.0 -> 1.27 |
| 3 | modify_trace | `{"traceUuid": "629fb4c4-bb8c-4ede-97fa-b1caecca0e5d", "width": 1.27}` | +48V F.Cu : 1.0 -> 1.27 |
| 4 | modify_trace | `{"traceUuid": "63d0b245-3cbe-45af-8823-e29f1a66adac", "width": 1.27}` | +48V_IN B.Cu : 1.0 -> 1.27 |
| 5 | modify_trace | `{"traceUuid": "66d5484d-dbfd-40c4-8886-09f46684c6a7", "width": 1.27}` | +48V B.Cu : 1.0 -> 1.27 |
| 6 | modify_trace | `{"traceUuid": "67b3c09c-c365-4d8d-bbb9-5fd6c4f2d558", "width": 1.27}` | GND_BAT B.Cu : 1.0 -> 1.27 |
| 7 | modify_trace | `{"traceUuid": "692a9317-74f8-4608-8014-0692aadc6f29", "width": 1.27}` | +48V_IN B.Cu : 1.0 -> 1.27 |
| 8 | modify_trace | `{"traceUuid": "730a3204-4449-4dd1-be45-78cf0ddc6e84", "width": 1.27}` | +12V B.Cu : 1.0 -> 1.27 |
| 9 | modify_trace | `{"traceUuid": "7fe1b386-dd26-40ce-bd71-9a76ec6ae35f", "width": 1.27}` | GND_BAT B.Cu : 1.0 -> 1.27 |
| 10 | modify_trace | `{"traceUuid": "8115670e-7b40-465d-bd58-4aebccd1f69d", "width": 1.27}` | VBUS F.Cu : 1.0 -> 1.27 |
| 11 | modify_trace | `{"traceUuid": "8c1ab768-c65a-4ede-96a4-264527d93fb6", "width": 1.27}` | +12V_LOC B.Cu : 1.0 -> 1.27 |
| 12 | modify_trace | `{"traceUuid": "8dfdc689-b929-4ea0-b465-2a2b2eee5832", "width": 1.27}` | VBUS B.Cu : 1.0 -> 1.27 |
| 13 | modify_trace | `{"traceUuid": "8e03c87e-f6b6-40db-b82f-6c8916cef6e7", "width": 1.27}` | +48V F.Cu : 1.0 -> 1.27 |
| 14 | modify_trace | `{"traceUuid": "8ec5e777-0d34-43ef-910d-be4d0338a342", "width": 1.27}` | GND_BAT F.Cu : 1.0 -> 1.27 |
| 15 | modify_trace | `{"traceUuid": "91ca0031-7d12-45f7-9369-7655dacbf485", "width": 1.27}` | GND_BAT B.Cu : 1.0 -> 1.27 |
| 16 | modify_trace | `{"traceUuid": "94d82b3e-b020-4d37-b116-e7ab969f7db1", "width": 1.27}` | +48V_F B.Cu : 1.0 -> 1.27 |
| 17 | modify_trace | `{"traceUuid": "98b7d7d3-a931-4712-822b-82c12490b62a", "width": 1.27}` | +48V B.Cu : 1.0 -> 1.27 |
| 18 | modify_trace | `{"traceUuid": "a014b35b-8840-443c-85f9-426bd8aef462", "width": 1.27}` | GND_BAT B.Cu : 1.0 -> 1.27 |
| 19 | modify_trace | `{"traceUuid": "aad1ff6e-b7e2-4384-b4ea-aa9fe8b5db38", "width": 1.27}` | +48V F.Cu : 1.0 -> 1.27 |
| 20 | modify_trace | `{"traceUuid": "abb17bc8-72e4-43a1-9e9a-41134952d2d0", "width": 1.27}` | +48V F.Cu : 1.0 -> 1.27 |

#### S2-05-03 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "b65076f2-de35-43b8-9f14-b603244006f3", "width": 1.27}` | +12V_LOC B.Cu : 1.0 -> 1.27 |
| 2 | modify_trace | `{"traceUuid": "b7439ffe-2abf-4de8-905e-96a9431a07e7", "width": 1.27}` | +48V_F B.Cu : 1.0 -> 1.27 |
| 3 | modify_trace | `{"traceUuid": "c287e6c2-fe46-4049-9118-9eb32023b778", "width": 1.27}` | +12V B.Cu : 1.0 -> 1.27 |
| 4 | modify_trace | `{"traceUuid": "c69fa25b-1990-49bd-86ad-4b4143ac0ba9", "width": 1.27}` | +12V_LOC B.Cu : 1.0 -> 1.27 |
| 5 | modify_trace | `{"traceUuid": "c7e23961-1470-43c0-ac78-f17c86060089", "width": 1.27}` | GND_BAT B.Cu : 1.0 -> 1.27 |
| 6 | modify_trace | `{"traceUuid": "c94abbc9-ec24-4587-93b4-6b79f1e51380", "width": 1.27}` | +12V B.Cu : 1.0 -> 1.27 |
| 7 | modify_trace | `{"traceUuid": "cd41023c-ac80-42dc-8a21-63f9890afe3c", "width": 1.27}` | +12V B.Cu : 1.0 -> 1.27 |
| 8 | modify_trace | `{"traceUuid": "d0457b5c-76df-480e-9fdd-b7d8f8d1da48", "width": 1.27}` | GND_BAT B.Cu : 1.0 -> 1.27 |
| 9 | modify_trace | `{"traceUuid": "d53748a4-fde4-4058-9f65-85f560d44b79", "width": 1.27}` | +12V F.Cu : 1.0 -> 1.27 |
| 10 | modify_trace | `{"traceUuid": "dba66995-246b-4272-8aea-59673c3341d4", "width": 1.27}` | +48V B.Cu : 1.0 -> 1.27 |
| 11 | modify_trace | `{"traceUuid": "dbcc2d2c-8d29-4365-b539-a1f86bf55028", "width": 1.27}` | GND_BAT B.Cu : 1.0 -> 1.27 |
| 12 | modify_trace | `{"traceUuid": "de8afaef-3150-444d-8050-ed150a956f70", "width": 1.27}` | +48V_F B.Cu : 1.0 -> 1.27 |
| 13 | modify_trace | `{"traceUuid": "e651047f-c565-47c2-abab-471c27bd2e2f", "width": 1.27}` | +12V F.Cu : 1.0 -> 1.27 |
| 14 | modify_trace | `{"traceUuid": "f9823fc7-2ffc-4c94-9085-a7ae54032385", "width": 1.27}` | +48V B.Cu : 1.0 -> 1.27 |
| 15 | modify_trace | `{"traceUuid": "fa62569d-a255-44ce-9513-1abc03b5ff08", "width": 1.27}` | +48V_IN B.Cu : 1.0 -> 1.27 |
| 16 | modify_trace | `{"traceUuid": "fc238d31-a371-4e83-9947-a3f470d46a41", "width": 1.27}` | +12V_LOC B.Cu : 1.0 -> 1.27 |
| 17 | modify_trace | `{"traceUuid": "00061c58-fcd5-4b66-b561-6b38eb6d1156", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "003cd593-ee4c-4c68-8f71-0b2a4886ce94", "width": 0.508}` | Net-(U1-Y4) B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "003fcd9f-3bc1-45df-b702-0370f3324ca7", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "007570b7-3cec-4a12-8672-3d4ae356fee1", "width": 0.508}` | AUX3 B.Cu : 0.3 -> 0.508 |

#### S2-05-04 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "00bed5a5-1834-432d-906d-9d478bbafcbe", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "011e1283-636b-481e-a0d6-ba79ea490d94", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "0131913d-df95-4c80-a5c7-9c5c237881a7", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "0161af82-8e90-42e7-8709-62a69df2279f", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "01ec69f0-4cbb-4dd7-bcd9-301684d1053c", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "02a23559-05ea-44eb-a476-53546ef48ed8", "width": 0.508}` | AUX3 B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "036b7db6-654d-463f-a6d1-5b0271c4c690", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "047c6e70-36b7-40c2-adfc-9a8162c5acb3", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "058cce71-3e77-4f01-b4ac-b22d7942a051", "width": 0.508}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "069d9ae2-4e99-48e7-8618-bee45f4e58a4", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "081b4f22-c215-4a62-ba75-4370f446519e", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "08886ba3-8952-4bcd-9b1f-93c5ea569396", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "090aee82-fd56-429d-b25e-4e4f2dad9ae3", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "09dda8a1-bbba-4328-81a5-688ea343a5c9", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "0a41e924-f799-4cc1-9042-20f6a7ea4fe1", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "0a57ae29-d73e-41e7-af70-12be6030ffaa", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "0a89a940-7fbe-48bd-8986-ba6b3db91457", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "0ab58f0e-3cc3-460c-bca8-da953c976b21", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "0acff6b6-a963-43de-8a7f-fec525f5a9c7", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "0b9c14d4-6106-4e24-b195-bdbf98839436", "width": 0.508}` | Net-(U1-Y5) B.Cu : 0.3 -> 0.508 |

#### S2-05-05 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "0bb0e715-23db-4998-9204-1ea1adfb5852", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "0c1596b6-9fc6-455a-9847-96abdb81462b", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "0c211eab-5781-44b6-b040-95460e71da7b", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "0c29c1fa-d1d0-4466-87fa-7ef9372c3d57", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "0d1a935e-d43f-414f-a75d-50d249179d45", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "0e0654cb-04f1-46b0-a2b5-6b5cfc5ddde6", "width": 0.508}` | Net-(U1-Y3) B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "0e7e73cb-3afb-42ef-b35b-9429ed8fb9a8", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "0e7fd965-1267-406a-bb61-a6bdb78f9e9a", "width": 0.508}` | GND B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "0f3080c1-bbdd-45b2-be81-3ab5e4e38d79", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "0f62ca02-1d6f-4843-813a-3e7d14635584", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "10dd505b-c0cc-4bdd-a0a7-e09aeab1b177", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "10e3d919-bf88-44a5-addc-0b6bf2c79826", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "1174b72f-a840-4f77-be11-1547865a43b4", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "140ec953-a11b-4392-982b-71bda133fa77", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "145ac7c6-44f9-44a0-b996-7790c2aecdb1", "width": 0.508}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "1488b874-4112-410b-a2d5-b95b2eeee3bf", "width": 0.508}` | Net-(U1-Y4) B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "159fd13a-57c5-423b-8579-542a7ecd06d6", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "164788cd-f0f0-4b6e-9663-ae98b636f941", "width": 0.508}` | STR F.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "16c0f163-e861-4489-8474-47bff2024cf7", "width": 0.508}` | Net-(J7-Pin_1) F.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "16e52dc4-0d86-4761-a948-13330c16aa0e", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |

#### S2-05-06 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "17b68f0d-fdf9-4baf-946c-dadce390db23", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "17c59444-7eb7-4edb-8dca-611a6a548d08", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "196ee90a-b868-46ae-9b39-1253d9e7a092", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "19b2196d-d820-4ab6-ad8a-3188882a2907", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "19c7cbe1-ab01-4105-bd1f-4ce72100a816", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "19ea9933-f8f8-487a-b9d3-f0d875e87d52", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "1a9ae6c8-6bc4-445a-9c8e-a8d5d913002a", "width": 0.508}` | AUX3 B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "1b364b0f-80c7-4b79-9470-aeffe5fd5c6e", "width": 0.508}` | TX1 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "1b80d318-8afc-44cf-8155-619a0dd40efc", "width": 0.508}` | Net-(U1-Y2) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "1c596cf7-4c6d-4a30-accc-dba1ceebc5fe", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "1ca4b84c-9812-4436-bd5d-7d69e5472f92", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "1e811606-8da6-4d6e-93b3-f7ac14195fa8", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "1f59431e-c028-44db-9b04-2d0c9ced6b31", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "1f89b855-f490-4bbd-bae9-f87446d8a138", "width": 0.508}` | AUX3 F.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "1fc4bf45-02a5-465f-9663-115a54dec969", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "1ff7fc4a-96c1-4b84-8e31-fc258b23641a", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "2054abaa-65d2-442e-a302-71a371671cdf", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "22724eff-3c26-4feb-b19e-d76bf83bfb06", "width": 0.508}` | Net-(J4-Pin_1) B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "23a984de-4bcb-41bc-8f43-b6e311a32d1f", "width": 0.508}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "23c4ec1a-823b-4ffb-b73f-257990972cec", "width": 0.508}` | Net-(J4-Pin_1) F.Cu : 0.3 -> 0.508 |

#### S2-05-07 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "241365ac-c05f-4c5c-b2da-db7beb886a38", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "242ae107-0a48-4a9a-914c-da6684f96ee5", "width": 0.508}` | RS485_B F.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "24cc564c-5e6a-40fd-9dcb-7853c8417d4a", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "24d7db7c-7a0d-49f6-b235-ee8f576b3af9", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "25d078d2-30bb-4906-a0f3-4b56a41d1033", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "2797b4e6-ed5d-49dd-8425-c8a6651b56fb", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "27ac25a7-dec8-4cf9-8eeb-d3f6997d9b45", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "28205170-0034-4a95-b22f-712a1a236a74", "width": 0.508}` | AUX3 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "284a35db-5a41-47bb-a1f5-991c4f0a18eb", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "288b8a95-7510-4a12-80dc-a22b20e0df1b", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "28c8af90-9c97-4613-abab-6def5ef9924d", "width": 0.508}` | Net-(J8-Pin_1) F.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "29b90dea-4dcf-4670-bed4-7c9aa0c49314", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "29f3217c-ce54-4115-bc14-4c5c45340135", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "2a657eba-af1f-4a63-8c43-383a15e27f59", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "2a83eae8-c837-435f-b542-448d1ca62470", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "2ab22ad9-ad13-48ba-8327-db6578e9addf", "width": 0.508}` | {slash}MCLR B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "2acde78b-76af-4d28-960d-e37503f1e3e8", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "2b29ab88-fb53-4aff-9996-8077a22ec30b", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "30a4db3b-ff3a-4ba4-a239-8ca71456bd8f", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "3113d05d-4869-40c9-b5ab-8bbf9c13b718", "width": 0.508}` | STR F.Cu : 0.3 -> 0.508 |

#### S2-05-08 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "317935e5-f29f-4a51-86dd-a38af78f890c", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "31e5d1eb-dccc-40dd-9b9a-dcd035c2cd75", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "32f8ff04-59c5-4352-a648-aa8c4312befb", "width": 0.508}` | TX1 B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "33864e8b-a3c0-4215-ba99-eed688f9ef19", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "34cd74c7-b01c-4b9c-a4ae-54538b7cdfc9", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "3544cdfd-5f1d-437c-a60e-7cfbc942020a", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "355b2102-ce84-4e64-a78c-8b8b342fa2a1", "width": 0.508}` | STR F.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "37089574-4a89-4bdb-a6d4-aa199c488fc7", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "383dcda6-808e-434f-810e-fa138bb6767b", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "3904383b-0b0f-4f01-8d5b-107a980d7e33", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "3990fd58-eb7a-4a5a-98a9-853191c14e2d", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "3b00ce11-5948-46f0-99b4-cd08410805de", "width": 0.508}` | Net-(J5-Pin_1) F.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "3bd94d3c-3f35-4931-85e9-0c582f6ea518", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "3cef8d7e-fa25-41ac-8cbd-c282a67a72b1", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "3d1be130-4812-4378-b964-43bf4fede4fe", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "3f76f753-45bd-4b1a-b39d-564d57eda208", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "3fa17c1c-85ac-426b-a0fe-230fb03cb90a", "width": 0.508}` | DIR F.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "402162a7-8428-4aa2-ad4f-2bcb569a3f14", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "40d6ec9a-9cec-45d6-bd6f-0250808e782b", "width": 0.508}` | AUX3 F.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "40df828b-85ac-49c2-bc58-2c8b9e440d87", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |

#### S2-05-09 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "411f1e0d-6924-4081-9227-911a5159dfcb", "width": 0.508}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "428d100a-1950-4776-967c-04e07ae5055f", "width": 0.508}` | RX1 B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "42efa915-4ecc-4e66-9690-161bb45024ae", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "437dd7ac-fa0e-4623-a50e-52e0b62a5be3", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "44110350-1f6b-49f3-a7fe-6322c635449e", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "44423604-2604-4310-b869-44f7cbcd2e31", "width": 0.508}` | Net-(U1-Y2) B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "4521d455-5b53-4e4e-9eb3-918399b88f46", "width": 0.508}` | Net-(D1-A) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "45512ecc-59dc-4af4-bc68-f280e0f327da", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "45562ab8-ba46-48ec-bfb8-652f743a4647", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "45c5865b-3d8b-471b-8c2a-b39a11ba470f", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "474411b8-3ac6-4036-a3ab-3f0af42c058a", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "4766d2ea-8f22-4528-ba03-5a0f34ba73e9", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "476a83cc-c39e-4903-b68d-1adcc5cfb08b", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "47e8125e-4073-4518-ab16-d0d4e3688d31", "width": 0.508}` | VDD F.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "481291c3-4f87-4935-bcca-bb3540767af0", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "486885d8-27fc-4a8e-b748-10ec8b4ebb1a", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "49107c77-3b16-4e57-95d5-be6ebd4e2b5c", "width": 0.508}` | {slash}MCLR B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "4972999f-57db-4dfe-9c95-8d0fe6f0978b", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "49dc0588-66b3-4855-81bf-3e7dc30df2bd", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "49ddd0be-9dfa-4b40-9296-4573bc2a973d", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |

#### S2-05-10 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "4b285cfd-b688-4260-87b3-d3d6b6fbe812", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "4b4f71b4-871c-4aba-bd51-04b9a48721f6", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "4b6506c6-0d76-4f4c-811b-3d9fea76170c", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "4b7d24d2-bbed-418c-b9eb-c2c714fe7ae6", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "4cc1d68d-16ca-4f16-bfab-30797e088d87", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "4d68fb13-9f59-46d4-a999-1cbaf5cb602b", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "4db14835-e3cc-4507-8be2-c32d57f4f246", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "4df316d3-2ab5-4595-9f65-ae577c54273e", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "4e200af3-54d7-4654-97cb-12770fff7648", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "50531e2e-2040-4515-b97f-877a186066f2", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "52105bb0-2f48-4f23-b5f0-134889046aee", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "52cf2b09-ccaf-4245-8216-375220f8ac40", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "53178f95-830a-4ca6-a9cc-2371fe296dd9", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "537cab38-80df-445c-94e0-4425f6141393", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "550e4d84-7989-4363-9edb-e658248efdd2", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "562a2a08-54cc-4657-84ac-98e73b8af040", "width": 0.508}` | Net-(U1-Y5) B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "590fa8e7-6227-476e-8e9f-3eca4e2b030e", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "5952fc05-4e2c-4b5e-99fc-9b63ea8dddb0", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "5a93b59d-ffc1-4bcf-84f2-92c4697ed378", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "5a93e836-b6a8-4b4c-a63f-00d8714937fa", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |

#### S2-05-11 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "5abaa669-3c68-4d3e-8708-275b11f6b7f9", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "5b023973-c00a-404f-889c-9ea71e105415", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "5b976517-0a28-4479-8659-cf99a451aef7", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "5bedb730-1924-46f8-b01d-6b145a696d9b", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "5cf3e57d-264b-4e2c-9bdf-8d719e840002", "width": 0.508}` | TX1 B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "5d574000-9427-43c7-b200-35411eebaed1", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "5d6804dc-c2de-41c9-bcbb-131d91853825", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "5d8b16b8-a228-4d47-92d3-022d4878c4b7", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "5e16bf2c-c002-4be3-a564-20dda0ca88d1", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "5ef859b6-a2c1-4406-ae0e-15e95bc94286", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "5ff93bf9-4fc6-497f-af5e-06af605bbc87", "width": 0.508}` | RX1 B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "60451141-bcc5-4679-869f-de770833c4ca", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "6045bdd9-3028-451e-bb91-a3aa113d40f7", "width": 0.508}` | AUX4 B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "60510d8b-bcd5-42c7-a318-218347451979", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "60d4f48b-848e-4197-a16e-611017a5026f", "width": 0.508}` | Net-(J5-Pin_1) B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "60ebdde1-3b42-44d2-9fb6-afbdda724b9a", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "6138ff01-7c46-49af-942f-e8a2d5e7bdc5", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "61c08adb-4f67-4aea-a9f0-a615d3e003ac", "width": 0.508}` | Net-(J5-Pin_1) B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "6209de7e-1d0b-4171-b7de-f806eaac2646", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "62315b4f-3564-464c-a76c-ec09abf7336f", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |

#### S2-05-12 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "624a4d2c-0867-472a-8682-b3c2456aee65", "width": 0.508}` | Net-(U1-Y5) B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "627b2b10-1422-4e80-a9a2-43e6e6d44216", "width": 0.508}` | Net-(U1-Y3) B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "62b4277b-16e8-49a3-bcef-53bc98740d78", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "62f59c6a-9640-464d-9ddd-eec9526a526e", "width": 0.508}` | RX1 B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "63d88685-a946-4942-9ead-582b2a37bd1d", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "63f7fcc7-156e-4268-b391-4db4be5fb07c", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "64277fd1-fdab-4a45-b50c-203756b853ac", "width": 0.508}` | Net-(J4-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "649ba18a-fe7f-4bfc-96b6-afbe85cefc26", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "650d0f53-018c-478e-8476-a6f750b67a43", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "65111bd7-6d5a-48f6-98e3-c7f066cc1222", "width": 0.508}` | GND B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "659bef1a-f076-409e-baac-1535ec366fdb", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "6627353e-8691-4516-919d-fb13aabaf6e6", "width": 0.508}` | Net-(U1-Y0) B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "67aa72ec-3d6c-4375-83cf-31e683cf0703", "width": 0.508}` | Net-(J5-Pin_1) F.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "6882bcf2-2044-4ab0-830a-258c3465f0dd", "width": 0.508}` | Net-(U1-Y4) B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "68c3aa40-9bf1-4538-b9ef-27fcd7bfd257", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "6916aa17-4cf5-4d5d-a293-3cd669156129", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "69fad637-f82e-4a01-bd98-aa47c317ad71", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "6a4c9e92-e37e-4871-9f41-9652a2a6599f", "width": 0.508}` | Net-(J4-Pin_1) F.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "6a5b8c42-5e8c-4f1d-af92-38e48ab5e7eb", "width": 0.508}` | RS485_A F.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "6be52a8d-f929-481c-8328-a70e165aa9b5", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |

#### S2-05-13 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "6cbe73a8-08bd-477c-97ac-a19947700373", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "6dc27aef-3515-4457-bcbe-abe5acf3fdd1", "width": 0.508}` | AUX3 B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "6dd37c31-693e-4721-ba25-a6aaa1a57cf6", "width": 0.508}` | DIR F.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "6e2012cd-6b1c-43c0-9f84-e961a1b90d76", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "6e9b405b-163a-48e9-87ef-56ea7c379eb4", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "6ea36cf3-d701-4ea3-99be-bd7b4209f55b", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "6ede2eaf-9e9b-4607-9855-0dbbae9cb1ac", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "6ee75925-f196-4a3f-90d5-c1229668715b", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "6fb04ddd-ba92-4fbd-a3d8-c95d5285f24d", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "6fbcb3a8-e6cb-4244-8005-2eabaa6c98b4", "width": 0.508}` | AUX3 B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "7096b363-a122-4ceb-a8c9-0941e2e32eec", "width": 0.508}` | RS485_B F.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "723cabd7-22a8-45be-b1ba-2a78699f1d36", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "726efa53-be1a-4523-94d3-4f8df71e946c", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "738efa0b-389d-4fa4-b0af-a4c19c184ada", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "74ea2d9c-5add-40ee-8ef6-6de50e1a6ea4", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "74f01df2-c58d-4c13-903a-3dad9ea9b3fc", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "75051c5b-c8d8-4ebc-8383-e42b7c50004c", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "75a3f687-5e75-4bd1-a4b3-cf514cd68700", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "75d4c6bc-be36-41cc-94ad-3db3c81b48a5", "width": 0.508}` | AUX4 B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "764f39ab-3c95-4ba8-8012-3a6b7482bc28", "width": 0.508}` | Net-(U1-Y3) B.Cu : 0.3 -> 0.508 |

#### S2-05-14 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "76d18f80-e7e0-4af7-8301-ea178b3ad524", "width": 0.508}` | AUX4 B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "78683388-047b-43a6-97fe-4bfb1cbb5c02", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "79c4b80d-0997-4439-93dc-1e2c51311997", "width": 0.508}` | VDD F.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "7a653d38-08c3-4935-973a-ee3a766ed8c0", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "7b1a8809-8f61-4d6b-a1fd-c7371b3d3e6f", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "7b21d3ca-4789-4d50-9ad4-302cd836c5a4", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "7b66714d-7b3d-49eb-a281-615257da2fd2", "width": 0.508}` | GND B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "7c348866-6884-49a5-96e4-3a6de6089ce3", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "7c57f4f0-ee53-4765-8105-2c043fa1be1d", "width": 0.508}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "7d042d68-1b65-4cb2-91cb-602cc44dce8f", "width": 0.508}` | Net-(U1-Y5) B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "7d21ee2f-35a0-4380-aaac-381f27afc3bd", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "7ed10c42-13c8-4dac-989c-72d503ddd349", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "808e9b61-624c-4418-84ee-f1e82eeba98a", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "81513b83-6da2-4277-a4d0-783b308012cc", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "817a5f3b-d296-4562-aaf8-f2dbb788091c", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "819d51ba-d0ec-44fb-9251-5a3de303c2c4", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "81c29fe4-7d22-4afe-b523-c68737256516", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "82111d24-b31c-47c1-b147-431b9cadd622", "width": 0.508}` | Net-(U1-Y1) B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "82bf8e12-6fc8-49f7-bb9b-80f2a8bf8349", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "8356b5e7-aa1b-450c-9024-22d11b79449b", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |

#### S2-05-15 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "848ffbc9-8f07-40ca-b3bc-8c6beff72a80", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "851b21bc-868d-484f-809f-5bc108ed1b35", "width": 0.508}` | Net-(J5-Pin_1) F.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "852030ed-f440-45c8-8de0-a6617c22af42", "width": 0.508}` | RX1 F.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "853a98e2-e535-4e98-8f00-db013189b6e0", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "85554cea-f6df-47e8-a89a-59613bbbaadb", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "85d145aa-10ca-4b04-a026-b04f9712b30c", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "86200573-f67f-4698-a67f-cf31a783a60e", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "874e86d0-3967-44a1-8ed3-1c8eb56479e5", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "88711172-454b-48c1-adee-cf11a5a6cc64", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "88772933-7cb9-4bf8-b82c-06788b05924a", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "88c81803-0733-4434-9cd4-d42b85b7eea7", "width": 0.508}` | RS485_B F.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "88d41b67-8f66-449d-9130-d48b80965b03", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "88f5cdcc-7c49-4707-8efc-f92f395763ec", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "89015347-49df-4196-9426-c136d7734377", "width": 0.508}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "8a3a2f7a-fb2f-4ae9-826f-21466c5fcb31", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "8c75211c-6ea4-43f8-9eb3-885bc6336d73", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "8d95de91-06a8-440f-b1d6-62ba1215318f", "width": 0.508}` | RS485_B F.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "8dac4605-54ea-4ec7-97f6-4358837445c9", "width": 0.508}` | GND B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "8dcd227f-03e4-4947-a30f-484754d90e25", "width": 0.508}` | RX1 B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "8e38d745-da5e-4edc-86c6-fba10e98c007", "width": 0.508}` | Net-(U1-Y5) B.Cu : 0.3 -> 0.508 |

#### S2-05-16 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "8ed565c0-0e04-416b-afa4-8f8de0293ccd", "width": 0.508}` | Net-(J5-Pin_1) B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "8f1ed001-40d1-4e41-a03f-11139ea8452e", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "8f4b59fe-adea-4a6c-afe3-73cfaf787ef1", "width": 0.508}` | {slash}MCLR B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "8fcd59d7-3561-4f84-82a5-503ae01c0b01", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "902664b2-abcd-40d3-8223-1e38e167b4bb", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "9143433f-9748-41b1-82ce-eb284555300d", "width": 0.508}` | Net-(D1-A) B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "920c0e82-2b96-4e6b-abdc-c79cbdc61290", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "930aedb1-2825-44e6-961c-2b6e4f67eb81", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "940963a4-2e5f-4d49-a683-469683fdae69", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "945cd356-6893-43f1-9205-9a649fdfd355", "width": 0.508}` | GND B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "94d7e811-cd41-49ce-a264-8322f29991f8", "width": 0.508}` | Net-(J5-Pin_1) F.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "95e7a719-a652-4a5c-8d68-ca862b1dddec", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "9607e5b3-f79d-4efb-8799-8e5f08d2f079", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "96cabe5b-401b-48e2-b7c7-3a4507df8d54", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "977ab6c5-2950-4227-a693-7f5364fa5250", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "979cd593-e86f-489d-aaa2-b08f1cc54db6", "width": 0.508}` | RS485_A F.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "984bebd3-bae4-4478-a133-c931ed94a54d", "width": 0.508}` | Net-(J4-Pin_1) B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "988189ad-ef1f-46c1-98c8-964518bf17b4", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "98c19a90-6841-461d-a620-3fa9aaba9c04", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "9ac1a21f-4149-4dd6-b6d8-65c46620fb4a", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |

#### S2-05-17 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "9b075b40-e21b-4938-95e3-b814c1be2b2c", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "9b49b924-d0e3-4d02-af0f-487e08c92300", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "9be6bfb8-f9d5-45fd-bcfd-666834f6cac2", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "9c36a053-6ab5-4d7a-9323-31917c32092a", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "9c5d7460-139c-4049-8e3b-44d197296b7a", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "9ddf85b5-6b37-4e2c-908f-f674ae919fc3", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "9e4c5910-7674-4e17-b2b2-b85ff9916940", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "9e7bb741-87ab-4c3e-adfe-9e0ade895fc2", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "9e884799-1f28-4f61-8bb8-e8ec3abbec22", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "9ee6b3b3-711a-4f0c-b9f8-804fe4cac148", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "9fcf7f3a-9c8a-4b33-8cd8-72eeec073b0c", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "a037af86-7ec2-413f-aa79-289fa31dd47d", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "a07e6ab7-169c-42dc-a076-d7bd2f78575e", "width": 0.508}` | AUX4 B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "a0e902bb-2432-4bfe-b7e6-9df781c85e65", "width": 0.508}` | Net-(D1-A) B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "a10e6b72-5f93-4ef9-8cbd-d71ad6b12e83", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "a15491f9-c3b0-4817-bd22-493ef66a2635", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "a1b4e523-1742-4fa4-bd82-266bf0488a9d", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "a1ddd7d1-1b88-4cd9-9309-5b1115df9614", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "a2984352-4ab2-4df2-b1ba-c3f2b14d34d2", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "a36d122b-a61d-4c69-9e4f-3c82bfab54b8", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |

#### S2-05-18 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "a38dbdf1-e5c9-41a3-b6d1-d0e5074335e4", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "a3e4c764-7d13-474f-87b7-2fe28cae2d9c", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "a7063594-b576-4b3b-8a5d-8b345351b9a6", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "a8de26d9-42e0-401b-99e3-b121b2a32cf3", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "a9a8c31b-737a-4911-85dd-d6306379d29f", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "ab40822e-443b-4036-8e87-033dda266b3c", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "ae771539-29a4-457f-bf86-8e03d3cc7358", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "ae7a6638-7eb6-4e31-a20a-127b5d1b115e", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "af4dd566-52e8-4fad-8bcf-de3b13ca2646", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "b0170ac6-93fd-43e3-a0e2-8602ed3c23ca", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "b0255c67-a65e-4c45-b946-f073cfec12e2", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "b236a49a-53ec-416d-b42a-c46cd435f845", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "b3001fe5-1ca6-4020-9d35-06eeff099d7a", "width": 0.508}` | RX1 B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "b3135257-1a0c-44e2-adbe-fa94fe2af741", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "b337ca5d-b70a-42f7-9ac3-47e1c00bab3a", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "b38c90f4-9e9d-4df3-af85-32679bb5cf19", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "b46ea58f-6d72-46b2-a79e-288f549a0a72", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "b5b66e30-8c68-4a74-b881-5992f0623cb8", "width": 0.508}` | TX1 B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "b5b82aa8-0459-4279-885c-909aae59b3f4", "width": 0.508}` | GND B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "b5e54624-83a6-46ac-9954-eed6e374fd57", "width": 0.508}` | Net-(U1-Y0) B.Cu : 0.3 -> 0.508 |

#### S2-05-19 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "b623842a-6682-4394-b181-f7737839f6c1", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "b6dfb343-d171-444a-a8de-10a227adbd11", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "b6ea746a-f086-47a5-b7ed-bf940685fd63", "width": 0.508}` | STR B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "b72d1b6b-4a6d-45f6-a27b-6b74dd0ddefb", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "b76b273a-2a82-4e28-bedd-dc2879c315dd", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "b78b73d4-c0ec-4393-9998-c1ad095f37e5", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "b7c6389d-0568-4810-b97d-13359aacce41", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "b8102440-ea19-486d-806d-fda4994aec5f", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "b93d3a9f-b37d-4347-ade2-842f25ed1a51", "width": 0.508}` | Net-(U1-Y5) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "ba4dd935-30f2-47ed-a7d2-919d5d011956", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "bb254ec7-9460-40d7-98be-36e8333f658a", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "bc3a37f3-1dd5-40cd-8012-2d27a9156858", "width": 0.508}` | GND B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "bcc2b686-dd4f-4389-b6ee-5eecea278934", "width": 0.508}` | Net-(J4-Pin_1) B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "bcd8d2d9-56b6-433a-a2ee-2d0a58436788", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "bcec726e-d6fd-4fac-8d69-a796ebbce3df", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "bd024d16-4a03-4466-b045-5d3811c181f3", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "bdfd2412-ed90-483b-97ff-fe11b374dfc9", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "be74ef2f-830c-4143-92f4-2e1651de7988", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "bf19874b-655e-4131-96b1-2f06f98fa631", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "bf501afa-2cfc-4e53-a610-cee1d2af43c8", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |

#### S2-05-20 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "c0d5039e-7ee4-47a5-ab16-cf3531412a80", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "c1f56656-6f92-413a-a6ff-395f12583db0", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "c373ea67-57b2-41eb-bb96-ea94c81ad9b0", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "c41759dc-4e80-4a7b-b543-434599612fe4", "width": 0.508}` | VDD F.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "c419d231-a68a-4d65-b265-be78be103f71", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "c4227794-746d-48ef-b66e-d05ad5e3b497", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "c50a21ba-e6e9-49a5-b8fc-af712559d951", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "c6ae2831-61d8-4ea9-8043-49d6e8b567d9", "width": 0.508}` | THR B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "c6d89b17-65bc-4c51-b74b-473ec30b9544", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "c7428787-9446-445e-b109-84210d0c6968", "width": 0.508}` | Net-(J5-Pin_1) B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "c8b3ef20-5916-4771-bf8c-d0c3cc34af3d", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "c8f2c092-0a1e-406a-9aaa-a600ffb67053", "width": 0.508}` | Net-(J5-Pin_1) F.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "c93b8692-3b67-45ce-bc92-7ed981458001", "width": 0.508}` | RS485_B F.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "ca279a1c-f99d-40ed-9057-76408b5f8f22", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "ca4f4eee-8ac6-4ab0-8300-906ed91d092f", "width": 0.508}` | OSC1 B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "cc29c86d-100f-4d2a-80af-8de0fe0a7aea", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "cc6e9c3d-c92c-4c99-b572-dcb5ed88545c", "width": 0.508}` | AUX4 B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "ce1c75a8-72ab-4009-85e5-efea6a93d8c4", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "ced87a7d-3651-4494-998f-ffea73148f10", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "ceff95c1-8079-459f-831e-61dad24d0272", "width": 0.508}` | Net-(J5-Pin_1) F.Cu : 0.3 -> 0.508 |

#### S2-05-21 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "cf6eaa1e-31b9-4bab-9d04-14431226a237", "width": 0.508}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "cf73836b-8b2c-4d2b-b2b0-9fa7823d175a", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "cf79d421-405c-4c68-928e-df20af72ddb3", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "d014ec05-9449-46a4-b31c-919915c11e7d", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "d1850269-124b-44d7-ba2a-366d1be43580", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "d262252a-d485-4d28-9ef0-cce8e10fe198", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "d26b8977-9011-4818-a518-ae6c1d9c7162", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "d35b61c7-1ec5-445e-abea-7a7f2ac84a85", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "d3904ee6-4267-4f56-851a-21240e28f0cf", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "d3ca9d09-6b40-4f3f-b513-6eb008761f00", "width": 0.508}` | RS485_B F.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "d3fd2263-3f07-48d3-8f75-4548d58ed03e", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "d4058a3f-636e-4aac-8534-faf1bc518ea3", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "d48c4130-49d0-4c2b-8179-f81327a68cd7", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "d4e74d29-0aa6-4b3b-9b6a-c4fb62a9c57e", "width": 0.508}` | TX1 B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "d53054c3-e8bf-4c11-9e40-78c3d26c6e59", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "d6564f8b-3498-409e-81e5-deef8ae1ccd4", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "d6dee431-4902-4220-b502-a3dd1e841761", "width": 0.508}` | Net-(D1-A) B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "d709108c-07c7-421d-a231-e537aff42278", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "d8028b0a-5b14-453b-89a0-5c3aa5d1e5f1", "width": 0.508}` | AUX2 B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "d98f449e-a74d-4ade-8e2b-a3e763c2513a", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |

#### S2-05-22 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "d9900e7d-82db-4619-96c2-fabbb1d513dc", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "d9964149-94eb-4e75-837a-a90b2b7eaad4", "width": 0.508}` | AUX3 F.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "db795e66-8e31-4b4c-bb70-e26ab0bb59b5", "width": 0.508}` | Net-(U1-Y3) B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "dbcfb8fc-498c-499b-9795-eee8999077b2", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "dc382980-5bc2-4259-b050-a3c3dd103989", "width": 0.508}` | Net-(D1-A) B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "dcc4c2cf-d822-41c3-b735-32959999a062", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "de2c4e6b-c9dc-41c6-9215-a0dd2ac71973", "width": 0.508}` | Net-(J5-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "de3d54b9-c7a1-4fca-bd7a-944ead2526c0", "width": 0.508}` | AUX3 B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "de7fa61b-afb7-40b9-8523-5fa79381ae2a", "width": 0.508}` | Net-(U1-Y0) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "df249aa0-4298-4674-81f4-d689a87da7bc", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "df26773a-6d4c-45e6-b56b-0a1320fa3ff9", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "df695b6f-eec1-412d-aa83-3b2175b34a38", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "df88fb7f-b56f-4ed2-a119-217954a886b8", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "dfc04b83-1990-44c6-822b-77e552255b00", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "e030c73b-1a1f-4ec7-9971-b97394d77904", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "e0b62e2b-5eea-42c7-a8d2-39c1c09aca18", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "e12f136d-7e94-439b-b60f-2ff4d44470a2", "width": 0.508}` | AUX4 F.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "e2195ab9-0377-4a46-a69c-05bb72d73679", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "e2400635-55cd-450c-bc58-9ca26a1e935e", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "e3e7a71d-19e4-4919-bfa6-8255ff18ceb7", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |

#### S2-05-23 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "e49a6787-5703-435d-a0d4-c57dcbc7cd77", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "e4d8475e-f827-4502-89a7-cfae227dd3ae", "width": 0.508}` | Net-(J6-Pin_1) B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "e52854e5-e366-4100-9d05-658ae58750d7", "width": 0.508}` | RS485_B F.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "e5d4c045-801a-4da8-8670-93c414c2116d", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "e79f18e7-4835-4420-bb01-48e4a9a239e1", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "e807f331-5785-4faf-abe3-24f405da2bdc", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "e90fcda0-c7d4-47cb-8d8f-433b11038a4f", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "e9818054-ef46-48d2-9ee0-a1624d1be3ad", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "eadee2ef-a3c0-4da3-bd21-7ec8d30c1fad", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "eaf4bf42-b38f-479b-ab1a-34abab531b2f", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "ebad4d1a-6ce8-44b9-97be-dd31bf2fde5e", "width": 0.508}` | Net-(U1-Y3) B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "ec4af47a-7d8d-4789-bb42-11fae388a2fe", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "ecc6fde1-ff13-4c1c-b4f8-fae94256d782", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "ed1bddfe-6767-4ae6-a362-ad37091ed645", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "edec7f93-d616-4dc4-ae70-ae4e0333b353", "width": 0.508}` | Net-(U1-Y1) B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "edeeb81d-d80d-4b26-905e-ab3d71444a04", "width": 0.508}` | VDD F.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "ee91bd64-bb8f-41b3-8e7f-5772caa4c7f6", "width": 0.508}` | Net-(U1-Y3) B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "efedfc9f-3513-40ad-8ade-5b0128429b8f", "width": 0.508}` | Net-(J7-Pin_1) B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "f0739797-1e97-403b-8a83-e1c231c0239e", "width": 0.508}` | RS485_A F.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "f0d6a543-2af0-4774-bd23-729998cd1827", "width": 0.508}` | Net-(J4-Pin_1) B.Cu : 0.3 -> 0.508 |

#### S2-05-24 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "f1823101-f97e-4cff-85f3-9c5bc1c59d34", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "f19cc92a-29e3-4a49-9c91-c259206c3c2e", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "f1a3b0d2-290c-4c15-b3bb-0cb671c1ee25", "width": 0.508}` | Net-(J8-Pin_1) B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "f1b261ee-1cfc-4bd2-8b13-e45706515a74", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "f329dce6-9320-4b8b-ab18-2fe0eb1b6d54", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "f347c75f-b4c8-4111-95fe-eaa2bca4011a", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "f3aea243-2e3e-442f-8f0a-85ef27d27010", "width": 0.508}` | RX1 B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "f4e21837-b174-44f7-bc00-788f85affefe", "width": 0.508}` | VDD B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "f515ff1c-045c-4434-a65e-a2c33cc35360", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "f587fcc6-f9b6-4490-bb8a-67a18579426a", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "f5cefea8-b69a-4194-a355-52f5b1e9ec49", "width": 0.508}` | RS485_B B.Cu : 0.3 -> 0.508 |
| 12 | modify_trace | `{"traceUuid": "f6a879fd-0e7d-4de0-8627-f6c7a530abe8", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 13 | modify_trace | `{"traceUuid": "f712a342-29be-4242-98d4-d9fc8393bb71", "width": 0.508}` | Net-(U1-Y2) B.Cu : 0.3 -> 0.508 |
| 14 | modify_trace | `{"traceUuid": "f727b301-17f4-4b39-847d-1d2e35c39a99", "width": 0.508}` | OSC2 B.Cu : 0.3 -> 0.508 |
| 15 | modify_trace | `{"traceUuid": "f73ceb93-7056-4ab9-b7fa-06e95807c655", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 16 | modify_trace | `{"traceUuid": "f78b550d-ad0d-4c4a-9c7a-109c7d67c2ba", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 17 | modify_trace | `{"traceUuid": "f7a424f5-93f4-4315-8599-4ff814f38491", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 18 | modify_trace | `{"traceUuid": "f85d4947-10b8-41a1-9363-9783f0b2fd70", "width": 0.508}` | Net-(U1-Y3) B.Cu : 0.3 -> 0.508 |
| 19 | modify_trace | `{"traceUuid": "fa0ba655-c9c5-4cc4-a26b-a6cc04177131", "width": 0.508}` | DB1 B.Cu : 0.3 -> 0.508 |
| 20 | modify_trace | `{"traceUuid": "fb1f05d8-0bd6-44ab-afa4-5e42c52f028f", "width": 0.508}` | Net-(U1-Y2) B.Cu : 0.3 -> 0.508 |

#### S2-05-25 — Largeurs (A03, Q1) : modify_trace (independants, uuid differents) (parallele : oui, 19 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types via,segment" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : diff_pcb "segment : width" = nombre d appels du lot, uuid inchanges

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | modify_trace | `{"traceUuid": "fb57b64c-1e21-41a0-870b-f0b781364f5a", "width": 0.508}` | DIR B.Cu : 0.3 -> 0.508 |
| 2 | modify_trace | `{"traceUuid": "fba289e3-7053-49fc-9efe-6b296769e4b6", "width": 0.508}` | DB0 F.Cu : 0.3 -> 0.508 |
| 3 | modify_trace | `{"traceUuid": "fbf9432d-8a71-4b8c-8605-e953bb7a9243", "width": 0.508}` | RESET B.Cu : 0.3 -> 0.508 |
| 4 | modify_trace | `{"traceUuid": "fc1a7408-fa13-4a9d-83bc-809794569ead", "width": 0.508}` | RS485_A B.Cu : 0.3 -> 0.508 |
| 5 | modify_trace | `{"traceUuid": "fc4acab6-fc6b-4562-a38d-e253262430e0", "width": 0.508}` | AUX1 B.Cu : 0.3 -> 0.508 |
| 6 | modify_trace | `{"traceUuid": "fc4e1e04-916f-4451-a4ce-44ccf15e9cb5", "width": 0.508}` | GND B.Cu : 0.5 -> 0.508 |
| 7 | modify_trace | `{"traceUuid": "fcb4e40a-53a4-4354-bb4f-6e5a5d09f993", "width": 0.508}` | Net-(U1-Y1) B.Cu : 0.3 -> 0.508 |
| 8 | modify_trace | `{"traceUuid": "fd0422b7-f719-4acf-a288-439c4d1bcb79", "width": 0.508}` | Net-(U1-Y2) B.Cu : 0.3 -> 0.508 |
| 9 | modify_trace | `{"traceUuid": "fdac066a-4da1-4c97-87dd-41960c0c21d7", "width": 0.508}` | VDD B.Cu : 0.5 -> 0.508 |
| 10 | modify_trace | `{"traceUuid": "ff437d05-d330-4a76-ad55-b18ee9193441", "width": 0.508}` | DB0 B.Cu : 0.3 -> 0.508 |
| 11 | modify_trace | `{"traceUuid": "201a4e4f-0fb3-41db-ae1b-ed031a56812a", "width": 0.381}` | GND B.Cu : 0.3 -> 0.381 |
| 12 | modify_trace | `{"traceUuid": "23e38237-669e-4421-984c-4bd149130728", "width": 0.381}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.381 |
| 13 | modify_trace | `{"traceUuid": "573c28ab-be00-4cb2-94b2-6d849161365e", "width": 0.381}` | RS485_A B.Cu : 0.3 -> 0.381 |
| 14 | modify_trace | `{"traceUuid": "5d6287f6-5fc2-4586-a131-33c52848d990", "width": 0.381}` | RS485_A B.Cu : 0.3 -> 0.381 |
| 15 | modify_trace | `{"traceUuid": "b18f7ce4-4157-444a-b86c-045957fc47ea", "width": 0.381}` | AUX3 B.Cu : 0.3 -> 0.381 |
| 16 | modify_trace | `{"traceUuid": "b482fd5c-ea92-4b67-ae14-28db667292cf", "width": 0.381}` | RESET B.Cu : 0.3 -> 0.381 |
| 17 | modify_trace | `{"traceUuid": "d1c7547f-15bb-4224-9f77-48d750909aba", "width": 0.381}` | RESET B.Cu : 0.3 -> 0.381 |
| 18 | modify_trace | `{"traceUuid": "d4964c4f-a64a-4a2a-b0df-1af3c9ad8164", "width": 0.381}` | Net-(J3-Pin_1) B.Cu : 0.3 -> 0.381 |
| 19 | modify_trace | `{"traceUuid": "e51783ac-dfa7-41c4-9198-54026452e776", "width": 0.381}` | RS485_A F.Cu : 0.3 -> 0.381 |

#### S2-06 — Re-remplissage et controle de fin de S2 (parallele : non, 1 appels)

Controle apres le lot : drc_copie.py (projet, .kicad_dru installe, parite) : 0 clearance, 0 hole_clearance, 0 hole_to_hole, 0 track_width, 0 non connecte, 0 parite ; pcbcheck : 0 "piste < 0.381", 9 "signal < 0.508" (D-001-10), 1 "+48V < 1.27" (D-001-04), 3 R06 (D-001-05/06) ; netcompare 0

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | refill_zones | `{}` | zones GND_TOP / GND_BOT re-remplies (ecrit tout de suite, sans .mcp-backups) |

### S3 — textes, serigraphie, easter eggs, controle final

#### S3-01-01 — Champs d empreintes (A07, A08, C03) (independants) (parallele : oui, 20 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types footprint" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : 1 champ deplace par appel

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | move_footprint_text | `{"reference": "C1", "field": "reference", "x": 171.2, "y": 101.35, "unit": "mm"}` | C1 prop:Reference (171.0 ; 104.83 ; 0.0) -> (171.2 ; 101.35 ; 0.0) [B.SilkS] |
| 2 | move_footprint_text | `{"reference": "C12", "field": "reference", "x": 150.8, "y": 108.75, "unit": "mm"}` | C12 prop:Reference (154.28 ; 108.6 ; 90.0) -> (150.8 ; 108.75 ; 90.0) [B.SilkS] |
| 3 | move_footprint_text | `{"reference": "C4", "field": "reference", "x": 159.75, "y": 103.1, "unit": "mm"}` | C4 prop:Reference (162.6 ; 104.68 ; 0.0) -> (159.75 ; 103.1 ; 0.0) [B.SilkS] |
| 4 | move_footprint_text | `{"reference": "C5", "field": "reference", "x": 140.3, "y": 90.45, "unit": "mm"}` | C5 prop:Reference (143.78 ; 90.6 ; 90.0) -> (140.3 ; 90.45 ; 90.0) [B.SilkS] |
| 5 | move_footprint_text | `{"reference": "C7", "field": "reference", "x": 146.55, "y": 112.6, "unit": "mm"}` | C7 prop:Reference (146.6 ; 109.12 ; 0.0) -> (146.55 ; 112.6 ; 0.0) [B.SilkS] |
| 6 | move_footprint_text | `{"reference": "C8", "field": "reference", "x": 149.4, "y": 86.45, "unit": "mm"}` | C8 prop:Reference (149.52 ; 87.2 ; 90.0) -> (149.4 ; 86.45 ; 90.0) [B.SilkS] |
| 7 | move_footprint_text | `{"reference": "R11", "field": "reference", "x": 135.55, "y": 91.8, "unit": "mm", "rotation": 0.0}` | R11 prop:Reference (137.05 ; 94.4 ; 90.0) -> (135.55 ; 91.8 ; 0.0) [B.SilkS] |
| 8 | move_footprint_text | `{"reference": "R12", "field": "reference", "x": 134.35, "y": 97.05, "unit": "mm", "rotation": 0.0}` | R12 prop:Reference (135.05 ; 94.4 ; 90.0) -> (134.35 ; 97.05 ; 0.0) [B.SilkS] |
| 9 | move_footprint_text | `{"reference": "R13", "field": "reference", "x": 129.55, "y": 94.55, "unit": "mm"}` | R13 prop:Reference (133.05 ; 94.4 ; 90.0) -> (129.55 ; 94.55 ; 90.0) [B.SilkS] |
| 10 | move_footprint_text | `{"reference": "R14", "field": "reference", "x": 128.55, "y": 101.15, "unit": "mm"}` | R14 prop:Reference (132.05 ; 101.0 ; 90.0) -> (128.55 ; 101.15 ; 90.0) [B.SilkS] |
| 11 | move_footprint_text | `{"reference": "R16", "field": "reference", "x": 144.7, "y": 107.85, "unit": "mm", "rotation": 90.0}` | R16 prop:Reference (147.4 ; 109.65 ; 0.0) -> (144.7 ; 107.85 ; 90.0) [B.SilkS] |
| 12 | move_footprint_text | `{"reference": "R17", "field": "reference", "x": 150.35, "y": 102.8, "unit": "mm"}` | R17 prop:Reference (147.4 ; 107.45 ; 0.0) -> (150.35 ; 102.8 ; 0.0) [B.SilkS] |
| 13 | move_footprint_text | `{"reference": "R19", "field": "reference", "x": 143.9, "y": 82.45, "unit": "mm", "rotation": 90.0}` | R19 prop:Reference (146.6 ; 84.25 ; 0.0) -> (143.9 ; 82.45 ; 90.0) [B.SilkS] |
| 14 | move_footprint_text | `{"reference": "R3", "field": "reference", "x": 174.7, "y": 103.55, "unit": "mm"}` | R3 prop:Reference (178.25 ; 104.8 ; 90.0) -> (174.7 ; 103.55 ; 90.0) [B.SilkS] |
| 15 | move_footprint_text | `{"reference": "R4", "field": "reference", "x": 184.75, "y": 106.25, "unit": "mm"}` | R4 prop:Reference (184.45 ; 104.8 ; 90.0) -> (184.75 ; 106.25 ; 90.0) [B.SilkS] |
| 16 | move_footprint_text | `{"reference": "R8", "field": "reference", "x": 145.2, "y": 88.9, "unit": "mm"}` | R8 prop:Reference (148.15 ; 90.25 ; 0.0) -> (145.2 ; 88.9 ; 0.0) [B.SilkS] |
| 17 | move_footprint_text | `{"reference": "U2", "field": "*", "x": 146.75, "y": 94.3, "unit": "mm", "rotation": 90.0}` | U2 fp_text:user (149.9781 ; 89.2186 ; 0.0) -> (146.75 ; 94.3 ; 90.0) [B.SilkS] |
| 18 | move_footprint_text | `{"reference": "Y1", "field": "reference", "x": 163.95, "y": 107.55, "unit": "mm"}` | Y1 prop:Reference (164.0 ; 104.05 ; 0.0) -> (163.95 ; 107.55 ; 0.0) [B.SilkS] |
| 19 | move_footprint_text | `{"reference": "J1", "field": "reference", "x": 135.1, "y": 79.0, "unit": "mm"}` | J1 prop:Reference (135.84 ; 82.93 ; 0.0) -> (135.1 ; 79.0 ; 0.0) [F.SilkS] |
| 20 | move_footprint_text | `{"reference": "J9", "field": "reference", "x": 178.7, "y": 97.1, "unit": "mm"}` | J9 prop:Reference (174.77 ; 97.84 ; 90.0) -> (178.7 ; 97.1 ; 90.0) [F.SilkS] |

#### S3-01-02 — Champs d empreintes (A07, A08, C03) (independants) (parallele : oui, 2 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types footprint" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; attendu : 1 champ deplace par appel

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | move_footprint_text | `{"reference": "U1", "field": "reference", "x": 138.3, "y": 114.7, "unit": "mm"}` | U1 (138,00 ; 111,95) -> (138,30 ; 114,70) (A08) |
| 2 | move_footprint_text | `{"reference": "R18", "field": "reference", "x": 146.6, "y": 77.85, "rotation": 0.0, "unit": "mm"}` | R18 -> (146,60 ; 77,85 ; 0) (C03 : position trouvee par 001_prep_textes.py, confirmee par DRC) |

#### S3-02 — Textes de carte trop petits (A08 BUS RS-485, C03 ICSP) : supprimer puis recreer (parallele : non, 4 appels)

Controle apres le lot : copie du .kicad_pcb avant le lot dans N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\<etape>\<lot>_avant.kicad_pcb (Copy-Item), puis "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_pcb.py --avant <copie> --apres <pcb du projet> --types gr_text" et "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_prep_verif_lot.py --plan N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\correction_2026-12-16\preparation\PLAN_MCP.json --pcb <pcb du projet> --lot <id du lot>" ; drc_copie.py : 0 text_height ; il reste 1 text_thickness (valeur de J2 : A LA MAIN)

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | delete_graphic | `{"uuid": "6aced156-ac5e-48c7-862a-f25927e19741"}` | "BUS RS-485" h 0,8 (181,5 ; 101,3) supprime |
| 2 | add_board_text | `{"text": "BUS RS-485", "position": {"x": 180.05, "y": 107.9, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15, "rotation": 90}` | "BUS RS-485" 1,0/0,15 a 90 deg en (180,05 ; 107,90) |
| 3 | delete_graphic | `{"uuid": "00e7ef6f-dccd-4fb1-889f-523fd3cbbcb7"}` | "ICSP ->" h 0,8 (119,5 ; 70,4) supprime |
| 4 | add_board_text | `{"text": "ICSP", "position": {"x": 119.5, "y": 70.4, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15, "rotation": 0}` | "ICSP" 1,0/0,15 en (119,5 ; 70,4) (sans fleche : la place manque pour "ICSP ->" a 1,0 mm) |

#### S3-03 — Easter eggs (A11), en dernier (sequence) (parallele : non, 5 appels)

Controle apres le lot : AVANT le lot : drc_copie.py + netcompare (reference) ; APRES : netcompare identique, DRC identique (meme nombre par type : aucun silk_overlap / silk_over_copper nouveau) ; diff_pcb : +1 gr_text, +146 gr_poly

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | add_board_text | `{"text": "PLEIN GAZ = 2,0 ms", "position": {"x": 164.0, "y": 151.6, "unit": "mm"}, "layer": "F.SilkS", "size": 1.5, "thickness": 0.2, "rotation": 0}` | E1 "PLEIN GAZ = 2,0 ms" F.SilkS 1,5/0,20 |
| 2 | import_svg_logo | `{"pcbPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_pcb", "svgPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\_agents_pcb_2026-12-11\\coordination\\001\\correction_2026-12-16\\preparation\\E3_damier.svg", "x": 169.325, "y": 80.325, "width": 7.85, "layer": "F.SilkS", "filled": true, "strokeWidth": 0.15}` | E3 : 12 gr_poly F.SilkS, contour 0,15 (carres finaux de 1 mm, x 169,25-177,25, y 80,25-83,25) |
| 3 | reload_board | `{"boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_pcb"}` | memoire rechargee (import_svg_logo ecrit le fichier en texte, F6) |
| 4 | import_svg_logo | `{"pcbPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_pcb", "svgPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\_agents_pcb_2026-12-11\\coordination\\001\\correction_2026-12-16\\preparation\\E2_kart_envers_miroir.svg", "x": 151.45, "y": 150.8, "width": 25.1, "layer": "B.SilkS", "filled": true, "strokeWidth": 0.15}` | E2 : 134 gr_poly B.SilkS = "KART A L'ENVERS ?" en points de 0,25 mm DEJA EN MIROIR (le MCP ne met pas en miroir, svg_import.py lu : aucune inversion) ; boite 25.25 x 1.75 mm centree (164,0 ; 151,6) |
| 5 | reload_board | `{"boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\001_Controlleur_PWM.kicad_pcb"}` | memoire rechargee ; la mutation suivante remet les fins de ligne CRLF |

#### S3-04 — Fin de carte (parallele : non, 4 appels)

Controle apres le lot : drc_copie.py (parite) + drc_copie.py --dru audit_JLC.kicad_dru + pcbcheck.py + pcbcheck_derog.py + netcompare.py + diff_pcb.py (sauvegarde -> fin) : chiffres attendus dans PLAN_MCP.md section 5

| # | Outil | Parametres | Attendu |
|---|---|---|---|
| 1 | refill_zones | `{}` | zones re-remplies |
| 2 | save_board | `{}` | sans argument (JAMAIS boardPath) ; fichier identique a ce qui a ete controle |
| 3 | get_backend_state | `{}` | dirty false |
| 4 | close_project | `{"save": false}` | carte fermee |

## 5. Resultat attendu (simulation sur copie, FAITS)

- DRC kicad-cli, `001_FINAL.kicad_dru`, zones re-remplies, `--all-track-errors`, sans parite (le schema de la copie n a pas les TP) : **19 violations, toutes des avertissements** {"lib_footprint_mismatch": 3, "text_thickness": 1, "silk_over_copper": 15} ; non connectes 0 ; canari OUI.
  - lib_footprint_mismatch : U4 (existant) + TP7/TP8 = artefact de simulation (bloc copie de TP3) ; reel attendu : 1.
  - silk_over_copper 15 = traits d empreintes (12 porte-fusibles F1/F2/F3, D3, C6/F1.1, U1/F1.2 : 001-C04, A LA MAIN ou rognage JLC) ; text_thickness 1 = valeur de J2 (A LA MAIN).
  - 0 clearance, 0 hole_clearance, 0 hole_to_hole, 0 track_width, 0 courtyards_overlap, 0 silk_overlap, 0 text_height.
- DRC `audit_JLC.kicad_dru` : {"courtyards_overlap": 6, "lib_footprint_mismatch": 3, "text_thickness": 1, "silk_overlap": 36, "silk_over_copper": 15} ; 0 erreur de cuivre ou de percage (les 6 courtyards_overlap J2-J8 sont hors regles J01 dans ce fichier : D-001-08).
- pcbcheck : 25 violations {"piste puissance/bornier < 1.27 mm": 1, "piste signal < 0.508 mm hors pied QFP": 9, "centre via < 1.00 mm du bord d une pastille d un autre net": 3, "texte serigraphie trait < 0.150 mm": 1, "texte cuivre hauteur < 1.50 mm": 10, "trait de serigraphie < 0.150 mm": 1}.
- pcbcheck_derog (`001\derogations.json` mis a jour) : 23 couvertes, 2 NON couvertes : valeur de J2 trait 0,125 (A LA MAIN) et traits agreges (logo U4 D-001-02 et entretoises D-001-03 encore "proposee" : decision du chef de projet attendue). 0 R06 non couvert, 0 piste < 0,381.

## 6. Reste A LA MAIN pour le 001 (aucun outil MCP ; coordonnees en mm)

1. Board Setup -> Contraintes (`.kicad_pro`) : min_hole_clearance 0,35 ; min_hole_to_hole 0,50 ; texte 1,0 / 0,15 ; min_silk_clearance 0,15 ; trait de serigraphie par defaut 0,15 (le DRC les impose deja par U04/U05/U08/U09).
2. Valeur de J2 `BATT/PROG` (champ 635af481, F.SilkS, (117,50 ; 103,00)) : trait 0,125 -> 0,15 (001-A08).
3. U2 : le 2e `*` (fp_text user, B.SilkS) reste en (149,98 ; 89,22) apres S3-01 (le MCP ne deplace que le 1er) : le supprimer (001-A07 ; doublon superpose).
4. 001-C04 : 15 traits d empreintes a < 0,15 mm de pastilles (silk_over_copper restants) : F1 4 traits (pastilles (155,0 ; 112,2) et (155,0 ; 117,2)), F2 4 ((168,6 ; 115,6), (173,6 ; 115,6)), F3 4 ((116,0 ; 140,0), (121,0 ; 140,0)), D3 1 ((142,25 ; 144,56) / D3.1), C6 1 ((156,16 ; 117,00) / F1.1), U1 1 ((134,14 ; 111,11) / F1.2) : edition locale des empreintes, ou rognage par JLC (decision Q2).
5. Eeschema : Outils -> Mettre a jour les symboles depuis la librairie (lib_symbol_mismatch #FLG01 et, si l ERC le signale, TP6/TP7/TP8) ; DRC lib_footprint_mismatch U4 (logo, 001-C06) : facultatif.
6. Seulement si S2-03 rend un percage 0,3 : poser a la main les vias VDD 0,8/0,4 en (147.708 ; 109.661) et (167.075 ; 99.075).
7. Seulement si `move_footprint_text(TP6, "${VALUE}")` repond F.Cu : etiquette F.SilkS de TP6 en (135,0 ; 132,1).
8. Decision du chef de projet : D-001-02 (logo U4, 3 polygones) et D-001-03 (entretoises M3, 36 traits 0,10) sont "proposee" : sans decision (ou correction de `00_Mecanic:Spacer_M3x10mm` a 0,15), pcbcheck_derog reste en code 1.
9. BOM (001-A09) : 8 boucles de test (TP1-TP8) au lieu de 5.

## 7. Ce qui n a pas pu etre simule

- Schema (S1-02) et `sync_schematic_to_board` : non simules (DRC de la copie sans parite ; netcompare impossible sur la copie). Les empreintes TP6-TP8 de la simulation sont des copies du bloc TP3 du fichier (meme empreinte), etiquettes remises a la position de la bibliotheque.
- Comportement exact des outils non sondes : `set_design_rules(viaDrill)`, `move_footprint_text(field="${VALUE}")` (ordre des etiquettes en memoire), `set_schematic_rectangle`, `add_schematic_text`, `import_svg_logo` avec strokeWidth 0,15 (lu dans svg_import.py : position = coin haut-gauche de la boite des polygones, echelle = largeur de cette boite ; aucune mise en miroir).
- Remplissage des zones : fait par kicad-cli (--refill-zones) dans la simulation ; le MCP utilise refill_zones (SWIG).

