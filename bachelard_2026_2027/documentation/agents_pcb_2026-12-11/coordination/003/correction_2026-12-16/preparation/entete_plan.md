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
