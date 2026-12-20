# PLAN MCP de la carte 003 — 003_Contrôleur_Phares_Aileron (préparation du 16.12.2026, sans MCP)

Préparé pendant que le 004 tenait le jeton MCP. Aucun outil `mcp__kicad__*` appelé, aucun fichier du projet modifié (SHA-256 du projet vérifiés inchangés par `drc_copie.py` à chaque DRC : 5/5). Fichier machine : `PLAN_MCP.json` (même dossier, SHA-256 `BC4DBBEF…918C`) ; **c'est exactement ce fichier qui a été simulé**.

## 1. Mode d'emploi pour l'agent qui aura le jeton

1. Lire ce fichier en entier, puis exécuter les lots dans l'ordre. Un lot « PARALLÈLE » s'envoie en un seul message (FAIT : `kicad-server.js` met les requêtes en file d'attente et les traite une par une, ligne 360 `processingRequest`) ; un lot « SÉQUENTIEL » s'envoie appel par appel.
2. `{{VIA_xxxxxxxx}}` = uuid du via rendu par l'appel `add_via` correspondant (S2-L03). Noter chaque uuid rendu.
3. Après chaque lot : le contrôle indiqué (`diff_pcb.py` par rapport à la sauvegarde de série ; `drc_copie.py` aux points prévus). Un écart = arrêt du lot, 3 essais au plus, sinon « NON CORRIGÉ ».
4. Les uuid de la simulation (`simulation\*\journal.json`) ne valent **pas** pour le vrai fichier ; tous les uuid du plan sont lus dans le vrai `.kicad_pcb` (SHA-256 `819A771B…D4E82D0EC`, identique à l'audit).

## 2. FAITS (avec source)

| # | Fait | Source |
|---|---|---|
| F1 | Projet inchangé depuis l'audit : pcb `819A771B…D0EC`, sch `55C0B7FA…F91A`, Relais `2E72575F…8D8B`, pro `65109081…8A36`, dru `7F060A7B…D449` ; 0 `*.lck` | `Get-FileHash`, 16.12.2026 |
| F2 | `003_FINAL.kicad_dru` = `UNIFIE_2026-12-16.kicad_dru` octet pour octet (2 696 o, 0 CR, SHA-256 `2386A195…36FB`) | `preparation\003_FINAL.kicad_dru` |
| F3 | DRC du FINAL sur les fichiers ACTUELS : canari **OUI 68/68**, 83 violations = 64 `track_width` (erreur) + 12 `silk_over_copper` + 3 `silk_overlap` + 3 `text_height` + 1 `lib_footprint_mismatch` ; 0 non connecté ; parité 0 ; ERC 11 avertissements | `preparation\dru\final_actuel_resume.txt` |
| F4 | DRC des règles actuelles du projet : 4 violations (3 `silk_overlap`, 1 `lib_footprint_mismatch`) | `preparation\dru\projet_actuel_resume.txt` |
| F5 | Classes du `.kicad_pro` : Default 0,3/0,3 via 0,7/0,3 ; Alim_1A 1,0/**0,4** ; Alim_5V 0,5/0,3 via 0,8/0,4 ; Charge_LED 1,0/**0,6** ; GND 0,5/0,3 ; 14 motifs de nets ; pas de classe 48 V sur le 003 | `.kicad_pro` lu (JSON) |
| F6 | `import_svg_logo` : échelle = `width` / largeur de la boîte des polygones, `x`,`y` = coin haut-gauche de cette boîte, aucun miroir ni retournement Y, `strokeWidth` écrit tel quel | `KiCAD-MCP-Server-stable\python\commands\svg_import.py` l. 547–593 |
| F7 | `add_board_text` crée un texte centré (pas de `justify`), sans miroir (le paramètre `mirror` existe en Python mais pas dans le schéma de l'outil) | `commands\board\outline.py` l. 528–617 ; schéma de l'outil ; sonde 004 |
| F8 | Encombrement réel des traits (export SVG kicad-cli 10.0.8) : « <- ICSP » 0,8 left [114,714 ; 119,855] ; 1,0 centré largeur 6,388 ; « BUS RS-485 » 7,654 → 9,531 ; « D9: K7 ACTIF » 7,731 → 9,627 ; nom `_Urgence V1` 1,4 : x 150,306–195,754, y 70,872–73,187 ; « GO KART GO » 1,5 : 13,486 ; « ENTRÉE » 1,0 : accent à −1,001 mm de l'ancre | `preparation\mesure_textes\mesure_textes.json` |
| F9 | Zone vide du schéma racine pour les 7 TP : rectangle (20,32 ; 137,16)–(140,32 ; 160,24), 0 objet | `003_prep_schema.py` (rendu `audit_travail\schema\p1.png` recoupé) |
| F10 | Symbole `TestPoint_EPTM:TP` : broche 1 à l'origine du symbole (pin at 0 0 0, longueur 2,54 vers +x) | `lib_TestPoint\TestPoint_EPTM.kicad_sym` du 001 |

## 3. Règles : `003_FINAL.kicad_dru` contre le `.kicad_dru` actuel

| Règle actuelle (Eurocircuits, 04.12) | Dans le FINAL | Effet mesuré |
|---|---|---|
| Trou-cuivre 0,25 | **U04 0,35** | 0 violation ; minimum mesuré après plan 0,411 (piste Net-(SW2A-C) – NPTH J9/J11) |
| Cuivre-bord 0,5 | U03 0,5 (identique) | 0 |
| Anneau des vias 0,175 | **U06** via ≥ 0,7, trou ≥ 0,3, anneau ≥ 0,2 | 0 (57 × 0,7/0,3, 11 × 1,0/0,5) |
| Charge LED 0,6 (condition `A.NetClass` seulement) | **U11** 0,6 si A **ou** B est Charge_LED (ou Alim_48V, absente ici) | 0 ; plus strict (symétrique) |
| Alim_1A 0,40 : seulement dans la classe du `.kicad_pro` | **U10** 0,40 explicite | nécessaire : U01 sans condition prime sur la clearance de classe ; 0 violation |
| Sortie TQFP 0,25 `intersectsCourtyard('U3')` | **U12** `intersectsFrontCourtyard('U3')` (U3 en F.Cu, 66/66 empreintes en F) | 0 |
| Pastilles TQFP 0,24 `intersectsCourtyard('U3')` | **U13** `memberOfFootprint('U3')` (seulement les pastilles de U3) | 0 ; marge mini 0,2514 (VDD 0,381 – U3.34) |
| — | U01 isolation 0,30 (= classe Default) | 0 |
| — | **U02** piste ≥ 0,381 | 64 `track_width` avant A03, 0 après |
| — | U05 trou-trou 0,50, U07 anneau PTH 0,25 | 0 |
| — | **U08** sérigraphie 0,15 des pastilles | +12 `silk_over_copper` (ancien `min_silk_clearance` 0) |
| — | **U09** texte sérigraphie 1,0/0,15 | +3 `text_height` (ancien 0,8/0,08) |
| Ordre : Charge LED **avant** les exceptions TQFP (les exceptions primaient) | U10/U11 **en dernier** (évaluées en premier, PROMPT § 5) | aucune paire Charge_LED/Alim_1A près de U3 : 0 changement |

**Conclusion** : aucune règle utile ne manque dans UNIFIÉ (les classes Charge_LED 0,6 et Alim_1A 0,4 sont couvertes par U11/U10 ; pas de 48 V sur le 003) ; rien n'a été ajouté avant U10/U11. Les 83 − 4 = 79 violations nouvelles sont toutes expliquées : 64 (U02, corrigées par A03), 12 (U08), 3 (U09, corrigées par A05).

## 4. Simulation (copie `preparation\simulation\`, jamais le projet)

Script `COORD\scripts\003_simulation.py` (py_compile + pyflakes 0 + exécuté) : applique au `.kicad_pcb` d'une copie du projet les appels PCB du plan, dans l'ordre (vias neufs 0,7/0,3 `free yes` sans `teardrops` ; empreintes TP écrites d'après `lib_TestPoint`, champs à la rotation ; textes centrés ; `import_svg_logo` = **la fonction Python du serveur MCP** sur la copie). DRC : `drc_copie.py` (zones re-remplies, `--all-track-errors`, `--sans-parite --sans-erc` car le schéma de la copie n'est pas modifié), `.kicad_dru` = FINAL, canari OUI 68/68 à chaque passage.

| État simulé | DRC (FINAL) | Non connectés | pcbcheck |
|---|---|---|---|
| Fichiers actuels | 83 (64 erreurs `track_width`) | 0 | 103 |
| Plan v1, fin S2 | **2 erreurs `clearance`** (U13) + 20 avertissements | 0 | — |
| Plan corrigé, fin S2 | 0 erreur ; 20 avertissements (13 `silk_over_copper`, 3 `silk_overlap`, 3 `text_height`, 1 `lib_footprint_mismatch`) | 0 | — |
| Fin S3 avant easter eggs | 0 erreur ; 12 (11 `silk_over_copper` de bibliothèque, 1 `lib_footprint_mismatch` C7) | 0 | — |
| **Fin S3 (final)** | **0 erreur ; 12, liste identique à « avant easter eggs »** | 0 | 20 |
| Final, `audit_JLC.kicad_dru` | 0 erreur cuivre/perçage ; mêmes 12 avertissements | 0 | — |

pcbcheck final (`simulation\S3_final\pcbcheck.json`) : 444 segments {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169}, **0 piste < 0,381**, 6 « signal < 0,508 hors pied » ; 68 vias {0,7/0,3 : 57 ; 1,0/0,5 : 11}, **R06 : 0 via à < 1,0 mm (min 1,004)** ; trous 68 + 61 PTH + 10 NPTH = **139** (= critère A09) ; 7 TP sur B, A, BUS_12V_F, VDD, GND, GND, PCB_ADC ; textes : nom `_Urgence V1` et `BACNAT - 16.12.2026` doublés cuivre/sérigraphie, écart 0,0 ; traits < 0,15 : 433 (inchangé : TP et polygones des easter eggs à 0,15 ne s'y ajoutent pas).

`pcbcheck_derog.py` final : 20 violations, **19 couvertes, 1 non couverte** : D-003-04 6/6, D-003-05 4/4, D-003-06 9/9 (après mise à jour), la violation agrégée des traits (logo U4 3 traits, entretoises 24 traits à 0,10) attend la décision D-003-02/D-003-03 (proposées, comme sur les 4 cartes) ; essai sur une copie avec D-003-02/03 « décidées » : **code 0**. Isolations minimales mesurées par règle sonde (copie seulement) : 0,2514 (U13), 0,2799 piste /MCLR – nouveau via DB1 (U12 0,25), 0,2845 DAC_CS 0,381 – C4.1 (U12), hors U3 et hors U12 ≥ 0,292 (existant) ; trou–cuivre 0,411.

Diff copie finale / original : empreintes +7 ~3 ; segments +33 −25 ~60 (width) ; vias +14 −14 ; gr_text +4 −3 ~7 ; gr_poly +133 ; rien d'autre.

**Non simulé** : schéma (ajout des 7 TP, labels, U3 : aucune mutation de `.kicad_sch` faite ; contrôle réel = `run_erc` + `netcompare`) ; réponse réelle de `add_via` (taille 0,6/0,7, uuid) ; `create_netclass` / tables de bibliothèques ; régénération des gouttes ; renommage A10.

## 5. Corrections du plan d'audit faites par la simulation (et pourquoi)

1. **Vias DB1 `5aea7293` et GND `95bd29c2` : mode « tronçon » obligatoire** (plan_3 le disait). Essai en « glisser » (segments recréés jusqu'au nouveau via) : piste DB1 à 0,0734 mm de U3.15 et piste GND à 0,1798 mm de U3.28 (2 erreurs U13). Plan final : les segments `b5bed25d`, `b70b1808`, `00dc4c01` restent, 3 tronçons 0,508 ancienne → nouvelle position sont ajoutés. 0 erreur ensuite.
2. **Référence de C6** (144,0 ; 107,25) sur la pastille de TP7 (0,022 mm) : `move_footprint_text` vers (140,8 ; 107,25).
3. **Référence de U1** (003-C02) : (140,5 ; 85,6) → (140,5 ; 85,8) ; silk_over_copper sur C5.2 supprimé (simulé).
4. **« ENTRÉE »** : y 138,15 → **138,5** (et non 138,95 de l'audit) : l'accent mesuré dépasse de 1,001 mm au-dessus de l'ancre et touchait le trait du relais à y 137,3 ; à 138,95 le bas du texte (139,48) aurait frôlé les textes « + / − » (139,95, h 1,2). 0 `silk_overlap` en simulation.
5. **« <- ICSP »** : nouveau texte centré en x **117,884** (bord gauche du tracé gardé à 114,714) ; les deux autres textes A05 sont déjà centrés : même position.
6. **Piste PCB_ADC** : (137,9 ; **106,0**) au lieu de 106,046 (segment horizontal ; départ en T sur `fd377000`, 0 non connecté).
7. **EE1 face B miroir** : `add_board_text` ne met pas en miroir (F7) → texte en pixels 5 × 7 (cellule 0,25 mm, h 1,75, l 19,75) dessiné **déjà en miroir** dans `EE1_KART_EPTM_2026_miroir.svg` (121 rectangles), importé par `import_svg_logo` comme le damier ; rectangles rétrécis de 0,075 mm par côté pour que le contour `strokeWidth` 0,15 (≥ R18) redonne la cellule exacte. Même principe pour EE3 (carrés 0,85 + contour 0,15 = 1,0).
8. **D-003-06** : 7 étiquettes `${VALUE}` cuivre des TP (1,4 mm) non couvertes → entrée mise à jour (regex + `${VALUE}`, 2 → 9), comme D-004-06.

## 6. HYPOTHÈSES

- H1 : `create_netclass` sur une classe existante (GND, Alim_5V) ne touche pas aux motifs de nets (vu sur Default du 004 seulement). Contrôle prévu en S1-L02 ; la largeur de classe n'a aucun effet DRC.
- H2 : `move_component` d'un TP garde les champs `${VALUE}` à 3,9 mm (local +x) tournés avec l'empreinte (vu sur le 004 à 0°).
- H3 : `add_via` rend 0,6 ou 0,7 (session) avec un perçage 0,3 (sonde et 004 : toujours 0,3).
- H4 : symbole `power:GND` posé sur la broche d'un TP = connecté (004 : #PWR019 sur TP1, ERC 0 erreur).
- H5 : la sync met à jour des champs Description d'empreintes existantes (vu sur le 004) : à accepter s'ils sont dans le dryRun.

## 7. Ce qui restera À LA MAIN sur le 003 (aucun outil MCP ; coordonnées en mm)

| # | Quoi | Où | Pourquoi |
|---|---|---|---|
| M1 | Note du schéma : ligne « F1 : 150 mA ; F2 : 500 mA (à adapter à la charge) » → « F1 : 250 mA ; F2 : 500 mA (à adapter à la charge) » ; **garder** « QUAND TU CONTINUE LIS LE IDEE.MD » (uuid 71b8f36f-0a8f-4855-afba-14247af7b161, (209,296 ; 162,814)) | feuille racine, texte uuid 713392ea-e0d0-4963-8665-52ae963aabf9 en (204,47 ; 66,04), 4e ligne | Q6 ; aucun outil n'édite un texte de schéma (`add_schematic_text`, `list_schematic_texts` seulement) |
| M2 | Renommage A10 : réécriture des `(instances (project …))` par un enregistrement dans Eeschema | 52 + 68 + **7** (TP ajoutés) = **127** instances | le MCP n'écrit le nouveau nom que pour les symboles qu'il ajoute (sonde) ; procédure § 8 |
| M3 | Board Setup : `min_hole_clearance` 0,35 ; `min_hole_to_hole` 0,50 ; texte 1,0/0,15 ; `min_silk_clearance` 0,15 ; trait de sérigraphie par défaut 0,15 | `.kicad_pro` (aujourd'hui 0,25 / 0,25 / 0,8-0,08 / 0 / 0,10) | schéma de `set_design_rules` fermé ; le DRC applique déjà U04, U05, U08, U09 |
| M4 | Gouttes (teardrops) : Édition → Gouttes → régénérer, puis re-remplir, DRC | 14 vias neufs (sans bloc `teardrops`), 3 tronçons, 60 segments élargis, 33 segments neufs ; 234 zones de goutte périmées | aucun outil ; sans effet électrique (simulation : 0 erreur avec les gouttes périmées) |
| M5 | Sérigraphie de bibliothèque sur les pastilles (11 `silk_over_copper`, 0,090–0,096 mm) : F1 4 traits (103,1/107,0 ; 107,5/113,5), F2 4 traits (195,3/201,3 ; 111,0/114,9), D2 1 trait (195,35 ; 130,85), logo U4 2 (119,96 ; 73,24) | empreintes `Fuseholder_Clip-5x20mm`, `D_SMB`, `LOGO_EPTM_15mm` | aucun outil sur les `fp_line` ; JLC rogne la sérigraphie sur le cuivre nu, ou corriger les bibliothèques |
| M6 | `lib_footprint_mismatch` C7 (153,76 ; 83,3) | empreinte C_0805 | existant ; « Mettre à jour l'empreinte depuis la librairie » ou garder |
| M7 | Décision du chef de projet : D-003-02 (logo, 3 polygones) et D-003-03 (entretoises 24 traits 0,10) | `COORD\003\derogations.json` | seule violation pcbcheck non couverte (agrégée) ; essai : code 0 si décidées |
| M8 | Seulement si `import_svg_logo` échoue : EE1 « KART EPTM 2026 » en B.SilkS, centre (182,5 ; 75,75), h 1,6, trait 0,2, case **Miroir** | face B | `add_board_text` ne met pas en miroir |
| M9 | (proposé, facultatif) cartouche des 2 feuilles « Contrôleur PHARES / AILERON » → « … / URGENCE » | `title_block` des 2 `.kicad_sch` | non demandé explicitement ; aucun outil de cartouche vérifié |
| M10 | Au banc (003-C03) : contact travail de SW2, brochage des contacts G6S | carte montée | mesure physique |

Dérogations nommées à inscrire pour le 003 (état final simulé) : **D-003-01** (406 traits 0,12, compte confirmé inchangé après les 7 TP), **D-003-04** (6 segments 0,381 hors pied, uuid conservés par `modify_trace`), **D-003-05** (4 vias 1,0/0,5), **D-003-06** (9 textes cuivre 1,4 mm, entrée mise à jour), + **D-003-02/03** à décider.

## 8. Renommage A10 (après S3, procédure de l'audit § 4.3 adaptée)

1. `close_project(save=false)` ; KiCad fermé, 0 `*.lck`.
2. Copier (pas déplacer) `CE\003_Contrôleur_Phares_Aileron\` → `CE\003_Contrôleur_Phares_Aileron_Urgence\` ; dans la copie, renommer le dossier projet `Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` → `…_Urgence\` et 5 fichiers : `.kicad_pro`, `.kicad_sch` racine, `.kicad_pcb` (casse unifiée `003_Contrôleur_Phares_Aileron_Urgence.kicad_pcb`), `.kicad_prl`, **`.kicad_dru`** (sinon le DRC ne charge plus les règles : vérifier le canari). Ne pas toucher `Relais.kicad_sch`, `fp-lib-table`, `sym-lib-table`, `lib_*`.
3. Avant tout enregistrement : `netcompare.py` (0 différence, 73 composants, 0 « ? »), `drc_copie.py` (canari OUI, 12 avertissements comme la fin de S3), ERC 11 avertissements.
4. **À la main (M2)** : ouvrir le nouveau `.kicad_pro` dans Eeschema, **ne pas annoter**, Fichier → Enregistrer ; fermer KiCad ; `diff_sch.py` sur les 2 feuilles : synthèse « instances project » = 1 seul nom, 127 instances.
5. Sous le jeton : `open_project(filename=<nouveau .kicad_pro>)`, `sync_schematic_to_board(schematicPath=<nouveau .kicad_sch>, boardPath=<nouveau .kicad_pcb>, dryRun=true)` → seuls les `sheetfile` de **39** empreintes (32 + 7 TP) changent ; puis réel ; netcompare 0 ; DRC identique.
6. Ancien dossier → `CE\_archives\2026-12-16\` ; table d'`ARCHITECTURE.md`. `derogations.json` : seul le chemin `--pcb` change (uuid identiques ; la regex de D-003-06 accepte les deux noms).

## Liste ordonnee et complete des appels (generee depuis PLAN_MCP.json)

Conventions : "{{NOM}}" dans un parametre = valeur rendue par un appel precedent (champ "rend") ; un lot "parallele": true ne contient que des appels independants (le serveur MCP les traite un par un, file d'attente de kicad-server.js) ; "parallele": false = appels a envoyer un par un, dans l'ordre.

| Etape | Appels MCP | Operations hors MCP | Lots (= messages) |
|---|---|---|---|
| S0 | 3 | 0 | 1 |
| S1 | 29 | 2 | 7 |
| S2 | 161 | 0 | 14 |
| S3 | 24 | 0 | 3 |
| **Total** | **217** | **2** | **25** |

### S0 — Controles de depart (lecture seule) et prise du jeton

Avant l etape :
- COORD\JETON_MCP.txt = "003 / Etape S1 ... debut HH:MM" (le 004 doit avoir libere le jeton).
- Aucun *.lck dans le projet : Get-ChildItem "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" -Recurse -Filter *.lck (0 attendu).
- SHA-256 de depart = audit : pcb 819A771B…D4E82D0EC, sch 55C0B7FA…F91A, Relais 2E72575F…8D8B, pro 65109081…8A36, dru 7F060A7B…D449 (mesures du 16.12.2026 par la preparation).
- Copier le dossier projet (sans *-backups, .mcp-backups, _sauvegarde*) dans "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\_sauvegarde_2026-12-16_avant_regles_schema" (nombre de fichiers et taille identiques) ; y copier aussi 003_Contrôleur_Phares_Aileron_drc_violations.json (run_drc l ecrase).
- Mesures de depart : & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\depart" --nom depart ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\netcompare.py" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --sch "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_Contrôleur_Phares_Aileron.kicad_sch" --kicad-cli "C:\Users\Student\AppData\Local\Programs\KiCad\10.0\bin\kicad-cli.exe" --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\depart\netcompare.json" (0 difference) ; DRC regles du projet attendu : 4 avertissements, 0 non connecte, 0 parite ; ERC 11 avertissements.

#### S0-L01 — Etat du serveur et ouverture du projet (SEQUENTIEL : un appel a la fois, dans l ordre, 3 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 1 | `mcp__kicad__get_backend_state` | `{}` | backend swig ; aucune carte chargee (ou close_project si une autre carte est chargee) |
| 2 | `mcp__kicad__open_project` | `{"filename": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_pro"}` | projet 003 ouvert |
| 3 | `mcp__kicad__get_backend_state` | `{}` | boardPath = N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb ; dirty false ; diskChangedExternally false |

Controle du lot : boardPath = le vrai PCB, dirty false, diskChangedExternally false

### S1 — Regles, bibliotheque lib_TestPoint, schema (U3, 7 TP), mise a jour du PCB, placement des TP

Avant l etape :
- Sauvegarde de serie : N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\_sauvegarde_2026-12-16_avant_regles_schema (faite en S0).

#### S1-L01 — A01 : .kicad_dru final (hors MCP, edition de fichier autorisee) (SEQUENTIEL : un appel a la fois, dans l ordre, 1 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 4 | `copie de fichier (PowerShell Copy-Item)` | `{"source": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\_agents_pcb_2026-12-11\\coordination\\003\\correction_2026-12-16\\preparation\\003_FINAL.kicad_dru", "destination": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_dru"}` | fichier remplace (2 696 octets, LF, SHA-256 2386A195…36FB = UNIFIE_2026-12-16) ; l ancien (2 465 octets, 7F060A7B…) est dans la sauvegarde ; controle : Get-FileHash : 2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB |

Controle du lot : & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\regles" --nom regles -> "DRU charge par KiCad (canari) : OUI {vias: 68, assertion_canari: 68}", 83 violations = 64 track_width + 12 silk_over_copper + 3 silk_overlap + 3 text_height + 1 lib_footprint_mismatch

#### S1-L02 — A01 : classes du .kicad_pro (une par une, meme fichier) (SEQUENTIEL : un appel a la fois, dans l ordre, 3 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 5 | `mcp__kicad__create_netclass` | `{"name": "Default", "traceWidth": 0.508, "clearance": 0.3, "viaDiameter": 0.7, "viaDrill": 0.3}` | persisted: true ; Default 0,3/0,3 via 0,7/0,3 -> 0,508/0,3 via 0,7/0,3 (seule track_width change sur le 003) |
| 6 | `mcp__kicad__create_netclass` | `{"name": "GND", "traceWidth": 0.508, "clearance": 0.3, "viaDiameter": 0.7, "viaDrill": 0.3}` | persisted: true ; GND track_width 0,5 -> 0,508 (clearance 0,3, via 0,7/0,3 inchanges) |
| 7 | `mcp__kicad__create_netclass` | `{"name": "Alim_5V", "traceWidth": 0.508, "clearance": 0.3, "viaDiameter": 0.8, "viaDrill": 0.4}` | persisted: true ; Alim_5V track_width 0,5 -> 0,508 (clearance 0,3, via 0,8/0,4 inchanges) |

Controle du lot : diff JSON du .kicad_pro avant/apres : seules net_settings.classes[Default].track_width 0,3->0,508, [GND].track_width 0,5->0,508, [Alim_5V].track_width 0,5->0,508 changent ; netclass_patterns : 14 entrees inchangees ; si un pattern ou une autre classe change : restaurer le .kicad_pro de N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\_sauvegarde_2026-12-16_avant_regles_schema et passer GND/Alim_5V en NON CORRIGE (largeur de routage par defaut seulement, sans effet DRC)

#### S1-L03 — C04 : lib_TestPoint copiee du 001 et inscrite en ${KIPRJMOD} (lot PARALLELE : un seul message, 3 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 8 | `copie de dossier (PowerShell Copy-Item -Recurse, AVANT les 2 appels)` | `{"source": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\001_Controlleur_PWM\\Projet KICAD 10.0\\001_Controlleur_PWM\\lib_TestPoint", "destination": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\lib_TestPoint"}` | 3 fichiers : TestPoint_EPTM.kicad_sym (2 198 o), TP_Boucle_D2.2mm_Drill1.0mm.kicad_mod (2 260 o), TP_Boucle_D2.2mm_Drill1.0mm_GND.kicad_mod (2 604 o) |
| 9 | `mcp__kicad__register_footprint_library` | `{"libraryPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\lib_TestPoint\\TestPoint_EPTM.pretty", "libraryName": "TestPoint_EPTM", "projectPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_pro", "scope": "project", "description": "Points de test EPTM (boucle / fil)"}` | fp-lib-table : + (lib (name "TestPoint_EPTM") ... (uri "${KIPRJMOD}/lib_TestPoint/TestPoint_EPTM.pretty") ...) |
| 10 | `mcp__kicad__register_symbol_library` | `{"libraryPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\lib_TestPoint\\TestPoint_EPTM.kicad_sym", "libraryName": "TestPoint_EPTM", "projectPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_pro", "scope": "project", "description": "Points de test EPTM"}` | sym-lib-table : + ${KIPRJMOD}/lib_TestPoint/TestPoint_EPTM.kicad_sym |

Controle du lot : fp-lib-table et sym-lib-table : 3 -> 4 bibliotheques, ligne ${KIPRJMOD}/lib_TestPoint/TestPoint_EPTM.pretty et .kicad_sym ; 3 fichiers de lib_TestPoint aux memes SHA-256 que le 001

#### S1-L04 — A07 valeur de U3 + A04 7 symboles TP (feuille racine, zone vide mesuree x 20-140 / y 140-160) (lot PARALLELE : un seul message, 8 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 11 | `mcp__kicad__edit_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "reference": "U3", "value": "PIC18F45K22-I/PT"}` | U3 (uuid b51cd94b-a3d1-4e1e-b9b6-0fbc54e8a132, (53,34 ; 97,79)) : Value PIC18F45K22-IP -> PIC18F45K22-I/PT |
| 12 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP1", "value": "B", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 60.96, "y": 144.78}, "angle": 0}` | TP1 pose en (60.96 ; 144.78), broche 1 au meme point (symbole : pin at 0 0, longueur 2,54 vers +x), valeur B, empreinte TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm |
| 13 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP2", "value": "A", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 86.36, "y": 144.78}, "angle": 0}` | TP2 pose en (86.36 ; 144.78), broche 1 au meme point (symbole : pin at 0 0, longueur 2,54 vers +x), valeur A, empreinte TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm |
| 14 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP3", "value": "12V", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 35.56, "y": 144.78}, "angle": 0}` | TP3 pose en (35.56 ; 144.78), broche 1 au meme point (symbole : pin at 0 0, longueur 2,54 vers +x), valeur 12V, empreinte TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm |
| 15 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP4", "value": "VDD", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 111.76, "y": 144.78}, "angle": 0}` | TP4 pose en (111.76 ; 144.78), broche 1 au meme point (symbole : pin at 0 0, longueur 2,54 vers +x), valeur VDD, empreinte TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm |
| 16 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP5", "value": "GND", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm_GND", "position": {"x": 60.96, "y": 154.94}, "angle": 0}` | TP5 pose en (60.96 ; 154.94), broche 1 au meme point (symbole : pin at 0 0, longueur 2,54 vers +x), valeur GND, empreinte TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm_GND |
| 17 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP6", "value": "GND", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm_GND", "position": {"x": 86.36, "y": 154.94}, "angle": 0}` | TP6 pose en (86.36 ; 154.94), broche 1 au meme point (symbole : pin at 0 0, longueur 2,54 vers +x), valeur GND, empreinte TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm_GND |
| 18 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "TestPoint_EPTM:TP", "reference": "TP7", "value": "DAC", "footprint": "TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm", "position": {"x": 35.56, "y": 154.94}, "angle": 0}` | TP7 pose en (35.56 ; 154.94), broche 1 au meme point (symbole : pin at 0 0, longueur 2,54 vers +x), valeur DAC, empreinte TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm |

Controle du lot : run_erc(schematicPath) : 0 erreur ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\diff_sch.py" --avant "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\_sauvegarde_2026-12-16_avant_regles_schema\003_Contrôleur_Phares_Aileron.kicad_sch" --apres "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_Contrôleur_Phares_Aileron.kicad_sch" : + 7 symboles TP1-TP7 (+ lib_symbols TestPoint_EPTM:TP), ~ U3 Value

#### S1-L05 — A04 : liaisons des 7 TP (global_label ou symbole GND sur la broche) (lot PARALLELE : un seul message, 7 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 19 | `mcp__kicad__add_schematic_net_label` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "netName": "B", "componentRef": "TP1", "pinNumber": "1", "labelType": "global_label"}` | global_label B sur la broche 1 de TP1 (snapped_to_pin), oriente vers la gauche ; net deja global sur le schema (label global B existant) : pas de same_local_global_label |
| 20 | `mcp__kicad__add_schematic_net_label` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "netName": "A", "componentRef": "TP2", "pinNumber": "1", "labelType": "global_label"}` | global_label A sur la broche 1 de TP2 (snapped_to_pin), oriente vers la gauche ; net deja global sur le schema (label global A existant) : pas de same_local_global_label |
| 21 | `mcp__kicad__add_schematic_net_label` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "netName": "BUS_12V_F", "componentRef": "TP3", "pinNumber": "1", "labelType": "global_label"}` | global_label BUS_12V_F sur la broche 1 de TP3 (snapped_to_pin), oriente vers la gauche ; net deja global sur le schema (label global BUS_12V_F existant) : pas de same_local_global_label |
| 22 | `mcp__kicad__add_schematic_net_label` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "netName": "VDD", "componentRef": "TP4", "pinNumber": "1", "labelType": "global_label"}` | global_label VDD sur la broche 1 de TP4 (snapped_to_pin), oriente vers la gauche ; net deja global sur le schema (label global VDD existant) : pas de same_local_global_label |
| 23 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "power:GND", "position": {"x": 60.96, "y": 154.94}, "angle": 0}` | symbole GND (#PWR suivant libre) dont la broche est sur la broche 1 de TP5 (60.96 ; 154.94) ; MCP_CAPACITES : PWR_FLAG/alimentation au milieu d un fil = non connecte, ici sur une broche |
| 24 | `mcp__kicad__add_schematic_component` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "symbol": "power:GND", "position": {"x": 86.36, "y": 154.94}, "angle": 0}` | symbole GND (#PWR suivant libre) dont la broche est sur la broche 1 de TP6 (86.36 ; 154.94) ; MCP_CAPACITES : PWR_FLAG/alimentation au milieu d un fil = non connecte, ici sur une broche |
| 25 | `mcp__kicad__add_schematic_net_label` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "netName": "PCB_ADC", "componentRef": "TP7", "pinNumber": "1", "labelType": "global_label"}` | global_label PCB_ADC sur la broche 1 de TP7 (snapped_to_pin), oriente vers la gauche ; net deja global sur le schema (label global PCB_ADC existant) : pas de same_local_global_label |

Controle du lot : get_schematic_pin_locations(TP1..TP7) AVANT ce lot : broche 1 = position du symbole ; apres : run_erc 0 erreur (aucun pin_not_connected), list_schematic_labels(labelType="global") : +5 ; diff_sch : +5 global_label, +2 #PWR GND

#### S1-L06 — Mise a jour du PCB depuis le schema : dryRun puis reel (SEQUENTIEL : un appel a la fois, dans l ordre, 2 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 26 | `mcp__kicad__sync_schematic_to_board` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_contrôleur_phares_aileron.kicad_pcb", "dryRun": true}` | liste : +7 empreintes (TP1-TP7, nets B, A, BUS_12V_F, VDD, GND, GND, PCB_ADC), U3 value -> PIC18F45K22-I/PT ; aucun autre changement de net ; rien d ecrit (taille et date du PCB inchangees) |
| 27 | `mcp__kicad__sync_schematic_to_board` | `{"schematicPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_Contrôleur_Phares_Aileron.kicad_sch", "boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_contrôleur_phares_aileron.kicad_pcb"}` | exactement la liste du dryRun |

Controle du lot : netcompare 0 ; diff_pcb (sauvegarde S1 -> PCB) : +7 empreintes TP1-TP7 en (0 ; 0), ~U3 property[Value], eventuellement property[Description] d empreintes (vu sur le 004) ; rien d autre

#### S1-L07 — A04 : placement immediat des 7 TP (poses en 0 ; 0 par la sync) (lot PARALLELE : un seul message, 7 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 28 | `mcp__kicad__move_component` | `{"reference": "TP1", "position": {"x": 175.004, "y": 85.0, "unit": "mm"}, "rotation": 90}` | TP1 (B) en (175.004 ; 85.000) a 90 deg ; etiquette ${VALUE} "B" F.SilkS + F.Cu a 3,9 mm (local +x) |
| 29 | `mcp__kicad__move_component` | `{"reference": "TP2", "position": {"x": 181.007, "y": 90.2, "unit": "mm"}, "rotation": 270}` | TP2 (A) en (181.007 ; 90.200) a 270 deg ; etiquette ${VALUE} "A" F.SilkS + F.Cu a 3,9 mm (local +x) |
| 30 | `mcp__kicad__move_component` | `{"reference": "TP3", "position": {"x": 170.967, "y": 97.0, "unit": "mm"}, "rotation": 90}` | TP3 (BUS_12V_F) en (170.967 ; 97.000) a 90 deg ; etiquette ${VALUE} "12V" F.SilkS + F.Cu a 3,9 mm (local +x) |
| 31 | `mcp__kicad__move_component` | `{"reference": "TP4", "position": {"x": 159.0, "y": 88.3, "unit": "mm"}, "rotation": 0}` | TP4 (VDD) en (159.000 ; 88.300) a 0 deg ; etiquette ${VALUE} "VDD" F.SilkS + F.Cu a 3,9 mm (local +x) |
| 32 | `mcp__kicad__move_component` | `{"reference": "TP5", "position": {"x": 169.0, "y": 76.0, "unit": "mm"}, "rotation": 0}` | TP5 (GND) en (169.000 ; 76.000) a 0 deg ; etiquette ${VALUE} "GND" F.SilkS + F.Cu a 3,9 mm (local +x) |
| 33 | `mcp__kicad__move_component` | `{"reference": "TP6", "position": {"x": 103.0, "y": 130.0, "unit": "mm"}, "rotation": 90}` | TP6 (GND) en (103.000 ; 130.000) a 90 deg ; etiquette ${VALUE} "GND" F.SilkS + F.Cu a 3,9 mm (local +x) |
| 34 | `mcp__kicad__move_component` | `{"reference": "TP7", "position": {"x": 144.0, "y": 106.0, "unit": "mm"}, "rotation": 0}` | TP7 (PCB_ADC) en (144.000 ; 106.000) a 0 deg ; etiquette ${VALUE} "DAC" F.SilkS + F.Cu a 3,9 mm (local +x) |

Controle du lot : get_component_pads(TP1..TP7) : pastille 2,2 / 1,0 au centre prevu, net prevu ; diff_pcb --types footprint : 7 empreintes a la position prevue

Apres l etape :
- Fin de S1 : & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\fin" --nom fin ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\netcompare.py" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --sch "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_Contrôleur_Phares_Aileron.kicad_sch" --kicad-cli "C:\Users\Student\AppData\Local\Programs\KiCad\10.0\bin\kicad-cli.exe" --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\fin\netcompare.json" ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\pcbcheck.py" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --rules "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\regles_unifiees.json" --card 003 --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\fin\pcbcheck.json" ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\pcbcheck_derog.py" --pcbcheck "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\fin\pcbcheck.json" --derog "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\derogations.json" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S1\fin\derog.json"
- Attendu fin S1 : netcompare 0 (73 composants = 66 + 7 TP) ; ERC 0 erreur, 11 avertissements (aucun nouveau, le symbole TestPoint_EPTM:TP n a pas donne de lib_symbol_mismatch sur le 004) ; DRC : 64 track_width (A03 pas encore faite) + avertissements de serigraphie, 1 non connecte (TP7 / PCB_ADC, raccorde en S2) ; pcbcheck "point de test requis absent" 5 -> 0.

### S2 — Cuivre : A02 14 vias (avant A03), A03 64 segments, extremites VDD, coupes des TP, piste PCB_ADC

Avant l etape :
- Sauvegarde de serie : N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\_sauvegarde_2026-12-16_avant_pcb_cuivre (copie du dossier projet, sans backups) ; mesures de depart = fin de S1 (& "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\depart" --nom depart).
- Les uuid des vias et segments recrees changent : noter la correspondance ancien -> nouveau (diff_pcb).

#### S2-L01 — A02 : suppression des 14 vias a deplacer (lot PARALLELE : un seul message, 14 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 35 | `mcp__kicad__delete_trace` | `{"traceUuid": "284e9262-e3b1-4019-bd30-629a7bb34db6"}` | via 284e9262 CMD_REL_URGENCE (128.5000 ; 96.0000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 36 | `mcp__kicad__delete_trace` | `{"traceUuid": "e3e851f5-5572-4ff3-857d-32cfd599d690"}` | via e3e851f5 CMD_REL_URGENCE (134.2000 ; 94.3000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 37 | `mcp__kicad__delete_trace` | `{"traceUuid": "9291a53f-4a7e-49fe-bec1-c9c6bc564504"}` | via 9291a53f DB0 (122.8000 ; 93.6000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 38 | `mcp__kicad__delete_trace` | `{"traceUuid": "77b310a9-d9eb-4377-b9d6-ed357b579367"}` | via 77b310a9 DB0 (125.5000 ; 92.0000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 39 | `mcp__kicad__delete_trace` | `{"traceUuid": "5aea7293-9be1-4c46-b76b-dbcb89741573"}` | via 5aea7293 DB1 (123.1000 ; 91.2000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 40 | `mcp__kicad__delete_trace` | `{"traceUuid": "00f98d94-2759-4bc2-97c7-53effef48684"}` | via 00f98d94 DIR (134.2000 ; 90.7000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 41 | `mcp__kicad__delete_trace` | `{"traceUuid": "95bd29c2-cb06-4488-8ba9-77ce9f524cef"}` | via 95bd29c2 GND (130.8000 ; 98.9000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 42 | `mcp__kicad__delete_trace` | `{"traceUuid": "f6f6f49e-a996-4f9d-b410-783843ca809e"}` | via f6f6f49e GND (133.0015 ; 117.7140) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 43 | `mcp__kicad__delete_trace` | `{"traceUuid": "74b9c60d-d7d9-41dc-b16d-64f72ef4dde0"}` | via 74b9c60d GND (145.5015 ; 117.7140) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 44 | `mcp__kicad__delete_trace` | `{"traceUuid": "53f135fc-d113-445d-86d2-b01f746e73fb"}` | via 53f135fc GND (177.0015 ; 117.7140) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 45 | `mcp__kicad__delete_trace` | `{"traceUuid": "ce3b9574-7529-4834-a5b8-4addcc070f66"}` | via ce3b9574 GND (188.5015 ; 117.7140) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 46 | `mcp__kicad__delete_trace` | `{"traceUuid": "066fcefd-848c-43d8-b90c-420695549387"}` | via 066fcefd RX1 (141.1000 ; 85.6000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 47 | `mcp__kicad__delete_trace` | `{"traceUuid": "b5a1f53f-8531-414b-8c73-2383e8a4827f"}` | via b5a1f53f TX1 (137.6000 ; 87.2000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |
| 48 | `mcp__kicad__delete_trace` | `{"traceUuid": "da2a21fe-57eb-4ea5-a3c7-360aa386adb3"}` | via da2a21fe TX1 (143.4000 ; 87.2000) 0.7/0.3 supprime (zone de goutte laissee en place, sans effet DRC vu sur le 004) |

Controle du lot : diff_pcb --types via : -14 vias (uuid de la liste)

#### S2-L02a — A02 : suppression des segments poses sur ces vias (1/2) (lot PARALLELE : un seul message, 10 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 49 | `mcp__kicad__delete_trace` | `{"traceUuid": "02b1caa1-20a8-4427-93d4-19824c3aa755"}` | segment 02b1caa1 CMD_REL_URGENCE F.Cu 0.508 supprime (extremite libre (129.2000 ; 96.7000) gardee par le nouveau segment) |
| 50 | `mcp__kicad__delete_trace` | `{"traceUuid": "b7473ee5-4ab6-456f-889b-01d6c63799b6"}` | segment b7473ee5 CMD_REL_URGENCE B.Cu 0.508 supprime (extremite libre (130.2000 ; 94.3000) gardee par le nouveau segment) |
| 51 | `mcp__kicad__delete_trace` | `{"traceUuid": "6ebf9630-8555-4c6f-b277-d1d87ac35d36"}` | segment 6ebf9630 CMD_REL_URGENCE F.Cu 0.508 supprime (extremite libre (130.2000 ; 94.3000) gardee par le nouveau segment) |
| 52 | `mcp__kicad__delete_trace` | `{"traceUuid": "d5ab9b5f-3dca-4893-b8c6-e5bab00a618a"}` | segment d5ab9b5f CMD_REL_URGENCE B.Cu 0.508 supprime (extremite libre (135.0000 ; 95.1000) gardee par le nouveau segment) |
| 53 | `mcp__kicad__delete_trace` | `{"traceUuid": "132d6aab-da46-4d67-ae41-eccb994c2196"}` | segment 132d6aab DB0 F.Cu 0.508 supprime (extremite libre (110.7000 ; 93.6000) gardee par le nouveau segment) |
| 54 | `mcp__kicad__delete_trace` | `{"traceUuid": "936cbc8e-6ae0-4a67-8f00-810eaa7a17ee"}` | segment 936cbc8e DB0 B.Cu 0.508 supprime (extremite libre (123.9000 ; 93.6000) gardee par le nouveau segment) |
| 55 | `mcp__kicad__delete_trace` | `{"traceUuid": "972b75bc-ec1f-431e-8560-e1994244e94f"}` | segment 972b75bc DB0 F.Cu 0.508 supprime (extremite libre (124.3000 ; 92.0000) gardee par le nouveau segment) |
| 56 | `mcp__kicad__delete_trace` | `{"traceUuid": "6d0ffd19-3400-4acd-b4cd-5cb3b7930d63"}` | segment 6d0ffd19 DB0 B.Cu 0.508 supprime (extremite libre (123.9000 ; 93.6000) gardee par le nouveau segment) |
| 57 | `mcp__kicad__delete_trace` | `{"traceUuid": "5db15e61-2b9a-4ff2-888c-e16d2575709e"}` | segment 5db15e61 DIR F.Cu 0.508 supprime (extremite libre (132.4000 ; 88.9000) gardee par le nouveau segment) |
| 58 | `mcp__kicad__delete_trace` | `{"traceUuid": "0b2f8604-1b9a-4f06-9577-ed66a2eefe76"}` | segment 0b2f8604 DIR B.Cu 0.508 supprime (extremite libre (141.5000 ; 90.7000) gardee par le nouveau segment) |

Controle du lot : diff_pcb --types segment : -10 segments

#### S2-L02b — A02 : suppression des segments poses sur ces vias (2/2) (lot PARALLELE : un seul message, 9 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 59 | `mcp__kicad__delete_trace` | `{"traceUuid": "874ad5a9-3d84-4c61-8ffa-fe4f7525ee18"}` | segment 874ad5a9 GND F.Cu 0.508 supprime (extremite libre (133.8500 ; 118.5625) gardee par le nouveau segment) |
| 60 | `mcp__kicad__delete_trace` | `{"traceUuid": "64422c34-418c-4b42-940f-bb6c41b56e98"}` | segment 64422c34 GND F.Cu 0.508 supprime (extremite libre (146.3500 ; 118.5625) gardee par le nouveau segment) |
| 61 | `mcp__kicad__delete_trace` | `{"traceUuid": "dcfd2666-f84d-4a18-a11b-46c74e7c3adf"}` | segment dcfd2666 GND F.Cu 0.508 supprime (extremite libre (177.8500 ; 118.5625) gardee par le nouveau segment) |
| 62 | `mcp__kicad__delete_trace` | `{"traceUuid": "d3a01496-21ca-4d25-8a58-9970732fc457"}` | segment d3a01496 GND F.Cu 0.508 supprime (extremite libre (189.3500 ; 118.5625) gardee par le nouveau segment) |
| 63 | `mcp__kicad__delete_trace` | `{"traceUuid": "38100ca7-f2c2-4a1d-9c43-ba2e2d15179f"}` | segment 38100ca7 RX1 F.Cu 0.508 supprime (extremite libre (134.7000 ; 85.6000) gardee par le nouveau segment) |
| 64 | `mcp__kicad__delete_trace` | `{"traceUuid": "89b3c7db-957b-4d73-9c72-7baac079cc78"}` | segment 89b3c7db RX1 B.Cu 0.508 supprime (extremite libre (144.1000 ; 85.6000) gardee par le nouveau segment) |
| 65 | `mcp__kicad__delete_trace` | `{"traceUuid": "1dc074e4-839d-4ec5-a276-bff00ab742bc"}` | segment 1dc074e4 TX1 F.Cu 0.508 supprime (extremite libre (136.8000 ; 88.0000) gardee par le nouveau segment) |
| 66 | `mcp__kicad__delete_trace` | `{"traceUuid": "780e7315-f99c-4405-8aa1-362bde0f19b8"}` | segment 780e7315 TX1 B.Cu 0.508 supprime (extremite libre (143.4000 ; 87.2000) gardee par le nouveau segment) |
| 67 | `mcp__kicad__delete_trace` | `{"traceUuid": "b37831a7-9049-4cb3-8a33-1a1f7492f8d2"}` | segment b37831a7 TX1 F.Cu 0.508 supprime (extremite libre (144.6000 ; 87.2000) gardee par le nouveau segment) |

Controle du lot : diff_pcb --types segment : -9 segments

#### S2-L03 — A02 : 14 nouveaux vias aux positions de plan_3 (0 ecart R06 ; 0 violation a 0,30 et 0,35) (lot PARALLELE : un seul message, 14 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 68 | `mcp__kicad__add_via` | `{"net": "CMD_REL_URGENCE", "position": {"x": 128.5, "y": 95.9, "unit": "mm"}}` | via CMD_REL_URGENCE en (128.5000 ; 95.9000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_284e9262 |
| 69 | `mcp__kicad__add_via` | `{"net": "CMD_REL_URGENCE", "position": {"x": 133.9, "y": 94.3, "unit": "mm"}}` | via CMD_REL_URGENCE en (133.9000 ; 94.3000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_e3e851f5 |
| 70 | `mcp__kicad__add_via` | `{"net": "DB0", "position": {"x": 122.5, "y": 93.6, "unit": "mm"}}` | via DB0 en (122.5000 ; 93.6000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_9291a53f |
| 71 | `mcp__kicad__add_via` | `{"net": "DB0", "position": {"x": 126.0, "y": 92.0, "unit": "mm"}}` | via DB0 en (126.0000 ; 92.0000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_77b310a9 |
| 72 | `mcp__kicad__add_via` | `{"net": "DB1", "position": {"x": 122.5, "y": 90.75, "unit": "mm"}}` | via DB1 en (122.5000 ; 90.7500), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_5aea7293 |
| 73 | `mcp__kicad__add_via` | `{"net": "DIR", "position": {"x": 133.9, "y": 90.7, "unit": "mm"}}` | via DIR en (133.9000 ; 90.7000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_00f98d94 |
| 74 | `mcp__kicad__add_via` | `{"net": "GND", "position": {"x": 130.6, "y": 99.4, "unit": "mm"}}` | via GND en (130.6000 ; 99.4000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_95bd29c2 |
| 75 | `mcp__kicad__add_via` | `{"net": "GND", "position": {"x": 132.951, "y": 117.864, "unit": "mm"}}` | via GND en (132.9510 ; 117.8640), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_f6f6f49e |
| 76 | `mcp__kicad__add_via` | `{"net": "GND", "position": {"x": 145.451, "y": 117.864, "unit": "mm"}}` | via GND en (145.4510 ; 117.8640), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_74b9c60d |
| 77 | `mcp__kicad__add_via` | `{"net": "GND", "position": {"x": 176.951, "y": 117.864, "unit": "mm"}}` | via GND en (176.9510 ; 117.8640), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_53f135fc |
| 78 | `mcp__kicad__add_via` | `{"net": "GND", "position": {"x": 188.552, "y": 117.964, "unit": "mm"}}` | via GND en (188.5520 ; 117.9640), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_ce3b9574 |
| 79 | `mcp__kicad__add_via` | `{"net": "RX1", "position": {"x": 138.9, "y": 85.45, "unit": "mm"}}` | via RX1 en (138.9000 ; 85.4500), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_066fcefd |
| 80 | `mcp__kicad__add_via` | `{"net": "TX1", "position": {"x": 137.2, "y": 87.2, "unit": "mm"}}` | via TX1 en (137.2000 ; 87.2000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_b5a1f53f |
| 81 | `mcp__kicad__add_via` | `{"net": "TX1", "position": {"x": 143.8, "y": 87.2, "unit": "mm"}}` | via TX1 en (143.8000 ; 87.2000), size 0,6 ou 0,7 (reglage de session), drill 0,3, free yes, sans teardrops ; rend VIA_da2a21fe |

Controle du lot : lire dans chaque reponse uuid et size ; drill doit etre 0,3 (sinon arret : aucun outil ne change le percage)

#### S2-L04 — A02 : taille 0,7 des vias rendus en 0,6 (seulement ceux-la) (lot PARALLELE : un seul message, 14 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 82 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_284e9262}}", "width": 0.7}` | via neuf CMD_REL_URGENCE : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 83 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_e3e851f5}}", "width": 0.7}` | via neuf CMD_REL_URGENCE : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 84 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_9291a53f}}", "width": 0.7}` | via neuf DB0 : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 85 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_77b310a9}}", "width": 0.7}` | via neuf DB0 : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 86 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_5aea7293}}", "width": 0.7}` | via neuf DB1 : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 87 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_00f98d94}}", "width": 0.7}` | via neuf DIR : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 88 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_95bd29c2}}", "width": 0.7}` | via neuf GND : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 89 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_f6f6f49e}}", "width": 0.7}` | via neuf GND : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 90 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_74b9c60d}}", "width": 0.7}` | via neuf GND : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 91 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_53f135fc}}", "width": 0.7}` | via neuf GND : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 92 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_ce3b9574}}", "width": 0.7}` | via neuf GND : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 93 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_066fcefd}}", "width": 0.7}` | via neuf RX1 : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 94 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_b5a1f53f}}", "width": 0.7}` | via neuf TX1 : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |
| 95 | `mcp__kicad__modify_trace` | `{"traceUuid": "{{VIA_da2a21fe}}", "width": 0.7}` | via neuf TX1 : size -> 0,7 (a ne faire que si add_via a rendu 0,6) |

Controle du lot : diff_pcb --types via : 14 vias neufs en 0,7/0,3 ; summarize_vias : 0 via 0,6

#### S2-L05a — A02 : segments recrees de l extremite libre au nouveau via (1/2) (lot PARALLELE : un seul message, 10 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 96 | `mcp__kicad__route_trace` | `{"start": {"x": 129.2, "y": 96.7, "unit": "mm"}, "end": {"x": 128.5, "y": 95.9, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "CMD_REL_URGENCE"}` | segment CMD_REL_URGENCE F.Cu 0.508 (129.2000 ; 96.7000) -> (128.5000 ; 95.9000) ; remplace 02b1caa1 |
| 97 | `mcp__kicad__route_trace` | `{"start": {"x": 130.2, "y": 94.3, "unit": "mm"}, "end": {"x": 128.5, "y": 95.9, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "CMD_REL_URGENCE"}` | segment CMD_REL_URGENCE B.Cu 0.508 (130.2000 ; 94.3000) -> (128.5000 ; 95.9000) ; remplace b7473ee5 |
| 98 | `mcp__kicad__route_trace` | `{"start": {"x": 130.2, "y": 94.3, "unit": "mm"}, "end": {"x": 133.9, "y": 94.3, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "CMD_REL_URGENCE"}` | segment CMD_REL_URGENCE F.Cu 0.508 (130.2000 ; 94.3000) -> (133.9000 ; 94.3000) ; remplace 6ebf9630 |
| 99 | `mcp__kicad__route_trace` | `{"start": {"x": 135.0, "y": 95.1, "unit": "mm"}, "end": {"x": 133.9, "y": 94.3, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "CMD_REL_URGENCE"}` | segment CMD_REL_URGENCE B.Cu 0.508 (135.0000 ; 95.1000) -> (133.9000 ; 94.3000) ; remplace d5ab9b5f |
| 100 | `mcp__kicad__route_trace` | `{"start": {"x": 110.7, "y": 93.6, "unit": "mm"}, "end": {"x": 122.5, "y": 93.6, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DB0"}` | segment DB0 F.Cu 0.508 (110.7000 ; 93.6000) -> (122.5000 ; 93.6000) ; remplace 132d6aab |
| 101 | `mcp__kicad__route_trace` | `{"start": {"x": 123.9, "y": 93.6, "unit": "mm"}, "end": {"x": 122.5, "y": 93.6, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "DB0"}` | segment DB0 B.Cu 0.508 (123.9000 ; 93.6000) -> (122.5000 ; 93.6000) ; remplace 936cbc8e |
| 102 | `mcp__kicad__route_trace` | `{"start": {"x": 124.3, "y": 92.0, "unit": "mm"}, "end": {"x": 126.0, "y": 92.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DB0"}` | segment DB0 F.Cu 0.508 (124.3000 ; 92.0000) -> (126.0000 ; 92.0000) ; remplace 972b75bc |
| 103 | `mcp__kicad__route_trace` | `{"start": {"x": 123.9, "y": 93.6, "unit": "mm"}, "end": {"x": 126.0, "y": 92.0, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "DB0"}` | segment DB0 B.Cu 0.508 (123.9000 ; 93.6000) -> (126.0000 ; 92.0000) ; remplace 6d0ffd19 |
| 104 | `mcp__kicad__route_trace` | `{"start": {"x": 132.4, "y": 88.9, "unit": "mm"}, "end": {"x": 133.9, "y": 90.7, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DIR"}` | segment DIR F.Cu 0.508 (132.4000 ; 88.9000) -> (133.9000 ; 90.7000) ; remplace 5db15e61 |
| 105 | `mcp__kicad__route_trace` | `{"start": {"x": 141.5, "y": 90.7, "unit": "mm"}, "end": {"x": 133.9, "y": 90.7, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "DIR"}` | segment DIR B.Cu 0.508 (141.5000 ; 90.7000) -> (133.9000 ; 90.7000) ; remplace 0b2f8604 |

Controle du lot : diff_pcb --types segment : +10 segments, meme net, couche, largeur 0,508 ; apres L05b : & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\g1_vias" --nom vias -> 0 non connecte de plus que fin S1, 0 clearance, 0 hole_clearance

#### S2-L05b — A02 : segments recrees de l extremite libre au nouveau via (2/2) (lot PARALLELE : un seul message, 12 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 106 | `mcp__kicad__route_trace` | `{"start": {"x": 133.85, "y": 118.5625, "unit": "mm"}, "end": {"x": 132.951, "y": 117.864, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | segment GND F.Cu 0.508 (133.8500 ; 118.5625) -> (132.9510 ; 117.8640) ; remplace 874ad5a9 |
| 107 | `mcp__kicad__route_trace` | `{"start": {"x": 146.35, "y": 118.5625, "unit": "mm"}, "end": {"x": 145.451, "y": 117.864, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | segment GND F.Cu 0.508 (146.3500 ; 118.5625) -> (145.4510 ; 117.8640) ; remplace 64422c34 |
| 108 | `mcp__kicad__route_trace` | `{"start": {"x": 177.85, "y": 118.5625, "unit": "mm"}, "end": {"x": 176.951, "y": 117.864, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | segment GND F.Cu 0.508 (177.8500 ; 118.5625) -> (176.9510 ; 117.8640) ; remplace dcfd2666 |
| 109 | `mcp__kicad__route_trace` | `{"start": {"x": 189.35, "y": 118.5625, "unit": "mm"}, "end": {"x": 188.552, "y": 117.964, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | segment GND F.Cu 0.508 (189.3500 ; 118.5625) -> (188.5520 ; 117.9640) ; remplace d3a01496 |
| 110 | `mcp__kicad__route_trace` | `{"start": {"x": 134.7, "y": 85.6, "unit": "mm"}, "end": {"x": 138.9, "y": 85.45, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "RX1"}` | segment RX1 F.Cu 0.508 (134.7000 ; 85.6000) -> (138.9000 ; 85.4500) ; remplace 38100ca7 |
| 111 | `mcp__kicad__route_trace` | `{"start": {"x": 144.1, "y": 85.6, "unit": "mm"}, "end": {"x": 138.9, "y": 85.45, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "RX1"}` | segment RX1 B.Cu 0.508 (144.1000 ; 85.6000) -> (138.9000 ; 85.4500) ; remplace 89b3c7db |
| 112 | `mcp__kicad__route_trace` | `{"start": {"x": 136.8, "y": 88.0, "unit": "mm"}, "end": {"x": 137.2, "y": 87.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "TX1"}` | segment TX1 F.Cu 0.508 (136.8000 ; 88.0000) -> (137.2000 ; 87.2000) ; remplace 1dc074e4 |
| 113 | `mcp__kicad__route_trace` | `{"start": {"x": 137.2, "y": 87.2, "unit": "mm"}, "end": {"x": 143.8, "y": 87.2, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "TX1"}` | segment TX1 B.Cu 0.508 (137.2000 ; 87.2000) -> (143.8000 ; 87.2000) ; segment commun aux deux vias TX1 deplaces |
| 114 | `mcp__kicad__route_trace` | `{"start": {"x": 144.6, "y": 87.2, "unit": "mm"}, "end": {"x": 143.8, "y": 87.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "TX1"}` | segment TX1 F.Cu 0.508 (144.6000 ; 87.2000) -> (143.8000 ; 87.2000) ; remplace b37831a7 |
| 115 | `mcp__kicad__route_trace` | `{"start": {"x": 123.1, "y": 91.2, "unit": "mm"}, "end": {"x": 122.5, "y": 90.75, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DB1"}` | troncon DB1 F.Cu 0.508 ancienne position (123.1000 ; 91.2000) -> nouveau via (122.5000 ; 90.7500) ; le segment b5bed25d reste en place |
| 116 | `mcp__kicad__route_trace` | `{"start": {"x": 123.1, "y": 91.2, "unit": "mm"}, "end": {"x": 122.5, "y": 90.75, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "DB1"}` | troncon DB1 B.Cu 0.508 ancienne position (123.1000 ; 91.2000) -> nouveau via (122.5000 ; 90.7500) ; le segment b70b1808 reste en place |
| 117 | `mcp__kicad__route_trace` | `{"start": {"x": 130.8, "y": 98.9, "unit": "mm"}, "end": {"x": 130.6, "y": 99.4, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"}` | troncon GND F.Cu 0.508 ancienne position (130.8000 ; 98.9000) -> nouveau via (130.6000 ; 99.4000) ; le segment 00dc4c01 reste en place |

Controle du lot : diff_pcb --types segment : +12 segments, meme net, couche, largeur 0,508 ; apres L05b : & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\g1_vias" --nom vias -> 0 non connecte de plus que fin S1, 0 clearance, 0 hole_clearance

#### S2-L06a — A03 : largeurs (modify_trace, uuid conserves) 1-15 / 60 (lot PARALLELE : un seul message, 15 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 118 | `mcp__kicad__modify_trace` | `{"traceUuid": "37c42fea-3678-4f33-a94a-520e78976352", "width": 0.508}` | segment 37c42fea : width 0,30 -> 0.508 |
| 119 | `mcp__kicad__modify_trace` | `{"traceUuid": "120ffd20-d037-49a4-a400-0d01149c6bc3", "width": 0.508}` | segment 120ffd20 : width 0,30 -> 0.508 |
| 120 | `mcp__kicad__modify_trace` | `{"traceUuid": "0e7bbca5-a80c-477f-8807-3baded1249d2", "width": 0.508}` | segment 0e7bbca5 : width 0,30 -> 0.508 |
| 121 | `mcp__kicad__modify_trace` | `{"traceUuid": "cb7474dd-d45d-49fd-8c02-2ed3d9534b00", "width": 0.508}` | segment cb7474dd : width 0,30 -> 0.508 |
| 122 | `mcp__kicad__modify_trace` | `{"traceUuid": "ddd222d7-717b-4031-91bb-ce8ead836ad6", "width": 0.508}` | segment ddd222d7 : width 0,30 -> 0.508 |
| 123 | `mcp__kicad__modify_trace` | `{"traceUuid": "de05ba1a-db6f-4814-a37a-8b6825b646b9", "width": 0.508}` | segment de05ba1a : width 0,30 -> 0.508 |
| 124 | `mcp__kicad__modify_trace` | `{"traceUuid": "bdc42db5-b900-4fe0-9066-b1e1685e96a6", "width": 0.508}` | segment bdc42db5 : width 0,30 -> 0.508 |
| 125 | `mcp__kicad__modify_trace` | `{"traceUuid": "d56f4391-672f-4582-9242-c0050d5e6f10", "width": 0.508}` | segment d56f4391 : width 0,30 -> 0.508 |
| 126 | `mcp__kicad__modify_trace` | `{"traceUuid": "daf08e16-60b4-46f6-872b-f652eed1311e", "width": 0.508}` | segment daf08e16 : width 0,30 -> 0.508 |
| 127 | `mcp__kicad__modify_trace` | `{"traceUuid": "e12e650f-4ce5-443f-95f8-74566f76584f", "width": 0.508}` | segment e12e650f : width 0,30 -> 0.508 |
| 128 | `mcp__kicad__modify_trace` | `{"traceUuid": "4e7f7699-a52a-4381-98e1-ff797cdcebde", "width": 0.508}` | segment 4e7f7699 : width 0,30 -> 0.508 |
| 129 | `mcp__kicad__modify_trace` | `{"traceUuid": "c0dfeca9-56b4-4484-abc2-bea1fdec9694", "width": 0.508}` | segment c0dfeca9 : width 0,30 -> 0.508 |
| 130 | `mcp__kicad__modify_trace` | `{"traceUuid": "79693c0d-f327-4e18-a3c6-346da8106dcd", "width": 0.508}` | segment 79693c0d : width 0,30 -> 0.508 |
| 131 | `mcp__kicad__modify_trace` | `{"traceUuid": "0b04e097-c185-4fda-a1d5-7f8658c4e009", "width": 0.508}` | segment 0b04e097 : width 0,30 -> 0.508 |
| 132 | `mcp__kicad__modify_trace` | `{"traceUuid": "36a5b1ca-2288-48f8-8c7f-a5289a79038c", "width": 0.508}` | segment 36a5b1ca : width 0,30 -> 0.508 |

Controle du lot : diff_pcb --types segment : 15 x "width 0.3 -> 0.508/0.381", 0 ajout, 0 retrait

#### S2-L06b — A03 : largeurs (modify_trace, uuid conserves) 16-30 / 60 (lot PARALLELE : un seul message, 15 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 133 | `mcp__kicad__modify_trace` | `{"traceUuid": "7c3fbf1d-dc21-475f-8b35-4d68f254d4c3", "width": 0.508}` | segment 7c3fbf1d : width 0,30 -> 0.508 |
| 134 | `mcp__kicad__modify_trace` | `{"traceUuid": "eb3f690f-e98f-4904-81af-6419ae13d6d2", "width": 0.508}` | segment eb3f690f : width 0,30 -> 0.508 |
| 135 | `mcp__kicad__modify_trace` | `{"traceUuid": "dc0eb286-a5e1-4af0-b462-108a6ada3baa", "width": 0.508}` | segment dc0eb286 : width 0,30 -> 0.508 |
| 136 | `mcp__kicad__modify_trace` | `{"traceUuid": "80777541-0af0-489b-ac86-3b458fb54f9c", "width": 0.381}` | segment 80777541 : width 0,30 -> 0.381 |
| 137 | `mcp__kicad__modify_trace` | `{"traceUuid": "1d1edbb8-7da6-4d03-95f4-3d88a1fa8f46", "width": 0.381}` | segment 1d1edbb8 : width 0,30 -> 0.381 |
| 138 | `mcp__kicad__modify_trace` | `{"traceUuid": "9c29eafe-f1de-4138-b991-b25bfc67c20b", "width": 0.508}` | segment 9c29eafe : width 0,30 -> 0.508 |
| 139 | `mcp__kicad__modify_trace` | `{"traceUuid": "06d54fd8-733e-47f5-93f7-bf25f00a99e4", "width": 0.508}` | segment 06d54fd8 : width 0,30 -> 0.508 |
| 140 | `mcp__kicad__modify_trace` | `{"traceUuid": "fa945715-01a0-4106-b22c-62d566b92f3d", "width": 0.508}` | segment fa945715 : width 0,30 -> 0.508 |
| 141 | `mcp__kicad__modify_trace` | `{"traceUuid": "d958b674-bbc0-49db-9140-7da7aa84a97b", "width": 0.381}` | segment d958b674 : width 0,30 -> 0.381 |
| 142 | `mcp__kicad__modify_trace` | `{"traceUuid": "54351211-2dcf-45f4-8cd1-7d3b93ba15ca", "width": 0.381}` | segment 54351211 : width 0,30 -> 0.381 |
| 143 | `mcp__kicad__modify_trace` | `{"traceUuid": "c5caeb96-20b5-465e-b899-5fe5679d9127", "width": 0.508}` | segment c5caeb96 : width 0,30 -> 0.508 |
| 144 | `mcp__kicad__modify_trace` | `{"traceUuid": "1127e678-9ef2-4c3e-be64-e7e4141a57c0", "width": 0.381}` | segment 1127e678 : width 0,30 -> 0.381 |
| 145 | `mcp__kicad__modify_trace` | `{"traceUuid": "c37631b6-6fab-4e26-9bfb-771c9a013175", "width": 0.508}` | segment c37631b6 : width 0,30 -> 0.508 |
| 146 | `mcp__kicad__modify_trace` | `{"traceUuid": "8cb83ad3-9ac1-43ff-947c-e557df1a381e", "width": 0.508}` | segment 8cb83ad3 : width 0,30 -> 0.508 |
| 147 | `mcp__kicad__modify_trace` | `{"traceUuid": "8f5669fb-feab-44b0-9960-744a809483f8", "width": 0.508}` | segment 8f5669fb : width 0,30 -> 0.508 |

Controle du lot : diff_pcb --types segment : 15 x "width 0.3 -> 0.508/0.381", 0 ajout, 0 retrait

#### S2-L06c — A03 : largeurs (modify_trace, uuid conserves) 31-45 / 60 (lot PARALLELE : un seul message, 15 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 148 | `mcp__kicad__modify_trace` | `{"traceUuid": "6478f2cc-6608-4c4d-9e90-9f396b16b3b5", "width": 0.508}` | segment 6478f2cc : width 0,30 -> 0.508 |
| 149 | `mcp__kicad__modify_trace` | `{"traceUuid": "08c73dcc-0e1d-470c-b513-2eaaef1327f3", "width": 0.508}` | segment 08c73dcc : width 0,30 -> 0.508 |
| 150 | `mcp__kicad__modify_trace` | `{"traceUuid": "9cf5c3e7-c5f6-4434-a269-1872ba3af9aa", "width": 0.508}` | segment 9cf5c3e7 : width 0,30 -> 0.508 |
| 151 | `mcp__kicad__modify_trace` | `{"traceUuid": "c33b279e-570d-46c0-b03f-cedeec96c756", "width": 0.508}` | segment c33b279e : width 0,30 -> 0.508 |
| 152 | `mcp__kicad__modify_trace` | `{"traceUuid": "6877fab1-babb-48a6-9c55-1c7c789f2a35", "width": 0.508}` | segment 6877fab1 : width 0,30 -> 0.508 |
| 153 | `mcp__kicad__modify_trace` | `{"traceUuid": "b9aa5f22-8d0c-49af-82ab-8f2468e4f935", "width": 0.508}` | segment b9aa5f22 : width 0,30 -> 0.508 |
| 154 | `mcp__kicad__modify_trace` | `{"traceUuid": "d6b70edf-1053-4f36-a0f7-ac2fac4ba019", "width": 0.508}` | segment d6b70edf : width 0,30 -> 0.508 |
| 155 | `mcp__kicad__modify_trace` | `{"traceUuid": "090285d3-46b0-4003-8482-b2f2e03eca7e", "width": 0.508}` | segment 090285d3 : width 0,30 -> 0.508 |
| 156 | `mcp__kicad__modify_trace` | `{"traceUuid": "691d974c-1c4c-42d4-b31a-8b74186571d5", "width": 0.508}` | segment 691d974c : width 0,30 -> 0.508 |
| 157 | `mcp__kicad__modify_trace` | `{"traceUuid": "b077c3e9-1b50-421e-8cca-3ab4c3e5e56b", "width": 0.508}` | segment b077c3e9 : width 0,30 -> 0.508 |
| 158 | `mcp__kicad__modify_trace` | `{"traceUuid": "4524b945-13a2-4bf1-b501-6a03f0ebd36c", "width": 0.508}` | segment 4524b945 : width 0,30 -> 0.508 |
| 159 | `mcp__kicad__modify_trace` | `{"traceUuid": "f5bd3bb0-98fd-484c-b2e3-8ea8818f9371", "width": 0.508}` | segment f5bd3bb0 : width 0,30 -> 0.508 |
| 160 | `mcp__kicad__modify_trace` | `{"traceUuid": "6fc589bc-d191-4bfb-a846-ff9313c2fbac", "width": 0.508}` | segment 6fc589bc : width 0,30 -> 0.508 |
| 161 | `mcp__kicad__modify_trace` | `{"traceUuid": "3e3c724e-4ba1-4db7-997d-0b2e078f7aa8", "width": 0.508}` | segment 3e3c724e : width 0,30 -> 0.508 |
| 162 | `mcp__kicad__modify_trace` | `{"traceUuid": "c1a7a6c5-2d45-4699-a3db-2013fa9995ec", "width": 0.381}` | segment c1a7a6c5 : width 0,30 -> 0.381 |

Controle du lot : diff_pcb --types segment : 15 x "width 0.3 -> 0.508/0.381", 0 ajout, 0 retrait

#### S2-L06d — A03 : largeurs (modify_trace, uuid conserves) 46-60 / 60 (lot PARALLELE : un seul message, 15 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 163 | `mcp__kicad__modify_trace` | `{"traceUuid": "5b72c4a1-8b0c-415c-b71e-93522fed3446", "width": 0.508}` | segment 5b72c4a1 : width 0,30 -> 0.508 |
| 164 | `mcp__kicad__modify_trace` | `{"traceUuid": "0c46c87c-d913-4022-bae8-de0861687818", "width": 0.508}` | segment 0c46c87c : width 0,30 -> 0.508 |
| 165 | `mcp__kicad__modify_trace` | `{"traceUuid": "aa0d722e-c889-44b8-96c2-ad38d23f9bb0", "width": 0.508}` | segment aa0d722e : width 0,30 -> 0.508 |
| 166 | `mcp__kicad__modify_trace` | `{"traceUuid": "cb423ffe-d6ef-4acb-86e2-c6084f2a1f90", "width": 0.508}` | segment cb423ffe : width 0,30 -> 0.508 |
| 167 | `mcp__kicad__modify_trace` | `{"traceUuid": "97305d0d-4c1d-4578-ac5b-e5d75d573d53", "width": 0.508}` | segment 97305d0d : width 0,30 -> 0.508 |
| 168 | `mcp__kicad__modify_trace` | `{"traceUuid": "d10b2e9e-b16e-45d7-84e2-6986c93777b4", "width": 0.508}` | segment d10b2e9e : width 0,30 -> 0.508 |
| 169 | `mcp__kicad__modify_trace` | `{"traceUuid": "41e54f92-915e-4ae2-9553-ac83b150f306", "width": 0.508}` | segment 41e54f92 : width 0,30 -> 0.508 |
| 170 | `mcp__kicad__modify_trace` | `{"traceUuid": "98c46bba-822b-4b9b-90b5-f812569ea934", "width": 0.508}` | segment 98c46bba : width 0,30 -> 0.508 |
| 171 | `mcp__kicad__modify_trace` | `{"traceUuid": "c15574b4-38f3-4326-a249-4236dd3724d6", "width": 0.508}` | segment c15574b4 : width 0,30 -> 0.508 |
| 172 | `mcp__kicad__modify_trace` | `{"traceUuid": "2cc26c2d-5e6f-453b-84d9-961a5717b6a7", "width": 0.508}` | segment 2cc26c2d : width 0,30 -> 0.508 |
| 173 | `mcp__kicad__modify_trace` | `{"traceUuid": "6944d93f-cdc0-401c-a17b-b22f347b3214", "width": 0.381}` | segment 6944d93f : width 0,30 -> 0.381 |
| 174 | `mcp__kicad__modify_trace` | `{"traceUuid": "9530eb15-e3b2-498f-8ed8-0c224726741e", "width": 0.508}` | segment 9530eb15 : width 0,30 -> 0.508 |
| 175 | `mcp__kicad__modify_trace` | `{"traceUuid": "dc4c3212-6448-4774-bb69-4c4838408c7e", "width": 0.381}` | segment dc4c3212 : width 0,30 -> 0.381 |
| 176 | `mcp__kicad__modify_trace` | `{"traceUuid": "456175f9-854c-4a23-92e3-f76bf77698b0", "width": 0.508}` | segment 456175f9 : width 0,30 -> 0.508 |
| 177 | `mcp__kicad__modify_trace` | `{"traceUuid": "72226390-98e8-4d99-a757-d5dcf75d1fc7", "width": 0.508}` | segment 72226390 : width 0,30 -> 0.508 |

Controle du lot : diff_pcb --types segment : 15 x "width 0.3 -> 0.508/0.381", 0 ajout, 0 retrait

#### S2-L07 — A03 extremites VDD + A04 coupes au centre des TP : suppressions (lot PARALLELE : un seul message, 6 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 178 | `mcp__kicad__delete_trace` | `{"traceUuid": "c6ce949a-a56e-4f9f-abee-e79f24833ef3"}` | segment VDD c6ce949a (x 134,70) supprime |
| 179 | `mcp__kicad__delete_trace` | `{"traceUuid": "d618a545-a445-4d74-b84d-27c9a7491f92"}` | segment VDD d618a545 (x 134,70) supprime |
| 180 | `mcp__kicad__delete_trace` | `{"traceUuid": "60f18847-544e-4b83-8ca7-47de81016815"}` | segment 60f18847 B (189.010 ; 85.000)-(166.000 ; 85.000) supprime pour le couper au centre de TP1 |
| 181 | `mcp__kicad__delete_trace` | `{"traceUuid": "cf84e176-b793-47d7-8f96-d5c60d9b0a36"}` | segment cf84e176 A (187.260 ; 90.200)-(166.000 ; 90.200) supprime pour le couper au centre de TP2 |
| 182 | `mcp__kicad__delete_trace` | `{"traceUuid": "ba1f902b-ec67-49a5-99af-ecd26b1841bc"}` | segment ba1f902b BUS_12V_F (187.000 ; 97.000)-(162.700 ; 97.000) supprime pour le couper au centre de TP3 |
| 183 | `mcp__kicad__delete_trace` | `{"traceUuid": "f45954ac-ace5-45fa-b609-3162c069301e"}` | segment f45954ac VDD (159.000 ; 99.640)-(159.000 ; 82.000) supprime pour le couper au centre de TP4 |

Controle du lot : diff_pcb --types segment : -6 (c6ce949a, d618a545, 60f18847, cf84e176, ba1f902b, f45954ac)

#### S2-L08 — A03 extremites VDD (x 134,75) + A04 demi-segments jusqu au centre des TP + piste PCB_ADC (lot PARALLELE : un seul message, 11 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 184 | `mcp__kicad__route_trace` | `{"start": {"x": 133.8, "y": 95.75, "unit": "mm"}, "end": {"x": 134.75, "y": 96.7, "unit": "mm"}, "layer": "F.Cu", "width": 0.381, "net": "VDD"}` | VDD 0,381 (133.80 ; 95.75) -> (134.75 ; 96.70) (remplace c6ce949a, decale de 0,05 mm en x) |
| 185 | `mcp__kicad__route_trace` | `{"start": {"x": 134.75, "y": 96.7, "unit": "mm"}, "end": {"x": 134.75, "y": 99.5, "unit": "mm"}, "layer": "F.Cu", "width": 0.381, "net": "VDD"}` | VDD 0,381 (134.75 ; 96.70) -> (134.75 ; 99.50) (remplace d618a545, decale de 0,05 mm en x) |
| 186 | `mcp__kicad__route_trace` | `{"start": {"x": 189.01, "y": 85.0, "unit": "mm"}, "end": {"x": 175.004, "y": 85.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "B"}` | B F.Cu 0.508 (189.010 ; 85.000) -> (175.004 ; 85.000) : demi-segment de 60f18847, extremite au centre de TP1 |
| 187 | `mcp__kicad__route_trace` | `{"start": {"x": 175.004, "y": 85.0, "unit": "mm"}, "end": {"x": 166.0, "y": 85.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "B"}` | B F.Cu 0.508 (175.004 ; 85.000) -> (166.000 ; 85.000) : demi-segment de 60f18847, extremite au centre de TP1 |
| 188 | `mcp__kicad__route_trace` | `{"start": {"x": 187.26, "y": 90.2, "unit": "mm"}, "end": {"x": 181.007, "y": 90.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"}` | A F.Cu 0.508 (187.260 ; 90.200) -> (181.007 ; 90.200) : demi-segment de cf84e176, extremite au centre de TP2 |
| 189 | `mcp__kicad__route_trace` | `{"start": {"x": 181.007, "y": 90.2, "unit": "mm"}, "end": {"x": 166.0, "y": 90.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"}` | A F.Cu 0.508 (181.007 ; 90.200) -> (166.000 ; 90.200) : demi-segment de cf84e176, extremite au centre de TP2 |
| 190 | `mcp__kicad__route_trace` | `{"start": {"x": 187.0, "y": 97.0, "unit": "mm"}, "end": {"x": 170.967, "y": 97.0, "unit": "mm"}, "layer": "F.Cu", "width": 1.27, "net": "BUS_12V_F"}` | BUS_12V_F F.Cu 1.270 (187.000 ; 97.000) -> (170.967 ; 97.000) : demi-segment de ba1f902b, extremite au centre de TP3 |
| 191 | `mcp__kicad__route_trace` | `{"start": {"x": 170.967, "y": 97.0, "unit": "mm"}, "end": {"x": 162.7, "y": 97.0, "unit": "mm"}, "layer": "F.Cu", "width": 1.27, "net": "BUS_12V_F"}` | BUS_12V_F F.Cu 1.270 (170.967 ; 97.000) -> (162.700 ; 97.000) : demi-segment de ba1f902b, extremite au centre de TP3 |
| 192 | `mcp__kicad__route_trace` | `{"start": {"x": 159.0, "y": 99.64, "unit": "mm"}, "end": {"x": 159.0, "y": 88.3, "unit": "mm"}, "layer": "F.Cu", "width": 1.27, "net": "VDD"}` | VDD F.Cu 1.270 (159.000 ; 99.640) -> (159.000 ; 88.300) : demi-segment de f45954ac, extremite au centre de TP4 |
| 193 | `mcp__kicad__route_trace` | `{"start": {"x": 159.0, "y": 88.3, "unit": "mm"}, "end": {"x": 159.0, "y": 82.0, "unit": "mm"}, "layer": "F.Cu", "width": 1.27, "net": "VDD"}` | VDD F.Cu 1.270 (159.000 ; 88.300) -> (159.000 ; 82.000) : demi-segment de f45954ac, extremite au centre de TP4 |
| 194 | `mcp__kicad__route_trace` | `{"start": {"x": 137.9, "y": 106.0, "unit": "mm"}, "end": {"x": 144.0, "y": 106.0, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "PCB_ADC"}` | PCB_ADC B.Cu 0,508 (137,9 ; 106,0) -> (144,0 ; 106,0) : depart sur le segment fd377000 (x 137,9, y 99,5-113,6), arrivee au centre de TP7 (plan_4 : 106,046 ramene a 106,0 pour un segment horizontal) |

Controle du lot : diff_pcb --types segment : +11 ; puis refill_zones (S2-L09)

#### S2-L09 — Re-remplissage des zones (SEQUENTIEL : un appel a la fois, dans l ordre, 1 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 195 | `mcp__kicad__refill_zones` | `{}` | 2 plans GND + 234 gouttes re-remplis ; ecrit sur disque sans .mcp-backups (F2) |

Controle du lot : apres : fin de S2 (DRC, netcompare, pcbcheck, pcbcheck_derog)

Apres l etape :
- Fin de S2 : & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\fin" --nom fin ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\netcompare.py" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --sch "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_Contrôleur_Phares_Aileron.kicad_sch" --kicad-cli "C:\Users\Student\AppData\Local\Programs\KiCad\10.0\bin\kicad-cli.exe" --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\fin\netcompare.json" ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\pcbcheck.py" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --rules "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\regles_unifiees.json" --card 003 --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\fin\pcbcheck.json" ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\pcbcheck_derog.py" --pcbcheck "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\fin\pcbcheck.json" --derog "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\derogations.json" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S2\fin\derog.json"
- Attendu fin S2 (simulation) : voir PLAN_MCP.md section Simulation.

### S3 — Textes (A05, A06, A10), easter eggs (A11), enregistrement et controle final

Avant l etape :
- Sauvegarde de serie : N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\_sauvegarde_2026-12-16_avant_textes. Avant les easter eggs : DRC et netcompare de reference (S3\avant_ee).

#### S3-L01 — A05 (3 textes 0,8 -> 1,0), A06 (3 ENTREE descendus), A10 textes du nom et date, EE2 (lot PARALLELE : un seul message, 16 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 196 | `mcp__kicad__delete_graphic` | `{"uuid": "0b3e158b-ca89-478c-88cd-9798089e8dd8"}` | "<- ICSP" 0,8 (114,5 ; 91,8, justify left) supprime |
| 197 | `mcp__kicad__add_board_text` | `{"text": "<- ICSP", "position": {"x": 117.884, "y": 91.8, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15}` | "<- ICSP" 1,0/0,15 centre en (117.884 ; 91,8) : bord gauche du trace a x 114.714 comme l ancien (mesure SVG : ancien [114,714 ; 119,855], nouveau [114.714 ; 121.102]) |
| 198 | `mcp__kicad__delete_graphic` | `{"uuid": "f07dd4a1-fa12-4a1d-bb0e-23899ff775ce"}` | "BUS RS-485" 0,8 (155,5 ; 95,5, centre) supprime |
| 199 | `mcp__kicad__add_board_text` | `{"text": "BUS RS-485", "position": {"x": 155.5, "y": 95.5, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15}` | "BUS RS-485" 1,0/0,15 centre, meme position (largeur mesuree 7,654 -> 9,531 mm) |
| 200 | `mcp__kicad__delete_graphic` | `{"uuid": "ff95d547-45f0-4b18-b503-fd1d7bdb0309"}` | "D9: K7 ACTIF" 0,8 (186,2 ; 109,8, centre) supprime |
| 201 | `mcp__kicad__add_board_text` | `{"text": "D9: K7 ACTIF", "position": {"x": 186.2, "y": 109.8, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15}` | "D9: K7 ACTIF" 1,0/0,15 centre, meme position (largeur 7,731 -> 9,627 mm) |
| 202 | `mcp__kicad__update_graphic` | `{"uuid": "c9c4d7ea-1861-4d16-859d-f47124d8cded", "position": {"x": 112.815, "y": 138.5}, "unit": "mm"}` | "ENTRÉE" (112.815 ; 138,15) -> (112.815 ; 138,5) : haut de l accent 137,149 -> 137,499 (trait du relais a y 137,3 + 0,06) |
| 203 | `mcp__kicad__update_graphic` | `{"uuid": "a958acf1-eaa6-4a90-b59f-e72073c68bdd", "position": {"x": 138.095, "y": 138.5}, "unit": "mm"}` | "ENTRÉE" (138.095 ; 138,15) -> (138.095 ; 138,5) : haut de l accent 137,149 -> 137,499 (trait du relais a y 137,3 + 0,06) |
| 204 | `mcp__kicad__update_graphic` | `{"uuid": "36d4a47c-cfeb-49b6-b7ac-895085369b9e", "position": {"x": 168.455, "y": 138.5}, "unit": "mm"}` | "ENTRÉE" (168.455 ; 138,15) -> (168.455 ; 138,5) : haut de l accent 137,149 -> 137,499 (trait du relais a y 137,3 + 0,06) |
| 205 | `mcp__kicad__update_graphic` | `{"uuid": "6fa76200-b141-4b39-92bf-afcbc42e406c", "text": "003_Contrôleur_Phares_Aileron_Urgence V1"}` | 6fa76200 F.Cu -> "003_Contrôleur_Phares_Aileron_Urgence V1" (position, taille 1,4, trait, justify left conserves ; nom : trace x 150,306-195,754, y 70,872-73,187, tete M3x2 a x >= 196,55) |
| 206 | `mcp__kicad__update_graphic` | `{"uuid": "d4515c2e-e1f8-4cb5-9837-7a74f86b4acc", "text": "003_Contrôleur_Phares_Aileron_Urgence V1"}` | d4515c2e F.SilkS -> "003_Contrôleur_Phares_Aileron_Urgence V1" (position, taille 1,4, trait, justify left conserves ; nom : trace x 150,306-195,754, y 70,872-73,187, tete M3x2 a x >= 196,55) |
| 207 | `mcp__kicad__update_graphic` | `{"uuid": "13b75b6f-c621-4bac-a51d-58225eabe221", "text": "BACNAT - 16.12.2026"}` | 13b75b6f F.Cu -> "BACNAT - 16.12.2026" (position, taille 1,4, trait, justify left conserves ; nom : trace x 150,306-195,754, y 70,872-73,187, tete M3x2 a x >= 196,55) |
| 208 | `mcp__kicad__update_graphic` | `{"uuid": "bb372af8-6545-4fbc-9c19-243d0e198b02", "text": "BACNAT - 16.12.2026"}` | bb372af8 F.SilkS -> "BACNAT - 16.12.2026" (position, taille 1,4, trait, justify left conserves ; nom : trace x 150,306-195,754, y 70,872-73,187, tete M3x2 a x >= 196,55) |
| 209 | `mcp__kicad__move_footprint_text` | `{"reference": "C6", "field": "reference", "x": 140.8, "y": 107.25, "unit": "mm"}` | Reference C6 (144,0 ; 107,25) -> (140,8 ; 107,25) : CORRECTION apres simulation, sinon sur la pastille de TP7 (silk_over_copper 0,022 mm) ; reste au-dessus du corps de C6 (y 108,3), a 1,1 mm du bord de la pastille TP7 |
| 210 | `mcp__kicad__move_footprint_text` | `{"reference": "U1", "field": "reference", "x": 140.5, "y": 85.8, "unit": "mm"}` | Reference U1 (140,5 ; 85,6) -> (140,5 ; 85,8) : 003-C02 (silk_over_copper 0,132 mm sur C5.2) ; espace mesure entre C5.2 (bord y 84,925) et les pastilles U1.2/U1.3 (bord y 86,6) |
| 211 | `mcp__kicad__add_board_text` | `{"text": "GO KART GO", "position": {"x": 185.75, "y": 75.75, "unit": "mm"}, "layer": "F.SilkS", "size": 1.5, "thickness": 0.2}` | EE2 "GO KART GO" 1,5/0,2 centre en (185,75 ; 75,75) : trace x 179,007-192,493, y 74,834-76,533 (audit : zone F libre (176,5;74)-(195;77,5)) |

Controle du lot : diff_pcb --types gr_text : -3 +3 (A05) ~3 at (A06) ~4 texte (A10) +1 (EE2) ; list_graphics(layer="F.Silkscreen")

#### S3-L02 — A11 EE3 damier et EE1 texte miroir (B.SilkS) par import_svg_logo, reload_board juste apres (SEQUENTIEL : un appel a la fois, dans l ordre, 4 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 212 | `mcp__kicad__import_svg_logo` | `{"pcbPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_contrôleur_phares_aileron.kicad_pcb", "svgPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\_agents_pcb_2026-12-11\\coordination\\003\\correction_2026-12-16\\preparation\\EE3_damier_6x4.svg", "x": 171.075, "y": 102.075, "width": 5.85, "layer": "B.SilkS", "filled": true, "strokeWidth": 0.15}` | EE3 : 12 gr_poly pleins, carres de 0,85 mm + contour 0,15 = 1,0 mm, damier (171 ; 102)-(177 ; 106) (svg_import.py : echelle = width / largeur de la boite des polygones ; x, y = coin haut-gauche de cette boite) |
| 213 | `mcp__kicad__reload_board` | `{"boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_contrôleur_phares_aileron.kicad_pcb"}` | carte relue (F6 : le fichier a ete ecrit en LF hors memoire) |
| 214 | `mcp__kicad__import_svg_logo` | `{"pcbPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_contrôleur_phares_aileron.kicad_pcb", "svgPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\_agents_pcb_2026-12-11\\coordination\\003\\correction_2026-12-16\\preparation\\EE1_KART_EPTM_2026_miroir.svg", "x": 172.7, "y": 74.95, "width": 19.6, "layer": "B.SilkS", "filled": true, "strokeWidth": 0.15}` | EE1 "KART EPTM 2026" en pixels 5x7 de 0,25 mm (h 1,75, l 19.75 mm), MIROIR dans le SVG (lisible vu de dessous), boite (172.625 ; 74.875)-(192.375 ; 76.625) ; remplace un texte miroir que add_board_text ne sait pas faire |
| 215 | `mcp__kicad__reload_board` | `{"boardPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\003_Contrôleur_Phares_Aileron\\Projet KICAD 10.0\\003_Contrôleur_Phares_Aileron\\003_contrôleur_phares_aileron.kicad_pcb"}` | carte relue ; la mutation SWIG suivante remet les CRLF |

Controle du lot : diff_pcb --types gr_poly : +133 gr_poly B.SilkS (12 damier + 121 EE1), stroke 0,15, fill yes ; is_dirty : diskChangedExternally false apres reload

#### S3-L03 — Re-remplissage, enregistrement et fermeture (SEQUENTIEL : un appel a la fois, dans l ordre, 4 appel(s))

| n | Outil | Parametres exacts | Attendu |
|---|---|---|---|
| 216 | `mcp__kicad__refill_zones` | `{}` | zones re-remplies |
| 217 | `mcp__kicad__save_board` | `{}` | confirme l enregistrement (jamais de boardPath) |
| 218 | `mcp__kicad__is_dirty` | `{}` | dirty false, diskChangedExternally false |
| 219 | `mcp__kicad__close_project` | `{"save": false}` | projet ferme ; jeton libere ensuite (JETON_MCP.txt) |

Controle du lot : fin de S3 ; SHA-256 du PCB = celui de la sous-copie controlee

Apres l etape :
- Fin de S3 : & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\drc_copie.py" --projet "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron" --pcb "003_contrôleur_phares_aileron.kicad_pcb" --sch "003_Contrôleur_Phares_Aileron.kicad_sch" --sortie "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S3\fin" --nom fin ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\netcompare.py" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --sch "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_Contrôleur_Phares_Aileron.kicad_sch" --kicad-cli "C:\Users\Student\AppData\Local\Programs\KiCad\10.0\bin\kicad-cli.exe" --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S3\fin\netcompare.json" ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\pcbcheck.py" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --rules "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\regles_unifiees.json" --card 003 --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S3\fin\pcbcheck.json" ; & "C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe" "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\pcbcheck_derog.py" --pcbcheck "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S3\fin\pcbcheck.json" --derog "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\derogations.json" --pcb "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\003_contrôleur_phares_aileron.kicad_pcb" --json "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\003\correction_2026-12-16\S3\fin\derog.json" ; DRC audit_JLC (--dru "N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\audit_JLC.kicad_dru" --nom jlc) : 0 violation cuivre/percage.
- Easter eggs : DRC (hors serigraphie des easter eggs eux-memes : 0 attendu) et netcompare identiques avant/apres.

