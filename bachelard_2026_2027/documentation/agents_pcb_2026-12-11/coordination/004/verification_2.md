# Vérification indépendante n° 2 — carte 004 (004_Contrôleur_Direction) — 16.12.2026

Vérificateur : agent indépendant, **sans MCP** (aucun outil `mcp__kicad__*` appelé ; pour le critère 10, seules les **descriptions** de 18 outils ont été lues par ToolSearch). Aucun fichier de projet écrit. Copies et sorties dans `COORD\004\correction_2026-12-16\verif_2\`. Début 18:31:19, fin des mesures 18:36:16.

Chemins abrégés : PROJET = `CE\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\` ; GEN = sauvegarde générale `CE\_sauvegardes\2026-12-16_1631_avant_corrections\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\` ; V2 = `COORD\004\correction_2026-12-16\verif_2\` ; scripts = `COORD\scripts\`. `NOTE_CHEF_DE_PROJET.md` du 004 : absente (Test-Path False) ; `preparation\PLAN_MCP.md` : absent.

Nouveau script (lecture seule ; py_compile 0, pyflakes 0, exécuté code 0) : `scripts\004_verif2_gouttes_types.py` (type des zones de goutte padvia / track_end, net, couche, centre).

## Verdict

**Les critères 1 à 9 sont remplis.** Restent 3 écarts MINEURS (2 de texte dans `correction.md` / `A_FAIRE_A_LA_MAIN.md`, 1 du critère 10). Aucun écart BLOQUANT ni MAJEUR.

| # | Critère | Résultat mesuré | OK |
|---|---|---|---|
| 1 | netcompare 0 ; diff = changements prévus | 0 différence (52/52/165/58) ; diff nominatif conforme, changements prévus absents tous « à la main » ou « autres agents » | oui |
| 2 | ERC 0 erreur | 0 erreur, 5 avertissements expliqués | oui |
| 3 | DRC projet | canari OUI 46/46 ; 29 avertissements (9 `silk_over_copper` + 20 `silk_overlap`), 0 erreur, 0 non connecté, parité 0 | oui |
| 4 | pcbcheck + dérogations | 15 violations, 15 couvertes, 0 non couverte, code 0, 6/6 comptes exacts | oui |
| 5 | DRC JLC | canari OUI ; 29 avertissements de sérigraphie, 0 cuivre/perçage | oui |
| 6 | Easter eggs | 3, sérigraphie, DRC 11 → 11 (0/0/0), netcompare 0 → 0, 0 violation finale sur leurs uuid | oui |
| 7 | SHA, `.lck`, remplissage, gouttes, Board Setup | 8/8 SHA = `finition\fin\sha256_fin.txt` ; 0 `.lck` ; refill + save sur copie = **même SHA octet pour octet** ; 7 clés Board Setup aux valeurs demandées | oui |
| 8 | Statuts + mesures indépendantes | 20/20 ID A/C avec statut ; toutes les mesures conformes | oui |
| 9 | Rien de supprimé, rien d'interdit | 24/24 fichiers GEN présents (19 identiques, 5 modifiés prévus) ; 27/27 pour le dossier de carte ; 0 modification interdite | oui |
| 10 | « À la main » vraiment impossibles | 5 points confirmés sans outil ; 1 piste MCP non explorée (`replace_component`) pour les 29 avertissements de sérigraphie de bibliothèque | écart V2-03 |

## FAITS (avec source)

### Critère 7 — fichier contrôlé (fait en premier, 18:31:19, puis relu à 18:36:16)
- `Get-ChildItem -Recurse -Filter *.lck -Force` dans PROJET : **0** (début et fin).
- `Get-FileHash` (SHA-256) des 8 fichiers de PROJET = valeurs de `finition\fin\sha256_fin.txt` : pcb `831FB3DCECD369E1A43D4AB474159C67F40C495D612469DF94849F8503C56582` (931 707 o), pro `5BCE63E8B5F6E50421922CFB6A23DE1AC40747A199E822C93BECE7BD31F6F6E2` (16 611 o), sch `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` (263 326 o), dru `2386A195…36FB`, prl `CFAE4520…AA81`, `_drc_violations.json` `0470871A…2F6D`, fp-lib-table `8DA330FA…0155`, sym-lib-table `7B128F0A…6D67` : **8/8 identiques** ; relus à 18:36 : identiques. Le PCB de `gouttes\copie\` a le même SHA (`831FB3DC…`).
- **Remplissage et gouttes à jour** : copie dans `V2\refill_save\` (26 fichiers), `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8) : « PCB sauvegardé », SHA après = **`831FB3DC…6582`, identique au projet**. KiCad recalcule donc exactement le remplissage et les gouttes enregistrés. `004_verif1_mesures.py` : 158/158 remplissages identiques.
- DRC **sans** `--refill-zones` (copie `V2\sans_refill\`) : 29 violations, 0 non connecté, parité 0 ; `004_drc_compare.py` projet ↔ sans refill : 0 seulement A, 0 seulement B, 0 description changée.
- **Gouttes** (`004_fin_gouttes.py --avant GEN --apres PROJET`, puis `004_verif2_gouttes_types.py`) : 156 gouttes = **141 `padvia` + 15 `track_end`**. Sur les 141 `padvia` : 140 ancrées avec piste, 1 ancrée sur la pastille Y1.1 (OSC1) sans piste détectée (même cas dans GEN). **0 goutte dessinée pour un via Ø 0,6.** Les 15 « sans ancrage » de la méthode sont exactement les 15 gouttes `track_end` (piste → piste, sans via ni pastille par construction) : 12 VDD F.Cu (aux passages 1,27 → 0,508, déjà 12 dans GEN) + 2 DB0 B.Cu (111,46 ; 78,84), (112,36 ; 79,64) + 1 B B.Cu (166,84 ; 71,56), nouvelles, aux passages 0,40 → 0,508 des segments A09. Donc aucune goutte de via/pastille sans ancrage.
- 15 vias `(free yes)` sans bloc `teardrops` : 15, sans goutte (V1-05, à la main, voir critère 10).
- **Board Setup** (`004_verif1_mesures.py`, diff JSON GEN → PROJET du `.kicad_pro`) : `min_hole_clearance` 0,25 → **0,35** ; `min_hole_to_hole` 0,25 → **0,5** ; `min_text_height` 0,8 → **1,0** ; `min_text_thickness` 0,08 → **0,15** ; `min_silk_clearance` 0 → **0,15** ; `defaults/silk_line_width` 0,1 → **0,15** ; `defaults/silk_text_thickness` 0,1 → **0,15** ; plus la classe Default (clearance 0,2 → 0,3, track 0,2 → 0,508, via 0,6 → 0,7) ; **rien d'autre** (10 clés).

### Critère 1 — netcompare et diff nominatif
- `netcompare.py --pcb … --sch … --kicad-cli … --json V2\netcompare.json` : **DIFFERENCES : 0** ; 52 composants, 52 empreintes, 165 pastilles, 58 nets.
- `diff_pcb.py --avant GEN --apres PROJET` (`V2\diff_pcb_generale.txt/.json`, 561 lignes) : footprint 46 → 52 (+6 −0 ~13) ; gr_text 27 → 29 (+8 −6 ~7) ; segment 234 → 243 (+46 −37 ~5) ; via 45 → 46 (+15 −14 ~31) ; zone_goutte 176 → 156 (+108 −128 ~23) ; **aucun autre type** (zones de cuivre, réglages, contour : 0). CRLF 26 939, 0 LF seule. = liste de la vérification 1 + delta de la finition ci-dessous.
- Delta de la finition, mesuré par moi (`diff_pcb.py --avant PROJET\_sauvegarde_2026-12-16_avant_finition\… --apres PROJET\…`, `V2\diff_pcb_finition.txt`) ; PCB de la sauvegarde = `4C2BDD0E…` = fin de S3 (SHA lu) :
  - footprint ~9, champ Référence seulement : D1, D3, D5, D6, D7 (−3,2 ; 0) → (−3,3 ; 0) local ; D4 → (−3,36 ; 0) ; R10 (−0,6 ; −11,2) → (−0,6 ; −11,07) ; J9 (−2,8 ; −2,13) → (−2,8 ; −2,2) ; J11 (−2,6 ; −2,13) → (−2,55 ; −2,2) ;
  - gr_text ~2 : ALARM 9b34f3ef (132,54 ; 73,4) → (132,59 ; 73,28) ; e5ca5ab0 « 1/2 : 5V EXT / 2/3 : 5V BUS » (144,4 ; 106,7) → « EXT » (144,45 ; 107,0), 1,0/0,2, justifié gauche-bas ; gr_text +1 : « BUS » 296429d4 F.SilkS 1,0/0,2 en (151,08 ; 106,336) ;
  - zone_goutte 176 → 156 (+108 −128 ~23) ; **segments, vias, JP1, JP2, zones de cuivre : 0 changement**.
- `diff_sch.py --avant GEN --apres PROJET` (`V2\diff_sch_generale.txt`) : +20 / −2 / ~2, **identique à la vérification 1** (3 lib_symbols, #FLG01, #FLG02, JP2, TP1–TP5, #PWR09, #PWR019, 2 labels TERM_B, 4 global_labels, jonction be377b23 ; − fil 57f1cedb, − jonction c5ad2b03 ; ~ R5 champs, ~ U3 Value `PIC18F45K22-IP` → `PIC18F45K22-I/PT`) ; PWR_FLAG 0 → 2 ; #PWR 22 → 24 ; 1 seul nom de projet (78 instances) ; 0 référence en double ; schéma en LF (14 485 LF, 0 CRLF), SHA inchangé depuis S1.
- Changements non prévus par la lettre du plan : les 9 de la vérification 1 (tous justifiés) + en finition, les 9 champs Référence et ALARM ci-dessus (rendus nécessaires par `min_silk_clearance` 0,15 ; tous justifiés dans `correction.md`, aucun à défaire) et la légende de JP1 découpée en « EXT » / « BUS » (choix V1-02 de Nathanaël : `update_graphic` de e5ca5ab0).
- **Changements prévus absents** : 004-A02 (NC f563926a toujours en (105,41 ; 113,03)) ; JP2 `in_bom yes` / `exclude_from_sim no` ; 3 `lib_symbol_mismatch` ; gouttes des 15 vias libres ; A14 BOM et A15 Gerber (autres agents). Tous ont un statut dans `correction.md` et une entrée dans `A_FAIRE_A_LA_MAIN.md` § 2 (lue).

### Critère 2 — ERC kicad-cli (`drc_copie.py`, `V2\drc_projet\projet_erc.json`)
0 erreur, 5 avertissements :
- 3 `lib_symbol_mismatch` : #FLG01 (24,13 ; 152,4), #FLG02 (39,37 ; 187,96), JP2 (182,88 ; 93,98) — copies embarquées écrites par le MCP ; netcompare 0 ; à la main.
- 1 `multiple_net_names` VDD / +5V — voulu (VDD = 5 V logique), existant avant correction. kicad-cli cite cette fois le label global VDD (133,35 ; 30,48) et #PWR04 (la vérification 1 citait (78,74 ; 62,23) et #PWR07) : même schéma (même SHA), autre exemple du même conflit.
- 1 `no_connect_connected` R12.1 (266,7 ; 74,93) / NC f563926a (105,41 ; 113,03) = 004-A02, à la main.

### Critère 3 — DRC projet (`drc_copie.py --projet PROJET … --sortie V2\drc_projet --nom projet`)
- « DRU charge par KiCad (canari) : OUI {vias 46, assertion_canari 46} » ; « SHA-256 du projet d'origine inchangé : True (4 fichiers) ; PCB de la sous-copie inchangé : True ».
- **29 violations, toutes `warning` ; 0 erreur, 0 non connecté, parité 0.** 0 `hole_clearance`, 0 `hole_to_hole`, 0 `text_height`, 0 `text_thickness`, 0 `clearance`, 0 `via_diameter`, 0 `annular_width` avec le nouveau Board Setup.
- 9 `silk_over_copper` (règle U08 0,15) : contours internes F1 (124,7 ; 103,5) 0,0939, (124,7 ; 109,5) 0,0939, (128,6 ; 103,5) 0,0900, (128,6 ; 109,5) 0,0939 ; F2 (154,7 ; 86,5) 0,0939, (158,6 ; 86,5) 0,0900, (154,7 ; 92,5) 0,0939, (158,6 ; 92,5) 0,0939 ; D2 (170,95 ; 95,85) 0,0900. Bibliothèque, présents dans GEN (004-C02), JLC rogne la sérigraphie sur le cuivre nu.
- 20 `silk_overlap` (Board Setup 0,15) à **0,0100 mm** : traits de contour de bibliothèque entre LED voisines D1/D7, D7/D6, D6/D5, D5/D4, D4/D3 (x 139,9 et 143,96 ; y 69,7–81,7). Révélés par `min_silk_clearance` 0 → 0,15 ; aucun effet de fabrication.
- uuid de la légende et des corrections de finition dans les rapports DRC projet + JLC : e5ca5ab0 **0**, 296429d4 **0**, TP2 e7663c5e **0**, ALARM 9b34f3ef **0**, JP1 0b0acf82 **0**.

### Critère 4 — pcbcheck (`V2\pcbcheck.json`, `V2\pcbcheck_derog.json`)
- `pcbcheck.py --rules regles_unifiees.json --card 004` : 15 violations = 4 bornier < 1,27 + 5 signal 0,40 + 5 textes cuivre h 1,4 < 1,5 + 1 traits < 0,15.
- `pcbcheck_derog.py --derog 004\derogations.json --pcb …` : **15 couvertes, 0 non couverte, code 0** ; D-004-01 1/1 (219 traits), D-004-02 1/1 (3), D-004-03 1/1 (24), D-004-04 5/5, D-004-05 4/4, D-004-06 5/5 ; 6 dérogations, toutes `decidee`.

### Critère 5 — DRC JLC (`drc_copie.py … --sortie V2\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc`)
Canari OUI 46/46 ; 29 violations = mêmes 9 `silk_over_copper` (règle « JLC sérigraphie 0,15 ») + 20 `silk_overlap` ; `004_drc_compare.py` projet ↔ JLC : 0 seulement A, 0 seulement B (9 descriptions changées = nom de règle seulement) ; **0 violation de cuivre ou de perçage** ; 0 non connecté ; parité 0.

### Critère 6 — Easter eggs
- Preuves relancées : `004_drc_compare.py --a S3\eggs_avant\t1_drc.json --b S3\eggs_apres\e1_drc.json` : 11 → 11, seulement avant 0, seulement après 0, description changée 0 ; `netcompare.json` avant et après : 0 différence (52/52/165/58). Précision V1-04 présente dans `correction.md` (S3).
- Avec le nouveau Board Setup : le DRC final ne cite **aucun** des uuid c4bc1f4f, 86bfed0d, c35bd8ec (0 occurrence dans les DRC projet et JLC). Retirer un texte de sérigraphie qui n'est cité dans aucune violation ne peut changer ni le DRC ni la netlist : l'état final avec ou sans eggs est identique.
- Règles (`004_verif1_mesures.py`, boîtes estimées) : 3 eggs ; E1 « 1 pas = 0,36° » B.SilkS miroir 1,5/0,30 ; E2 « JP2 = fin de bus » B.SilkS miroir 1,5/0,30 ; E3 « Tout droit ! » F.SilkS 1,2/0,20 ; courtyard le plus proche 2,00 (U3) / 1,12 (Y1) / 6,89 mm (J10) ; pastille la plus proche 2,29 (U3.23) / 1,38 (Y1.1) / 9,62 mm (Y1.1) ; via ≥ 5,16 mm ; texte requis le plus proche 3,92 mm ; nets 48 V : **0**.

### Critère 8 — statuts et mesures indépendantes (`V2\mesures.txt`)
- `correction.md` : les 20 ID de la liste (004-A01 à A16, C01 à C04, lus dans `PLAN_CORRECTIONS.md` et `audit.md`) ont tous un statut dans le tableau récapitulatif, avec mesure avant → après.
- Vias : **46**, couples {0,7/0,3 : 46}, anneau min 0,20 mm.
- R06 : min **1,0456 mm**, 0 via < 1,00 mm (pcbcheck : 1,046).
- Trou–cuivre (pistes + vias + pastilles + remplissages, 101 trous) : min **0,3505 mm** (NPTH J11 (174,5 ; 63,88) ↔ zone GND F.Cu), 0 trou < 0,35 ; GEN : 0,2505, 6 < 0,35. Trous 46 + 45 PTH + 10 NPTH = **101**.
- JP2 (164,3 ; 78,9 ; 90°) F.Cu, `TERM_RS485`, JP2.1 /TERM_B (164,3 ; 79,55), JP2.2 B (164,3 ; 78,25) ; R5 (167,8 ; 80,2 ; 0°), R5.1 /TERM_B, R5.2 A = plan A07 (JP2 en série avec R5).
- TP1 GND (171,0 ; 83,6) ; TP2 VDD (148,2 ; 104,0) ; TP3 BUS_12V_F « 12V » (176,5 ; 87,0) ; TP4 A (171,3 ; 80,2) ; TP5 B (167,6 ; 77,6) = plan A11 ; 26616581 BUS_12V_F F.Cu 1,27 ; aucun TP sur OSC1/OSC2.
- 23 segments attendus A07/A10/A11 retrouvés (uuid, net, couche, largeur) ; vias cdd10c88 (B) et f89f6c28 (TX1) en 0,7/0,3.
- A09 : 5/5 segments à **0,40 mm** (abff9094, b95213d6 B ; 9809010e, 20dc8720, f6ba2df5 DB0, B.Cu) ; histogramme {0,4 : 5 ; 0,508 : 190 ; 1,27 : 48}.
- A12 : e434a957 B.Cu + c85b35d0 B.SilkS « 004_Contrôleur_Direction V1 » (175,4 ; 106,5) ; bf13c115 B.Cu + 9fe9b869 B.SilkS « BACNAT - 16.12.2026 » (176,0 ; 109,9) ; 1,5/0,30, **miroir** ; jumeaux 0,0 mm (pcbcheck) ; textes « NATBAC » ou « 11.12.2026 » : 0.
- A13 : ALARM (132,59 ; 73,28), PEND, PWR, CCW, PUL, CW : h **1,0**, trait 0,15 ; sérigraphie de carte h min 1,0 / trait min 0,15.
- U3 : `PIC18F45K22-I/PT` au schéma et au PCB.
- Légende JP1 / étiquette TP2 : « EXT » et « BUS » 1,0/0,2 ≥ 1,0/0,15 ; 0 violation DRC (règle U08 0,15 et `min_silk_clearance` 0,15) ; JP1 absent du diff.
- Board Setup et gouttes : voir critère 7.

### Critère 9 — rien de supprimé, rien d'interdit
- GEN : 24 fichiers (1 888 725 o) → **24 présents** dans PROJET, 19 SHA identiques, 5 modifiés (pcb, pro, sch, fp-lib-table, sym-lib-table : prévus). Sauvegarde du dossier de carte complet (27 fichiers) : 27 présents.
- `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb`, `doc\Devis`, `doc\compte_google_commandes` : **0 fichier modifié après 16:31**.
- JP1 (0b0acf82) : 0 ligne dans le diff ; brochage RJ12 J9/J11 1/6 BUS_12V, 2/5 GND, 3 A, 4 B, J1 inchangé (pcbcheck) ; OSC1/OSC2 : 0 segment modifié, 4 vias de quartz agrandies sur place (A08, prévu) et leurs gouttes régénérées (exception b) ; pas de capteur d'angle, d'ENA ni de fin de course (diff_sch) ; textes BACNAT conformes.

### Critère 10 — points laissés « à la main »
Descriptions lues (ToolSearch, sans appel) : `delete_schematic_component`, `delete_schematic_net_label`, `delete_schematic_wire`, `edit_schematic_component`, `batch_edit_schematic_components`, `set_schematic_component_property`, `remove_schematic_component_property`, `set_component_variant`, `update_symbol_from_library`, `repair_flat_symbols`, `replace_instance_lib_ids`, `set_footprint_type`, `edit_component`, `replace_component`, `modify_trace`, `add_via`, `lint_schematic_cosmetic`, `find_overlapping_elements` ; plus `MCP_CAPACITES_2026-12-16.md` § 2.

| Point | Outil possible ? | Conclusion |
|---|---|---|
| NC f563926a (A02) | aucun outil `delete_*` ne vise un NC (composant, label, fil seulement) ; MCP_CAPACITES l. 42 : NON | à la main, confirmé |
| JP2 `in_bom` / `exclude_from_sim` | `edit_schematic_component` / `set_schematic_component_property` : champs (property) seulement, pas les attributs ; `set_component_variant` : DNP par variante ; `set_footprint_type(exclude_from_bom)` côté PCB : essayé en FIN, crée 1 `footprint_symbol_mismatch`, annulé | à la main, confirmé |
| 3 `lib_symbol_mismatch` | `update_symbol_from_library` : testé par la sonde (« 1 updated », avertissement toujours là, MCP_CAPACITES l. 38) | à la main, confirmé |
| 15 vias `(free yes)` sans goutte | `add_via` : net, position, viaType seulement ; `modify_trace` : layer, net, width | à la main, confirmé |
| 9 `silk_over_copper` (C02) + 20 `silk_overlap` LED | aucun outil sur les `fp_line` ; **mais** `replace_component` / `edit_component(footprint)` permutent l'empreinte posée, et `register_footprint_library` a déjà servi pour `lib_TestPoint` (C04) : une copie projet corrigée de `LED_SMD_1206…`, `Fuseholder_Clip-5x20mm…` et `D_SMB` pourrait être posée par le MCP. NON VÉRIFIÉ : conservation des nets de pastilles, des champs et de la position ; parité avec le schéma (lib_id) | écart V2-03 (piste non explorée), sans effet de fabrication |

## HYPOTHÈSES
- H1 : les 3 gouttes `track_end` nouvelles en B.Cu (DB0 ×2, B ×1) viennent du passage 0,40 → 0,508 des segments A09 ; leur position (bout des segments abff9094, 9809010e, f6ba2df5) le confirme, la règle de génération de KiCad n'a pas été lue.
- H2 : la différence d'exemple cité par l'ERC `multiple_net_names` (VDD (133,35 ; 30,48) / #PWR04 au lieu de (78,74 ; 62,23) / #PWR07) vient de l'ordre de parcours de kicad-cli ; le schéma est le même (SHA identique), le compte et le type sont identiques.
- H3 : la piste `replace_component` (V2-03) remettrait des empreintes neuves sur les mêmes pastilles ; si elle efface les nets ou demande une nouvelle synchronisation, elle ne vaut pas le risque pour 29 avertissements sans effet de fabrication.

## ÉCARTS

| ID | Gravité | Constat | Correction demandée | Faisable MCP / exception |
|---|---|---|---|---|
| V2-01 | MINEUR | `correction.md`, tableau récapitulatif, ligne « 004-A11 » : « CORRIGÉ (sauf l'étiquette de TP2 : recouvrement NON CORRIGÉ, voir S3) », alors que ce recouvrement est CORRIGÉ en FIN (V1-02 ; 0 violation mesurée). | Remplacer par « CORRIGÉ (étiquette de TP2 : corrigée en FIN, voir V1-02) ». Texte seulement. | oui (texte) |
| V2-02 | MINEUR | `correction.md` (lignes V1-01 et FINITION) et `A_FAIRE_A_LA_MAIN.md` § 2 présentent les 15 gouttes « sans ancrage » comme du « bruit de mesure ». FAIT : ce sont les **15 gouttes `track_end`** (piste → piste) : 12 VDD F.Cu (déjà 12 dans GEN) + 2 DB0 et 1 B en B.Cu (nouvelles, passages 0,40 → 0,508 d'A09) ; elles n'ont pas d'ancrage par construction. Les 141 gouttes `padvia` sont toutes ancrées. | Corriger l'explication (« 15 gouttes piste-piste `track_end`, sans ancrage par nature ; 141 padvia toutes ancrées ») et citer `scripts\004_verif2_gouttes_types.py`. Texte seulement. | oui (texte) |
| V2-03 | MINEUR | Critère 10 : les 29 avertissements de sérigraphie de bibliothèque (9 C02 + 20 LED) sont laissés « à la main, aucun outil MCP ». `replace_component` / `edit_component(footprint)` + une copie projet des 3 empreintes corrigées (même méthode que `lib_TestPoint`) n'ont pas été évalués. | Évaluer sur une COPIE (sonde) : empreinte LED avec contour raccourci de 0,07 mm et contours F1/F2/D2 écartés de 0,06 mm dans une bibliothèque projet, `register_footprint_library`, `replace_component` sur D1 ; contrôler netcompare, parité et diff. Si nets ou parité cassés : noter « NON faisable » avec la mesure. Sinon, ou en parallèle : Nathanaël peut accepter ces 29 avertissements (aucun effet de fabrication ; Q2 accepte déjà les traits de bibliothèque). | oui (piste NON VÉRIFIÉE) |

## RECOMMANDATIONS
1. Fabrication (A15) : Gerber depuis le PCB SHA `831FB3DC…6582` (vérifié : remplissage et gouttes identiques à ce que KiCad recalcule) ; 101 trous attendus.
2. Corriger les textes V2-01 et V2-02 (aucune modification de carte).
3. Décider V2-03 : essai `replace_component` sur copie, ou acceptation écrite des 29 avertissements de sérigraphie.
4. Liste à la main restante (une seule session KiCad, Nathanaël) : NC f563926a ; JP2 exclu de BOM et de simulation puis « Mettre à jour le PCB » ; « Mettre à jour les symboles depuis la librairie » (#FLG01, #FLG02, JP2) ; 15 vias libres + gouttes ; puis relancer `drc_copie.py` (projet + JLC), netcompare, `pcbcheck_derog.py`, et **relancer `pro_board_setup.py`** si le MCP a été utilisé (il réécrit l'ancien `.kicad_pro`).
5. D-004-02 et D-004-03 : décidées par l'agent S3, à relire par le chef de projet (déjà signalé).

## Commandes exécutées (PowerShell 5.1, Python système sauf mention)
- `scripts\drc_copie.py --projet PROJET --pcb 004_Contrôleur_Direction.kicad_pcb --sch 004_Contrôleur_Direction.kicad_sch --sortie V2\drc_projet --nom projet --kicad-cli …` → code 0.
- `scripts\drc_copie.py … --sortie V2\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc --kicad-cli …` → code 0.
- `scripts\netcompare.py --pcb … --sch … --kicad-cli … --json V2\netcompare.json` → 0 différence.
- `scripts\pcbcheck.py --pcb … --rules scripts\regles_unifiees.json --card 004 --json V2\pcbcheck.json` ; `scripts\pcbcheck_derog.py --pcbcheck V2\pcbcheck.json --derog 004\derogations.json --pcb … --json V2\pcbcheck_derog.json` → code 0.
- `scripts\diff_pcb.py --avant GEN\… --apres PROJET\… --json V2\diff_pcb_generale.json` ; idem depuis `_sauvegarde_2026-12-16_avant_finition` (`V2\diff_pcb_finition.*`) ; `scripts\diff_sch.py --avant GEN\… --apres PROJET\… --json V2\diff_sch_generale.json`.
- `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm -o V2\sans_refill_drc.json V2\sans_refill\…kicad_pcb` (copie) ; idem `--refill-zones --save-board -o V2\refill_save_drc.json V2\refill_save\…kicad_pcb` (copie) ; `Get-FileHash` des deux copies.
- `scripts\004_drc_compare.py` : projet ↔ sans refill (0/0/0) ; projet ↔ JLC (0/0, 9 noms de règle) ; `S3\eggs_avant\t1_drc.json` ↔ `S3\eggs_apres\e1_drc.json` (0/0/0).
- `scripts\004_fin_gouttes.py --avant GEN\… --apres PROJET\… --json V2\gouttes.json` ; `scripts\004_verif2_gouttes_types.py --pcb GEN\… --pcb PROJET\…` (`V2\gouttes_types.txt`).
- `scripts\004_verif1_mesures.py --pcb PROJET\… --avant GEN\… --refill V2\refill_save\… --sch … --pro … --pro-avant GEN\….kicad_pro --json V2\mesures.json` (`V2\mesures.txt`).
- `Get-ChildItem` / `Get-FileHash` : `.lck`, SHA-256, présence des fichiers GEN, dates des dossiers hors périmètre.
