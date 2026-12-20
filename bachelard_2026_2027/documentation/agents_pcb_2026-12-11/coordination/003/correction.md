# Correction carte 003 — 003_Contrôleur_Phares_Aileron — 2026-12-16

Fichiers de travail : `COORD\003\correction_2026-12-16\<étape>\`. Sauvegarde générale (jamais modifiée) : `CE\_sauvegardes\2026-12-16_1631_avant_corrections\003_Contrôleur_Phares_Aileron\…`. Plan exécuté : `correction_2026-12-16\preparation\PLAN_MCP.json` (SHA-256 `BC4DBBEF…918C`, identique à celui qui a été simulé), complété par `COORD\003\NOTE_CHEF_DE_PROJET.md` (prime sur le plan).

## Tableau récapitulatif (mis à jour à chaque étape)

État à la fin de l'étape RENOMMAGE (16.12.2026 21:30 ; projet désormais dans `CE\003_Contrôleur_Phares_Aileron_Urgence\…\003_Contrôleur_Phares_Aileron_Urgence\`, PCB `B8BC585E…66EA` (même contenu que `690E6838…6936`), `.kicad_pro` `5E830378…181C` ; ancienne carte dans `CE\_archives\2026-12-16\`). Avant : FINITION n° 2 (21:05), ARRONDIS (20:51), FINITION n° 1 (19:01). Mesures : S1 = `S1\depart\`, `S1\fin\` ; S2 = `S2\depart\`, `S2\g1_vias\`, `S2\fin\` ; S3 = `S3\avant_ee\`, `S3\apres_ee\`, `S3\fin\` ; FINITION = `finition\` et `gouttes\` (contrôle final : `finition\fin\`) ; ARRONDIS = `arrondis\` (contrôle final : `arrondis\fin\`) ; FINITION n° 2 = `finition_2\` et `gouttes_2\` (contrôle final : `finition_2\fin\`). PCB de référence : `690E6838…6936` (fin d'ARRONDIS, **inchangé** par FINITION n° 2 ; avant : `591CE7CE…97DE`) ; `.kicad_pro` de référence : `31788F1F…6392` (Board Setup complet, `min_track_width` 0,381 compris).

| ID | Statut | Avant → après (mesure) | Étape |
|---|---|---|---|
| 003-A01 `.kicad_dru` final | CORRIGÉ | ancien Eurocircuits (2 465 o, `7F060A7B…D449`) → `003_FINAL.kicad_dru` = UNIFIÉ_2026-12-16 (2 696 o, LF, `2386A195…36FB`) ; canari OUI 68/68 ; DRC 4 → 83 violations (64 `track_width` corrigées en S2 par A03, +12 `silk_over_copper` U08, +3 `text_height` U09 corrigées par A05) | S1 |
| 003-A01 classes `.kicad_pro` | CORRIGÉ | `track_width` Default 0,3 → 0,508 ; GND 0,5 → 0,508 ; Alim_5V 0,5 → 0,508 ; rien d'autre (H1 vérifiée : 3 clés changées, 14 motifs de nets inchangés) | S1 |
| 003-A01 Board Setup (`min_hole_clearance` 0,35, `min_hole_to_hole` 0,50, texte 1,0/0,15, `min_silk_clearance` 0,15, trait 0,15) | CORRIGÉ (exception a) | 0,25 / 0,25 / 0,8-0,08 / 0 / 0,10 (texte 0,10) → 0,35 / 0,5 / 1,0-0,15 / 0,15 / 0,15 (texte 0,15) ; 7 clés exactement, 809 LF conservées, `.kicad_pro` `01599193…0E8C` → `596D08CC…41AB` ; relu à la fin (rien d'autre que ces 7 clés + 3 `track_width` de S1 contre la sauvegarde générale) | FINITION |
| 003-A01 `min_track_width` (R04 ; écart V1-01) | CORRIGÉ (exception a) | `board.design_settings.rules.min_track_width` 0,2 → **0,381** ; 1 clé exactement ; `.kicad_pro` `596D08CC…41AB` (19 973 o) → **`31788F1F…6392`** (19 975 o), 809 LF conservées ; diff GÉNÉRALE → projet = 8 clés Board Setup + 3 `track_width`, rien d'autre ; DRC inchangé (12 = 12, liste identique) | FINITION n° 2 |
| Sérigraphie révélée par `min_silk_clearance` 0,15 | CORRIGÉ | simulation sur copie : DRC 12 → 23 (+11 `silk_overlap` : 3 « ENTRÉE », références Q4, Q6 ×2, Q7, U2, D2, D9 ×2) → **0** : 3 `update_graphic` (y 138,50 → 138,52) + 7 `move_footprint_text` (Q7 en 2 essais) ; DRC final 12 = liste de S3 | FINITION |
| 9 `lib_symbol_mismatch` (ERC) | À FAIRE À LA MAIN (facultatif) | essai `update_symbol_from_library` sur copie : « 4 updated », ERC **9 → 9** ; l'outil réécrit `exclude_from_sim` de SolderJumper et passe Relais en LF → non appliqué au projet | FINITION (preuve) |
| `lib_footprint_mismatch` C7 | À FAIRE À LA MAIN (facultatif) | cause : arrondis de 2 µm (fp_rect 1,879998 au lieu de 1,88) ; essai `edit_component(footprint)` + `sync` sur copie : avertissement 1 → 0, mais les 2 pastilles perdent leurs blocs `teardrops` et `pintype`, plus `sheetname`/`sheetfile` → non appliqué | FINITION (preuve) |
| 003-C04 `lib_TestPoint` + tables | CORRIGÉ | 3 → 4 bibliothèques dans `fp-lib-table` et `sym-lib-table` (`${KIPRJMOD}/lib_TestPoint/…`), 3 fichiers aux SHA-256 du 001 | S1 |
| 003-A07 valeur U3 (Q9) | CORRIGÉ | `PIC18F45K22-IP` → `PIC18F45K22-I/PT` (schéma et PCB) | S1 |
| 003-A04 7 TP (schéma, PCB, placement) | CORRIGÉ (schéma + placement) ; liaisons cuivre de TP7 en S2 | 0 → 7 TP (B, A, BUS_12V_F, VDD, GND, GND, PCB_ADC) ; pcbcheck « point de test requis absent » 5 → 0 ; 1 non connecté TP7/PCB_ADC prévu (raccord S2) | S1 (+ S2) |
| Note du schéma « F1 : 150 mA » → « 250 mA » (Q6) | À FAIRE À LA MAIN | texte uuid 713392ea (204,47 ; 66,04) inchangé ; `search_tools` « schematic_text » : 2 outils (`add_schematic_text`, `list_schematic_texts`), aucun n'édite ni ne supprime | S1 (preuve) |
| D-003-02 / D-003-03 (note du chef de projet, point 1) | DÉCIDÉES | « proposee » → « decidee » dans `derogations.json` ; pcbcheck_derog : D-003-01/02/03 1/1 chacune | S1 |
| 003-A02 14 vias R06 (Q3) | CORRIGÉ | 24 vias R06 (pcbcheck, centre < 1,0 mm d'une pastille d'un autre net) → **0** (min 1,004 mm) ; 14 vias supprimés/recréés 0,7/0,3 (taille rendue 0,7 à chaque fois, L04 sans objet) ; DB1 5aea7293 et GND 95bd29c2 en mode tronçon ; 0 `clearance`, 0 `hole_clearance` ; quartz OSC1/OSC2 non touché | S2 |
| 003-A03 64 segments à 0,30 (Q6) | CORRIGÉ (+ D-003-04) | DRC `track_width` 64 → **0** ; 60 `modify_trace` (uuid conservés) + 4 recréés (VDD ×2 à 0,381, B, A à 0,508) ; largeurs finales {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169}, 0 piste < 0,381 ; 6 segments 0,381 hors pied du TQFP = D-003-04 6/6 | S2 |
| 003-A04 liaisons des TP (coupes au centre, TP7) | CORRIGÉ | 1 non connecté (TP7/PCB_ADC) → **0** ; B, A, BUS_12V_F, VDD coupés au centre de TP1–TP4 ; piste PCB_ADC B.Cu 0,508 (137,9 ; 106,0) → TP7 | S2 |
| 003-A05 3 textes 0,8 → 1,0 | CORRIGÉ | `text_height` 3 → **0** ; pcbcheck « texte sérigraphie < 1,00 » 3 → 0 ; « <- ICSP » centré en (117,884 ; 91,8), « BUS RS-485 » (155,5 ; 95,5), « D9: K7 ACTIF » (186,2 ; 109,8), 1,0/0,15 | S3 |
| 003-A06 3 « ENTRÉE » | CORRIGÉ | y 138,15 → 138,5 (x inchangés) ; `silk_overlap` 3 → **0** | S3 |
| 003-A10 textes du nom et de la date (Q6) | CORRIGÉ (textes) | « 003_Contrôleur_Phares_Aileron V1 » → « 003_Contrôleur_Phares_Aileron_Urgence V1 » et « BACNAT - 03.12.2026 » → « BACNAT - 16.12.2026 », F.Cu + F.SilkS superposés (écart 0,0 mm, pcbcheck) | S3 |
| 003-A10 renommage dossiers + 5 fichiers | CORRIGÉ | `CE\003_Contrôleur_Phares_Aileron\` → `CE\003_Contrôleur_Phares_Aileron_Urgence\` (copie 2 461 fichiers / 59 484 957 o, 2 461/2 461 SHA identiques ; ancien dossier archivé dans `CE\_archives\2026-12-16\`, 2 527/2 527 fichiers) ; dossier projet et `.kicad_pro/.kicad_sch/.kicad_pcb/.kicad_prl/.kicad_dru` en `003_Contrôleur_Phares_Aileron_Urgence.*` ; netcompare 0, 0 « ? », DRC 12 = 12 (0/0/0 contre V2), JLC 0/0/0, ERC 11 = 11, pcbcheck_derog code 0, 139 trous | RENOMMAGE |
| 003-A10 noms dans le `.kicad_pro` | CORRIGÉ (MCP) | `open_project` + `sync_schematic_to_board` réel : `meta.filename`, `top_level_sheets[0].filename` et `.name` → nouveau nom (3 clés exactement, Board Setup intact : `pro_board_setup.py --essai` « Rien a changer ») ; restent l'ancien nom : `specctra_dsn` (fichier `.dsn` obsolète, gardé sous l'ancien nom) et `sheets[0][1]` (nom affiché de la feuille racine) | RENOMMAGE |
| 003-A10 instances `(project …)` (129) et 39 `sheetfile` du PCB, `meta.filename` du `.kicad_prl` | À FAIRE À LA MAIN | 61 (racine : 60 symboles + 1 feuille) + 68 (Relais) = 129 blocs sur l'ancien nom, 0 sur le nouveau ; 39 `sheetfile "003_Contrôleur_Phares_Aileron.kicad_sch"` dans le PCB (la netlist kicad-cli donne déjà le nouveau nom, la sync MCP ne les met pas à jour : dryRun et réel « 0 footprints updated ») ; aucun outil MCP (`search_tools` « rename », « instance », « project », « sheet », « save ») | RENOMMAGE (preuve) |
| 003-C02 références U1 et C6 | CORRIGÉ | U1 (140,5 ; 85,6) → (140,5 ; 85,8), C6 (144,0 ; 107,25) → (140,8 ; 107,25) ; `silk_over_copper` 13 → 11 (restent 11 traits de bibliothèque F1/F2/D2/U4, Q2) | S3 |
| 003-A11 easter eggs (Q10) | CORRIGÉ | EE2 « GO KART GO » F.SilkS 1,5/0,2 (185,75 ; 75,75) ; EE3 damier 12 `gr_poly` B.SilkS (171 ; 102)–(177 ; 106) ; EE1 « KART EPTM 2026 » 121 `gr_poly` B.SilkS, miroir vérifié par export SVG miroir (`S3\fin\images\EE1_zoom.png`) ; DRC avant/après **12 = 12, liste identique**, netcompare 0 = 0 | S3 |
| 003-C01 Gouttes et remplissage (toute la carte) | CORRIGÉ (exception b) ; revérifié en FINITION n° 2 après ARRONDIS : déjà à jour | 234 → 210 gouttes ; sans ancrage 25 → 14 (= 14 gouttes piste-piste générées par KiCad aux changements de largeur 0,381 ↔ 0,508 / 1,27 et sur les pistes VDD, identiques après régénération kicad-cli ; correction V1-03) ; sans piste 42 → 1 ; 11 gouttes périmées retirées par KiCad (pistes 0,508 sur pastilles de 0,50–0,55 mm : rapport 0,924–1,016 > `filter_ratio` 0,9) ; PCB `1223B35F…A784` → `591CE7CE…97DE` ; DRC avec et sans `--refill-zones` identiques | FINITION |
| Gouttes des 14 vias neufs `(free yes)` | À FAIRE À LA MAIN | 14 vias libres, 0 bloc `teardrops`, toujours 0 goutte après régénération ; `search_tools` « teardrop », « free » : aucun outil ; `add_via`/`modify_trace` sans paramètre « free » | FINITION (preuve) |
| Note du schéma « F1 : 150 mA » → « 250 mA » | À FAIRE À LA MAIN | recherche refaite en FINITION : `search_tools` « schematic_text » (2 outils), « text », « edit », « update », « delete » ; catégories `schematic` (39), `schematic_layout` (13), `schematic_batch` (6) parcourues : aucun outil n'édite ni ne supprime un texte de schéma | FINITION (preuve) |
| ARR-1 coins arrondis (demande du 16.12, 19:22) | CORRIGÉ (bas : concentrique exact ; haut : tangent, écart 1,0 mm = point de rapport) | 4 `gr_line` rectangulaires (trait 0,10) → 4 `gr_line` + 4 `gr_arc` R 5,00 (trait 0,15) ; 104,3 × 82,0 mm inchangés ; contour fermé (0 extrémité non appariée) ; DRC 12 = 12 (liste identique), 0 `copper_edge_clearance`, 0 `silk_edge_clearance` | ARRONDIS |
| ARR-4 `.kicad_pro` réécrit par le MCP | CORRIGÉ (restauration) | `596D08CC…41AB` → `01599193…0E8C` (7 clés du Board Setup revenues aux anciennes valeurs) → `596D08CC…41AB` (copie de `_sauvegarde_2026-12-16_avant_arrondis`) | ARRONDIS |
| FIN2-2 gouttes et remplissage après ARRONDIS | CORRIGÉ : déjà à jour, fichier du projet **non remplacé** | régénération kicad-cli sur copie : `diff_pcb` 0 / 0 / 0 ; 977 blocs de premier niveau, multiensemble identique (remplissages compris), seul l'ordre de 208 blocs `zone` diffère ; gouttes 210 → 210, ancrages perdus 0, gagnés 0 | FINITION n° 2 |
| 003-A08 BOM | CORRIGÉ (FABRICATION, 21:39–21:47) | brouillon → `Documents\BOM\003_Liste_Composants.xlsx` par `bom_xlsx.py` sur le schéma renommé (SHA `60836D4E…4997`) : 72 réf. kicad-cli = 72 xlsx (relecture openpyxl 0 manquante, 0 en trop), 31 lignes + 2 accessoires ; 7/7 TP présents, U3 PIC18F45K22-I/PT ; JP2 exclu de la BOM par le schéma ; 8 codes Farnell NON VÉRIFIÉS, aucun stock école ; `bom_fournisseurs.json` : état « FINALE », nom renommé | FABRICATION |
| 003-A09 Gerber + implantation | CORRIGÉ (FABRICATION, 21:39–21:47) | 0 jeu JLC → `Documents\Gerber_JLC\2026-12-16\` : zip 9 fichiers ASCII `FBC49638…91B0` ; Gerber Edge.Cuts 104,3 × 82,0 = pcbcheck, 4 droites + 4 arcs R 5,000 (bas : écart 0,000 aux trous ; haut : 1,000) ; **139 trous = 139** (PTH 129, NPTH 10) ; dates 21:39:53 > PCB 21:26:51 ; 8 PNG regardés ; implantation 5 pages + liste de montage 73 réf. | FABRICATION |
| 003-C03 contrôle au banc | À FAIRE AU BANC | contact travail de SW2 et brochage des contacts G6S, au multimètre (aucun outil logiciel) (écart V1-02) | banc |
| M9 cartouche « / URGENCE » | NON FAIT (facultatif, aucun outil) | `search_tools` « title » : 0 outil (FINITION n° 2) ; `set_schematic_paper` = format seulement ; édition texte du `.kicad_sch` interdite (écart V1-02) | FINITION n° 2 (preuve) |
| RV2 Routage V2 (exigences du 16.12 22:55) | CORRIGÉ (MCP, 17.12 09:33–09:44) | hors 45° 15 (26,5 mm) → **0** ; coudes aigus 1 → **0** ; coudes hors 45° 8 → **0** ; 444 → 442 segments, 68 → 67 vias ; 12 chaînes + TP7 ; 6 titres de bornier et 14 libellés ; DRC 12 = 12 (0 erreur, 0 non connecté, parité 0), JLC 0, ERC 0 erreur, netcompare 0, pcbcheck_derog 0 non couvert ; PCB `B8BC585E…66EA` → **`7FE987A7…D651`** ; géométrie = simulation tour 5 (0 écart) | ROUTAGE V2 |
| 14 vias `(free yes)` sans goutte (écart V1-04) | À FAIRE À LA MAIN (inchangé ; liste mise à jour après ROUTAGE V2 : 14 vias libres, dont 9 neufs) | recherche refaite en FINITION n° 2 : « teardrop » 0 outil, « free » 4 outils d'autoroutage, `add_via` (net, position, viaType), `modify_trace` (layer, net, width), `edit_footprint_pad` (fichier `.kicad_mod` de bibliothèque : taille, position, perçage, forme) : aucun paramètre « free » / « teardrops » | FINITION n° 2 (preuve) |

## Étape S1 — règles, classes, bibliothèque, schéma (U3, 7 TP), sync, placement (16.12.2026, 18:31–18:37)

### Contrôles de départ (FAITS)
- `*.lck` dans le dossier projet : 0 (18:31, avant toute écriture). `JETON_MCP.txt` : « 003 / Etape S1 … début 2026-12-16 18:31 » (le 004 l'avait libéré à 18:28).
- SHA-256 de départ = ceux de la préparation (`S1\depart\sha256_depart.txt`) : pcb `819A771B…D0EC` (1 493 601 o), sch `55C0B7FA…F91A`, Relais `2E72575F…8D8B`, pro `65109081…8A36`, dru `7F060A7B…D449`. Plan non recalculé.
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_regles_schema\` : **298 fichiers, 4 488 616 octets** = source (sans `*-backups`, `.mcp-backups`, `snapshots`, `_sauvegarde*`) ; contient `003_Contrôleur_Phares_Aileron_drc_violations.json` (3 229 o, 10.12).
- Mesures de départ (`S1\depart\`) : DRC (règles du projet) 4 avertissements (3 `silk_overlap`, 1 `lib_footprint_mismatch`), 0 non connecté, 0 parité ; ERC kicad-cli 11 avertissements, 0 erreur ; netcompare 0 (66 composants, 245 pastilles, 86 nets) ; pcbcheck 103 violations.
- MCP : `get_backend_state` → aucune carte ; `open_project` ; `get_backend_state` → `boardPath` = vrai `003_contrôleur_phares_aileron.kicad_pcb`, `dirty false`, `diskChangedExternally false` (re-vérifié avant le placement).

### Corrections (FAITS)

| Lot | ID | Statut | Avant → après | Preuve |
|---|---|---|---|---|
| S1-L01 | 003-A01 dru | CORRIGÉ | voir tableau | Get-FileHash `2386A195FE10…36FB`, 0 CR ; `drc_copie.py` (`S1\regles\`) : canari OUI 68/68, 83 = 64 `track_width` + 12 `silk_over_copper` + 3 `silk_overlap` + 3 `text_height` + 1 `lib_footprint_mismatch`, 0 non connecté, 0 parité = attendu du plan |
| S1-L02 | 003-A01 classes | CORRIGÉ | voir tableau | 3 `create_netclass` un par un (`persisted: true`) ; `004_fin_pro_diff.py` après chacun : 1, 2 puis 3 clés `track_width` ; `S1\regles\pro_diff.txt` ; classes finales Default 0,508/0,3 via 0,7/0,3 ; Alim_1A 1,0/0,4 ; Alim_5V 0,508/0,3 via 0,8/0,4 ; Charge_LED 1,0/0,6 ; GND 0,508/0,3 ; 14 motifs. Le `.kicad_pro` était déjà en LF (0 CR avant et après) |
| S1-L03 | 003-C04 | CORRIGÉ | voir tableau | `register_footprint_library` + `register_symbol_library` (scope project, un message) ; tables 585 / 583 o, LF |
| S1-L04 | 003-A07 + A04 | CORRIGÉ | +7 symboles TP1–TP7 en (35,56–111,76 ; 144,78 / 154,94) | `diff_sch.py` (`S1\lots\L04_diff_sch.json`) : +1 lib_symbol TestPoint_EPTM:TP, +7 symboles, ~U3 property[Value] ; `Relais.kicad_sch` : 0 changement ; `get_schematic_pin_locations` : broche 1 = position du symbole (7/7). `run_erc` intermédiaire : 7 `pin_not_connected` (broches non encore reliées, objet du lot suivant) + 11 avertissements existants |
| S1-L05 | 003-A04 | CORRIGÉ | +5 global_labels (B, A, BUS_12V_F, VDD, PCB_ADC) posés sur les broches (`snapped_to_pin`, orientation 180) ; +#PWR016, #PWR017 (GND) sur TP5, TP6 | `run_erc` MCP : **0 erreur, 11 avertissements** (= départ) ; `diff_sch.py` (`L05_diff_sch.json`) : global_label 39 → 44, symbol 51 → 60, 0 référence en double ; #PWR016/017 absents de `Relais.kicad_sch` (lu : #PWR06–#PWR056) |
| S1-L06 | sync | CORRIGÉ | +7 empreintes en (0 ; 0), 7 nets de pastilles TP, champ Description des 7 TP, U3 Value | dryRun : même liste, PCB inchangé (SHA-256 `819A771B…`, date 10.12) ; réel = dryRun ; 13 pastilles sans net laissées (J1/J9/J11 NPTH, M3x1–4, K7.8–10 : existant) ; `diff_pcb.py` (`L06_diff_pcb.json`) : +7 footprint, ~U3 property[Value], rien d'autre ; netcompare 0 (73/73, 252 pastilles) |
| S1-L07 | 003-A04 | CORRIGÉ | TP1 B (175,004 ; 85,0 ; 90°), TP2 A (181,007 ; 90,2 ; 270°), TP3 BUS_12V_F (170,967 ; 97,0 ; 90°), TP4 VDD (159,0 ; 88,3 ; 0°), TP5 GND (169,0 ; 76,0 ; 0°), TP6 GND (103,0 ; 130,0 ; 90°), TP7 PCB_ADC (144,0 ; 106,0 ; 0°) | `get_component_pads` 7/7 : pastille ronde 2,2 mm, perçage 1,0, au centre prévu, net prévu |
| — | D-003-01/02/03 | CORRIGÉ (dossier) | voir tableau | sauvegarde `S1\derogations_avant_S1.json` (`0E13F028…9335`) ; JSON relu valide ; section 2.4 de `DEROGATIONS_2026-12-16.md` complétée (remplacement ciblé) |

### Mesures de fin d'étape S1 (FAITS, `S1\fin\`)
- **netcompare** : 0 différence (73 composants = 66 + 7 TP, 73 empreintes, 252 pastilles, 86 nets).
- **ERC** (kicad-cli par `drc_copie.py`, et `run_erc` MCP identique) : **0 erreur**, 11 avertissements, tous existants avant la correction : 9 `lib_symbol_mismatch` (SolderJumper_2_Open, 2 PWR_FLAG, 5 D, 1 LED : copies embarquées différentes des bibliothèques, À FAIRE À LA MAIN facultatif) ; 1 `missing_unit` (K7 unité C non placée, existant) ; 1 `multiple_net_names` VDD/+5V (voulu, VDD = 5 V logique).
- **DRC** (`drc_copie.py`, `.kicad_dru` du projet, canari OUI 68/68, zones re-remplies, `--all-track-errors`, parité) : 84 violations = **64 `track_width`** (erreur, A03 en S2) + 13 `silk_over_copper` + 3 `silk_overlap` + 3 `text_height` (A05 en S3) + 1 `lib_footprint_mismatch` (C7, existant) ; **1 non connecté** ; parité 0. Par rapport à `S1\regles` : 1 seule violation apparue, 0 disparue :
  - non connecté attendu : piste PCB_ADC B.Cu (137,9 ; 113,6) – TP7.1 (144,0 ; 106,0), raccordé en S2 (piste PCB_ADC du plan, (137,9 ; 106,0)) ;
  - `silk_over_copper` apparu : champ Référence de C6 (144,0 ; 107,25) sur la pastille de TP7, prévu par la simulation (correction 2 du plan : `move_footprint_text` vers (140,8 ; 107,25)).
- **pcbcheck** : 103 → 105 violations : « point de test requis absent » 5 → **0** ; « texte cuivre hauteur < 1,50 mm » 2 → 9 (7 étiquettes `${VALUE}` des TP, D-003-06) ; inchangés : 64 pistes < 0,381 (A03), 24 vias R06 (A02), 4 vias ≠ 0,7/0,3 (D-003-05), 3 textes < 1,0 (A05), 1 trait agrégé (433 traits = 406 + 3 + 24).
- **pcbcheck_derog** (`S1\fin\derog_apres_note.json`) : 6 dérogations décidées ; D-003-01 1/1, D-003-02 1/1, D-003-03 1/1, D-003-05 4/4, D-003-06 9/9 ; D-003-04 0/6 (ÉCART attendu : les 6 segments sont encore à 0,30, A03 en S2) ; 14 couvertes, 91 non couvertes = 64 (A03) + 24 (A02) + 3 (A05), toutes traitées par S2/S3. Code 1 attendu à ce stade.
- **diff_pcb** (sauvegarde de série → fin, `S1\fin\diff_pcb.json`) : +7 empreintes TP1–TP7 (positions ci-dessus), ~U3 property[Value] ; rien d'autre ; CRLF conservées (41 607 → 42 388, 0 LF seule).
- **diff_sch** : racine +15 / −0 / ~1 (ci-dessus), passée en LF (11 721 CRLF → 0, MCP_CAPACITES F5) ; `Relais.kicad_sch` 0 changement.
- **SHA-256 de fin** (`S1\fin\sha256_fin_avant_fermeture.txt`, identiques après `close_project(save=false)` avec `dirty false`) : pcb `4240D3C57CA8B258E2D61769F6B3F1355F2B3520954A25EA94D4FB833957F83A` (1 511 523 o), sch `60836D4EB1E0D5C37BF2D3C7DD347E238DFA8D0C7FC24A48AEF4CCB924264997` (231 395 o), Relais `2E72575F…8D8B` (inchangé), pro `A06F107AEB345FCDE59960D969B4C353A8B530E2413291E0D2464C057C065716` (19 999 o), dru `2386A195…36FB`, fp-lib-table `E40572EE…6C78`, sym-lib-table `193D2396…6215`. 8 sauvegardes `.mcp-backups` créées par les mutations PCB.

### HYPOTHÈSES
- H1 (plan) vérifiée : `create_netclass` sur une classe existante ne touche ni aux motifs ni aux autres champs (clearance, via, diffPair inchangés malgré la réponse « diffPairWidth 0.2 / diffPairGap 0.25 »).
- H2 (plan) : étiquettes `${VALUE}` des TP tournées avec l'empreinte — non mesuré en S1 (aucune violation de sérigraphie sur les TP sauf celle de C6 prévue) ; à confirmer par le DRC de S2/S3.
- H4 (plan) vérifiée : GND posé sur la broche d'un TP = connecté (ERC 0 erreur, sync : TP5/TP6 sur GND).
- H5 (plan) vérifiée : la sync n'a mis à jour que le champ Description des 7 TP neufs et la valeur de U3.

### RECOMMANDATIONS pour S2
- Partir de la fin de S1 (SHA-256 pcb `4240D3C5…F83A`) ; faire la sauvegarde `_sauvegarde_2026-12-16_avant_pcb_cuivre` ; exécuter S2 du plan tel quel (TP7 → piste PCB_ADC, vias A02 en mode tronçon pour DB1 5aea7293 et GND 95bd29c2, A03 64 segments, C6/U1).
- Contrôle de fin S2 : 0 non connecté, D-003-04 6/6.

## Étapes S2 + S3 — cuivre (A02, A03, A04), textes (A05, A06, A10), références (C02), easter eggs (A11) (16.12.2026, 18:40–18:50)

### Contrôles de départ (FAITS)
- `*.lck` : 0 (18:40). SHA-256 = fin de S1 (pcb `4240D3C5…F83A`, sch `60836D4E…4997`, Relais `2E72575F…8D8B`, pro `A06F107A…5716`, dru `2386A195…36FB`). `JETON_MCP.txt` réécrit « 003 / Etape S2+S3 … début 18:40 ».
- `PLAN_MCP.json` : SHA-256 `BC4DBBEF…918C` = plan simulé ; les **109 uuid** cités par S2/S3 sont présents une seule fois dans le vrai PCB (`chk_uuid`, 0 absent).
- Sauvegardes de série : `_sauvegarde_2026-12-16_avant_pcb_cuivre\` (301 fichiers, 4 518 170 o = source) ; `_sauvegarde_2026-12-16_avant_textes\` (301 fichiers, 4 565 326 o = source, PCB `757BEB7C…FF72` identique).
- Départ S2 (`S2\depart\`) = fin S1 : 84 violations, 1 non connecté, 0 parité, ERC 11 avertissements.
- MCP : `get_backend_state` (aucune carte) → `open_project` → `boardPath` = vrai fichier, `dirty false`, `diskChangedExternally false` ; revérifié avant S3.

### Corrections (FAITS)

| Lot | ID | Statut | Avant → après | Preuve |
|---|---|---|---|---|
| S2-L01 | A02 | CORRIGÉ | −14 vias (liste du plan) | `S2\lots\L01_diff_pcb.json` : via 68 → 54, rien d'autre. 1 appel refusé « Track not found » (faute de frappe de l'agent dans l'uuid b5a1f53f, rien supprimé), relancé avec l'uuid exact : 2e essai OK |
| S2-L02a/b | A02 | CORRIGÉ | −19 segments posés sur ces vias | `L02_diff_pcb.json` : segment 436 → 417, uuid = plan |
| S2-L03 | A02 | CORRIGÉ | +14 vias aux positions de plan_3 | 14 réponses `size 0.7, drill 0.3` ; fichier : 14 × 0,7/0,3 (`L03_diff_pcb.json`). Correspondance ancien → nouveau : 284e9262 → eb238ffd, e3e851f5 → 1d07f7b4, 9291a53f → 777d9224, 77b310a9 → e77838a2, 5aea7293 → 22a0a3c5, 00f98d94 → 282c1850, 95bd29c2 → a048cfbe, f6f6f49e → 2b6cf912, 74b9c60d → 6addc7ed, 53f135fc → 8fe205ae, ce3b9574 → 360302ea, 066fcefd → cbe6a119, b5a1f53f → 3efa3c88, da2a21fe → f41ae59f |
| S2-L04 | A02 | SANS OBJET | aucun via rendu à 0,6 | condition du plan (« seulement si add_via a rendu 0,6 ») non remplie : 0 appel |
| S2-L05a/b | A02 | CORRIGÉ | +22 segments 0,508 (19 remplacements + 3 tronçons DB1 F/B, GND F) | `L05_diff_pcb.json` ; `S2\g1_vias\` : 84 violations (= départ), **0 `clearance`, 0 `hole_clearance`**, 1 non connecté = TP7/PCB_ADC (prévu) |
| S2-L06a–d | A03 | CORRIGÉ | 60 segments 0,30 → 0,508 (54) / 0,381 (6) | contrôle après chaque lot (`larg.py`) : 15, 30, 45, 60/60 conformes, uuid conservés |
| S2-L07/L08 | A03 + A04 | CORRIGÉ | −6 segments, +11 segments (VDD 0,381 x 134,75 ; demi-segments B, A, BUS_12V_F, VDD au centre de TP1–TP4 ; PCB_ADC → TP7) | `S2\fin\diff_pcb.json` |
| S2-L09 | — | FAIT | `refill_zones` : 236 zones | — |
| S3-L01 | A05, A06, A10, C02 | CORRIGÉ | voir tableau récapitulatif | envoyé en 2 messages (3 suppressions + 9 modifications, puis 3 créations : supprimer avant de recréer) ; `S3\lots\L01_diff_pcb.json` : gr_text +3 −3 ~7, footprint ~2 (champ Référence C6, U1), rien d'autre |
| EE (S3-L01 n° 211 + S3-L02) | A11 | CORRIGÉ | +1 gr_text, +133 gr_poly B.SilkS | **EE2 déplacé du lot S3-L01 vers la phase easter eggs** (consigne : en dernier, DRC + netcompare juste avant et juste après). `import_svg_logo` EE3 (12) → `reload_board` → contrôle diff (EE2 + EE3 présents) → EE1 (121) → `reload_board` |
| S3-L03 | — | FAIT | `refill_zones` 236 zones, `save_board` sans argument, `is_dirty` : dirty false / diskChangedExternally false, `close_project(save=false)` | `get_backend_state` final : aucune carte chargée |

### Mesures de fin (FAITS, `S3\fin\`, `S3\apres_ee\`, 16.12.2026 18:50)
- **netcompare** : 0 différence (73 composants, 73 empreintes, 252 pastilles, 86 nets), avant et après les easter eggs.
- **ERC** (kicad-cli par `drc_copie.py`) : 0 erreur, 11 avertissements (9 `lib_symbol_mismatch`, 1 `missing_unit`, 1 `multiple_net_names`), identiques à S1.
- **DRC `drc_copie.py`, règles du projet** (canari OUI 68/68, zones re-remplies, parité) : **0 erreur, 12 avertissements** (11 `silk_over_copper` de sérigraphie de bibliothèque F1 ×4, F2 ×4, D2 ×1, logo U4 ×2 ; 1 `lib_footprint_mismatch` C7), **0 non connecté, 0 parité**. Évolution : 84 (S1) → 20 (fin S2) → 12 (avant EE) → 12 (après EE, **liste nominative identique**, `cmpdrc.py`). = simulation.
- **DRC `audit_JLC.kicad_dru`** (`S3\fin\jlc_*`) : 12 avertissements, même liste, 0 erreur cuivre/perçage, 0 non connecté.
- **pcbcheck** : 105 (fin S1) → 23 (fin S2) → **20** = 6 pistes 0,381 hors pied QFP + 4 vias 1,0/0,5 + 9 textes cuivre 1,4 + 1 trait agrégé (433 traits < 0,15, inchangé). Pistes {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169}, 0 < 0,381 ; vias {0,7/0,3 : 57 ; 1,0/0,5 : 11}, R06 0 (min 1,004) ; trous 68 + 61 + 10 = 139 ; textes sérigraphie h min 1,0 ; nom et BACNAT doublés cuivre/sérigraphie, écart 0,0.
- **pcbcheck_derog** : 20 violations, **20 couvertes, 0 non couverte, code 0** ; D-003-01 1/1, D-003-02 1/1, D-003-03 1/1, D-003-04 **6/6**, D-003-05 4/4, D-003-06 9/9.
- **diff contre la sauvegarde générale** (`S3\fin\diff_pcb_general.json`) : footprint +7 ~3, segment +33 −25 ~60 (width), via +14 −14, gr_text +4 −3 ~7, gr_poly +133, rien d'autre = diff de la simulation. Schéma racine : +15 / ~1 (S1), Relais : 0.
- **SHA-256 de fin** (`S3\fin\sha256_fin.txt`) : pcb `56BAE1307C265936CEFF04682AEF38FE539413F31C4E6768CDEB83AA81752DFF` (1 592 349 o, CRLF 44 365, 0 LF seule) ; sch `60836D4E…4997` (inchangé depuis S1) ; Relais `2E72575F…8D8B` ; pro `015991934294CE433107C5B29D7CBB908A7424B239F067CEBE56925971640E8C` (19 971 o) ; dru `2386A195…36FB` ; tables inchangées. 30 sauvegardes `.mcp-backups`.

### Pièges vus (FAITS)
- `save_board` sans argument a réécrit le PCB sous le nom `003_Contrôleur_Phares_Aileron.kicad_pcb` (casse du `.kicad_pro`) au lieu de `003_contrôleur_phares_aileron.kicad_pcb`. Même fichier pour Windows (insensible à la casse), contenu contrôlé ; la casse unifiée est celle que vise le renommage A10.
- Le `.kicad_pro` a été réécrit par le MCP pendant S2 (18:45:56) : 19 999 → 19 971 o, **JSON identique** (0 clé changée, 809 lignes), seules 6 chaînes passent de `ô`/`é` à « ô »/« é » en UTF-8 direct. Sans effet pour KiCad.
- `route_trace` rend 129,199999 / 130,199999 au lieu de 129,2 / 130,2 (1 nm) ; DRC : 0 non connecté, sans effet.
- Les 14 vias neufs sont `(free yes)` sans bloc `teardrops` (comme sur le 004).

### HYPOTHÈSES
- H2 (plan) vérifiée : étiquettes `${VALUE}` des TP sans violation de sérigraphie (DRC final : aucune violation sur TP1–TP7).
- H3 (plan) vérifiée : `add_via` a rendu 0,7/0,3 14 fois sur 14 dans cette session (après `create_netclass` Default via 0,7 de S1).

### RECOMMANDATIONS (FINITION et renommage)
- FINITION : Board Setup par `pro_board_setup.py` (exception a), puis gouttes + remplissage par `kicad-cli pcb drc --refill-zones --save-board` sur une COPIE (exception b) ; repartir du PCB `56BAE130…2DFF`.
- Renommage A10 (agent séparé) : le PCB porte déjà la casse `003_Contrôleur_Phares_Aileron.kicad_pcb`.

## Étape FINITION — points à la main, Board Setup, gouttes, contrôle final (16.12.2026, 18:53–19:01)

Fichiers : `COORD\003\correction_2026-12-16\finition\` (`test_sym\`, `test_sym_mesure\`, `test_c7\`, `test_c7_mesure*\`, `test_c7_diff*.json`, `sim_pro\`, `sim_pro_mesure\`, `sim_pro_sauvegarde_pro\`, `lot1_diff_pcb.json`, `lot1_drc\`, `lot1b_drc\`, `board_setup_avant\`, `fin\`) et `…\gouttes\` (`copie\`, `drc_save_board.json`, `diff_projet_copie.json`, `gouttes_compare.json`, `gouttes_perdues_11.txt`, `netcompare_copie.json`, `drc_copie_projet\`, `drc_copie_jlc\`). Nouveaux scripts, en lecture seule (py_compile 0, pyflakes 0, exécutés) : `scripts\003_fin_bloc_diff.py` (diff d'un bloc d'empreinte entre deux PCB, uuid masqués) et `scripts\003_fin_gouttes_pastilles.py` (pastille, pistes qui y aboutissent, rapport largeur / petit côté, `filter_ratio`). Réutilisés : `pro_board_setup.py`, `004_fin_geo.py`, `004_fin_gouttes.py`, `004_fin_pro_diff.py`, `004_drc_compare.py`.

### Contrôles de départ (FAITS)
- `*.lck` : 0 (18:53, puis avant chaque série et avant chaque écriture du `.kicad_pro` et du `.kicad_pcb`). SHA-256 = fin de S3 (pcb `56BAE130…2DFF`, sch `60836D4E…4997`, Relais `2E72575F…8D8B`, pro `01599193…0E8C`, dru `2386A195…36FB`). `get_backend_state` : aucune carte.
- `JETON_MCP.txt` : « 003 / Etape FINITION … début 18:53 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_finition\` : **301 fichiers, 4 598 968 octets** = source, 0 SHA-256 différent. Puis `_sauvegarde_2026-12-16_avant_gouttes\` : **301 fichiers, 4 598 978 octets**, 0 SHA-256 différent.

### Recherche d'outils MCP pour les points « à la main » (FAITS, `search_tools` + schémas lus, 18:54)
| Mot-clé | Résultat |
|---|---|
| teardrop, silk, exclude, attribute | 0 outil |
| schematic_text | `add_schematic_text`, `list_schematic_texts` (ajout et lecture seulement) |
| text, edit, delete, update | outils PCB (`update_graphic`, `delete_graphic`, `move_footprint_text`…) et `update_symbol_from_library` ; aucun outil n'édite ni ne supprime un texte de schéma. Catégories `schematic` (39 outils), `schematic_layout` (13), `schematic_batch` (6) parcourues |
| free, via | `modify_trace` (layer, net, width), `add_via` : aucun paramètre « free » ni « teardrops » |
| footprint, library | `edit_component` / `replace_component` (changer d'empreinte), `create_footprint` ; aucun outil sur les `fp_line` d'une empreinte posée |
| bom, dnp, no_connect, rename | exports, variantes, ajout de NC ; sans objet pour le 003 |

### Corrections (FAITS)
| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 003-A01 Board Setup | CORRIGÉ (exception a) | `rules` : min_hole_clearance 0,25 → 0,35 ; min_hole_to_hole 0,25 → 0,5 ; min_text_height 0,8 → 1,0 ; min_text_thickness 0,08 → 0,15 ; min_silk_clearance 0 → 0,15 ; `defaults` : silk_line_width 0,1 → 0,15 ; silk_text_thickness 0,1 → 0,15 ; silk_text_size_h/v déjà 1,0 (inchangés) | `pro_board_setup.py` : essai sur copie (`sim_pro\`), `--essai` puis écriture sur le projet après `close_project` : 7 clés, 0 CRLF / 809 LF conservées, 19 971 → 19 973 o, SHA `596D08CC…41AB` (= copie) ; 2e passage « rien à changer ». Relu à la fin : `004_fin_pro_diff.py` GÉNÉRALE → projet = ces 7 clés + 3 `track_width` de S1, rien d'autre. Aucune mutation MCP après l'écriture, le MCP n'a donc pas pu le réécrire |
| Sérigraphie révélée par `min_silk_clearance` 0,15 | CORRIGÉ | simulation (`sim_pro_mesure\`) : 12 → 23 avertissements, +11 `silk_overlap` → **0** : « ENTRÉE » c9c4d7ea, a958acf1, 36d4a47c y 138,50 → 138,52 (0,1389 mm des traits K4/K2/K6 → ≥ 0,15) ; références Q4 (125,70 → 125,77 ; 0,1122), Q6 (176,45 → 176,37 ; 0,1049 et 0,1232), U2 (y 91,456 → 91,51 ; 0,1306), D2 (y 135,95 → 136,01 ; 0,1198), D9 ((185,963 ; 118,02) → (186,3 ; 118,2) ; 0,0048 contre son contour et 0,1387 contre D8), Q7 ((192,70 ; 119,70) → (192,85 ; 119,80) ; 0,1284) | `lot1_diff_pcb.json` : footprint ~6 (`property[Reference]/at`), gr_text ~3 (`at`), rien d'autre. Q7 : 1er essai (192,76 ; 119,70) → 0,1412 mm (repère de broche 1 en diagonale), 2e essai retenu (`lot1b_drc\` : 12 avertissements, 0 `silk_overlap`). Aucun texte masqué |
| 9 `lib_symbol_mismatch` | À FAIRE À LA MAIN (facultatif) | ERC 9 → 9 sur copie | `update_symbol_from_library` (Device : D, LED ; Jumper : SolderJumper_2_Open ; power : PWR_FLAG) sur `test_sym\` : « 2 + 1 + 1 updated », ERC kicad-cli toujours **9** `lib_symbol_mismatch` (`test_sym_mesure\`) ; `diff_sch` : `exclude_from_sim` de SolderJumper yes → no, broches de PWR_FLAG réécrites, Relais CRLF → LF ; netcompare 0. Non appliqué au projet (aucun gain, effets de bord) |
| `lib_footprint_mismatch` C7 | À FAIRE À LA MAIN (facultatif) | 1 → 1 dans le projet | Cause (`003_fin_bloc_diff.py`) : coordonnées arrondies différemment de la bibliothèque (fp_rect ±1,879998 au lieu de ±1,88 ; fp_line 0,261248 au lieu de 0,261252), aucun effet de fabrication. Essai sur `test_c7\` : `edit_component(C7, footprint=…)` → avertissement disparu mais 1 parité `footprint_symbol_field_mismatch` (Description vide), corrigée par `sync_schematic_to_board` (dryRun = réel : « C7: field 'Description' ») → DRC 11, parité 0, netcompare 0 ; **mais** les 2 pastilles de C7 perdent leurs blocs `teardrops` et `pintype`, et l'empreinte perd `sheetname`/`sheetfile`/`units`, et C7 change d'uuid. Non appliqué au projet (dégradation > gain) |
| Gouttes et remplissage | CORRIGÉ (exception b) | voir ci-dessous | — |
| 14 vias `(free yes)` sans goutte | À FAIRE À LA MAIN | 14 vias libres, 0 bloc `teardrops` → toujours 0 goutte après régénération | aucun outil (tableau ci-dessus) |
| Note du schéma « F1 : 150 mA » | À FAIRE À LA MAIN | inchangé | aucun outil (tableau ci-dessus). Un `add_schematic_text` ajouterait un 2e texte sans pouvoir effacer l'ancien (deux valeurs contradictoires) : écarté |

### Gouttes et remplissage (exception b), en dernier (FAITS)
- Après la dernière mutation MCP (Q7, 2e essai) : `is_dirty` false → `close_project(save=false)` → `get_backend_state` : aucune carte ; Board Setup appliqué ensuite (ci-dessus).
- Copie du projet (sans sauvegardes ni `.history`) dans `gouttes\copie\003_Contrôleur_Phares_Aileron\` (29 fichiers, PCB `1223B35F…A784` = projet, pro `596D08CC`, dru `2386A195`).
- Sur la COPIE seulement : `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8) : 12 violations, 0 non connecté, 0 parité, « PCB sauvegardé », code 0. PCB du projet inchangé pendant ce temps (`1223B35F`).
- `diff_pcb.py` projet → copie : **seul type changé `zone_goutte`** 234 → 210 (+98 −122 ~24 contours) ; remplissages (non listés par l'outil) ; CRLF conservées (43 516, 0 LF seule) ; 1 592 357 → 1 562 792 o.
- `004_fin_gouttes.py` : avant 234 gouttes (167 ancrées avec piste, 0 pour Ø 0,6, **25 sans ancrage**, **42 sans piste**) ; après **210** (195 ancrées avec piste, 0 pour Ø 0,6, **14 sans ancrage**, **1 sans piste**). 14 sans ancrage : **corrigé le 16.12 à 21:05 (écart V1-03)** — ce sont 14 gouttes piste-piste générées par KiCad aux changements de largeur (13 des 15 lignes de défaut citent un segment à 0,381 : d958b674, 6944d93f, dc4c3212, 80777541, 1b51e484, 1d1edbb8, 54351211, c1a7a6c5, 1127e678, ou une piste VDD : 03deb315, 3190b0a8), identiques après régénération kicad-cli (`gouttes_2\gouttes_compare.txt`) ; la GÉNÉRALE du 003 en comptait 6 (mesure du vérificateur), et non « 25 » ni « bruit de méthode » ; les 14 vias libres n'en ont toujours pas. Ancrages nouveaux : 0. **Ancrages perdus : 11** (JP2.1, JP2.2, U2.6, U2.7, U3.16, U3.17, U3.29, U3.30, U3.31, U3.37, U3.43). Mesure (`003_fin_gouttes_pastilles.py`, `gouttes_perdues_11.txt`) : pistes 0,508 mm sur pastilles de 0,55 (U3), 0,5334 (U2) et 0,50 mm (JP2), rapport 0,924 / 0,952 / 1,016 > `filter_ratio` 0,9 de ces pastilles. KiCad ne crée donc pas de goutte ; les anciennes, dessinées pour des pistes de 0,30, étaient périmées. Les gouttes de U3.30/U3.31 (OSC1/OSC2) sont des zones et non du routage : pistes du quartz non touchées (largeur de S2, autorisée par la note du chef de projet, point 2).
- Copie : netcompare 0 (73/73/252/86) ; `drc_copie.py` projet : canari OUI 68/68, 12 avertissements, 0 erreur, 0 non connecté, parité 0, ERC 11 avertissements ; JLC : 12, 0 cuivre/perçage ; `004_drc_compare.py` (`lot1b` ↔ copie) : 0 seulement A, 0 seulement B, 0 description changée.
- Appliqué : sauvegarde `_avant_gouttes` vérifiée, puis `Copy-Item` du seul `.kicad_pcb` de la copie sur celui du projet : SHA `1223B35F…A784` → **`591CE7CE3384A2C7778A980D915FC566D26458DEBFC406778C82C271130997DE`** (1 562 792 o) = copie. `--save-board` jamais lancé sur le fichier du projet. Aucune mutation MCP après.

### Contrôle final (FAITS, `finition\fin\`, fichiers du projet, 19:00)
- **netcompare** : 0 différence (73 composants, 73 empreintes, 252 pastilles, 86 nets).
- **ERC** kicad-cli : **0 erreur**, 11 avertissements = 9 `lib_symbol_mismatch` (à la main, facultatif) + 1 `missing_unit` (K7 unité C non placée, existant) + 1 `multiple_net_names` VDD/+5V (voulu).
- **DRC** (`drc_copie.py`, `.kicad_dru` du projet + Board Setup, canari OUI 68/68, `--refill-zones`, parité) : **0 erreur, 0 non connecté, parité 0, 12 avertissements** = 11 `silk_over_copper` (traits de bibliothèque F1 ×4, F2 ×4, D2 ×1, logo U4 ×2, 0,090–0,096 mm, Q2 : acceptés, JLC rogne) + 1 `lib_footprint_mismatch` C7 (arrondi de 2 µm, ci-dessus). 0 `hole_clearance`, 0 `hole_to_hole`, 0 `text_height`, 0 `text_thickness`, 0 `silk_overlap` avec les nouveaux minimums.
- **DRC `audit_JLC.kicad_dru`** : canari OUI, mêmes 12 avertissements de sérigraphie, **0 violation cuivre/perçage**, 0 non connecté.
- **DRC sans `--refill-zones`** (`fin\sans_refill_drc.json`) ↔ avec : 0 seulement A, 0 seulement B, 0 description changée → remplissage enregistré à jour.
- **pcbcheck** : 20 violations (6 pistes 0,381 hors pied du QFP, 4 vias 1,0/0,5, 9 textes cuivre 1,4, 1 ligne agrégée de 433 traits < 0,15) ; **pcbcheck_derog : 20 couvertes, 0 non couverte, code 0** (D-003-01 1/1, 02 1/1, 03 1/1, 04 6/6, 05 4/4, 06 9/9). Pistes {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169} ; vias {0,7/0,3 : 57 ; 1,0/0,5 : 11}, R06 0 (min 1,004) ; 139 trous ; 7 TP ; RJ12 J9/J11 inchangés (1/6 BUS_12V, 2/5 GND, 3 A, 4 B), J1 (ICSP) inchangé.
- **diff_pcb (série `avant_finition` → fin)** : footprint ~6 (champs Référence Q4, Q6, Q7, U2, D2, D9), gr_text ~3 (« ENTRÉE »), zone_goutte 234 → 210 ; rien d'autre.
- **diff_pcb (GÉNÉRALE → fin)** (`fin\diff_pcb_generale.json`) : footprint 66 → 73 (+7 ~9), gr_poly 0 → 133, gr_text 30 → 31 (+4 −3 ~7), segment 436 → 444 (+33 −25 ~60 largeur), via 68 → 68 (+14 −14), zone_goutte 234 → 210 (+98 −122 ~24) = liste de S3 + cette étape.
- **diff_sch (GÉNÉRALE → fin)** : racine +15 / −0 / ~1 (S1 : TP1–TP7, #PWR016/017, 5 global_labels, lib_symbol TP, valeur U3) ; Relais 0. Schéma non modifié dans cette étape.
- **SHA-256 fin** (`fin\sha256_fin.txt`, 0 `.lck`) : pcb `591CE7CE3384A2C7778A980D915FC566D26458DEBFC406778C82C271130997DE` (1 562 792 o) ; pro `596D08CCD32EACD28E49C02C07AAEDC06F5AC8ABB9EC342B5FDA583C0E3D41AB` (19 973 o) ; sch `60836D4EB1E0D5C37BF2D3C7DD347E238DFA8D0C7FC24A48AEF4CCB924264997` ; Relais `2E72575F…8D8B` (= GÉNÉRALE) ; dru `2386A195…36FB` ; fp-lib-table `E40572EE…6C78` ; sym-lib-table `193D2396…6215` ; `.kicad_prl`, `_drc_violations.json`, `.dsn`, `ERC.rpt` = GÉNÉRALE.

### Pièges vus (FAITS)
- PowerShell ne distingue pas la casse des noms de variables : `$f` (variable de boucle) a écrasé `$F` (dossier de travail). Les sorties d'une simulation sont parties dans un dossier `CE\RELAY8_V23079F1101B301_TEC.kicad_mod\` créé par erreur à 18:55 (63 fichiers, tous de cette minute). Ils ont été déplacés dans `finition\sim_pro_mesure\` et `finition\sim_pro_sauvegarde_pro\`, puis le dossier vide a été retiré. Aucun fichier de projet n'a été touché.
- `edit_component(footprint)` recrée l'empreinte (nouvel uuid, champ Description vide, plus de `teardrops`/`pintype` sur les pastilles) : à ne pas utiliser pour « mettre à jour depuis la bibliothèque ».
- `update_symbol_from_library` annonce « updated » sans supprimer `lib_symbol_mismatch` (comme dans la sonde).

### HYPOTHÈSES
- H1 (reformulée en FINITION n° 2, écart V1-03) : les 14 « sans ancrage » sont des gouttes piste-piste (changements de largeur), pas des gouttes orphelines ; KiCad les régénère lui-même à l'identique (FAIT : `gouttes_2\`, 210 → 210, 0 ancrage perdu ou gagné).
- H2 : passer les 14 vias libres en « non libres » et activer leurs gouttes à la main n'a aucun effet électrique (DRC 0 erreur, netcompare 0 aujourd'hui).

### RECOMMANDATIONS
- Vérification indépendante puis renommage A10 (agent séparé) à partir du PCB `591CE7CE…97DE` ; après le renommage, relancer `pro_board_setup.py --essai` pour vérifier que le Board Setup est toujours là.
- À la main (liste dans `A_FAIRE_A_LA_MAIN.md`, carte 003) : note « F1 : 250 mA » ; après le renommage, enregistrer une fois dans Eeschema (128 instances) ; si voulu : 14 vias libres + gouttes, symboles et C7 depuis la bibliothèque ; au banc : SW2 et G6S.

## Étape ARRONDIS — coins arrondis alignés sur les trous M3 (16.12.2026, 20:47–20:51)

Demande de Nathanaël (16.12, 19:22) : « que tous mes PCB aient des coins arrondis alignés avec les trous pour les vis ». Règle du chef de projet : ne jamais déplacer un trou, ne pas changer les dimensions extérieures ; dx = dy → arc concentrique ; sinon arc tangent de rayon min(dx, dy), centre au plus près du trou, écart rapporté. Fichiers : `COORD\003\correction_2026-12-16\arrondis\` (`mesures_avant.json/.txt`, `mesures_avant_controle.txt`, `kicad_pro_reecrit_par_MCP_01599193.kicad_pro`, `fin\`). Scripts : `scripts\arrondis_coins.py` (commun, écrit par l'étape ARRONDIS du 004, réutilisé tel quel) ; nouveau `scripts\003_arrondis_controle.py` (lecture seule du JSON : objets dont la distance au bord diminue, objets à < 0,5 mm du futur bord ; py_compile 0, pyflakes 0, exécuté code 0).

### Contrôles de départ (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE » (004 ARRONDIS fini à 20:45) ; aucune sauvegarde `avant_arrondis`, aucun dossier `arrondis\` ; SHA-256 de tous les fichiers du projet = fin de FINITION (pcb `591CE7CE…97DE`, pro `596D08CC…41AB`, sch `60836D4E…4997`, Relais `2E72575F…8D8B`, dru `2386A195…36FB`) ⇒ étape jamais commencée, rien à reprendre.
- `*.lck` : 0 (20:47, avant l'écriture, après la restauration du `.kicad_pro`, à la fin). `JETON_MCP.txt` : « 003 / Etape ARRONDIS debut 20:47 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_arrondis\` : **301 fichiers, 4 569 413 o** = source, 0 SHA-256 différent.
- `get_backend_state` : aucune carte → `open_project` du vrai `.kicad_pro` → `boardPath` = vrai `003_Contrôleur_Phares_Aileron.kicad_pcb`, `dirty false`, `diskChangedExternally false`.

### Mesures (FAITS : fichier + `list_graphics("Edge.Cuts")` + `get_component_pads`, concordants)
- Contour avant : 4 `gr_line` Edge.Cuts, trait 0,10 mm : 89b36784 (100 ; 70)–(204,3 ; 70), 14c2df2c (100 ; 152)–(100 ; 70), e2a7531c (204,3 ; 70)–(204,3 ; 152), 9cded23b (204,3 ; 152)–(100 ; 152) ⇒ **104,3 × 82,0 mm**.
- Trous : 4 × `00_Mecanic:Spacer_M3x10mm` (M3x1–M3x4), pastille `npth` ronde 3,2, perçage 3,2, au centre de l'empreinte.

| Coin | Trou (centre) | dx (bord latéral) | dy (bord haut/bas) | Rayon | Centre de l'arc | Écart arc – trou | Verdict |
|---|---|---|---|---|---|---|---|
| haut-gauche (100 ; 70) | M3x1 (105,000 ; 76,000) | 5,000 | **6,000** | 5,00 | (105,000 ; 75,000) | **1,000 mm** | tangent, non concentrique (point de rapport) |
| haut-droit (204,3 ; 70) | M3x2 (199,300 ; 76,000) | 5,000 | **6,000** | 5,00 | (199,300 ; 75,000) | **1,000 mm** | tangent, non concentrique (point de rapport) |
| bas-gauche (100 ; 152) | M3x3 (105,000 ; 147,000) | 5,000 | 5,000 | 5,00 | (105,000 ; 147,000) | 0,000 mm | concentrique exact |
| bas-droit (204,3 ; 152) | M3x4 (199,300 ; 147,000) | 5,000 | 5,000 | 5,00 | (199,300 ; 147,000) | 0,000 mm | concentrique exact |

- Option pour Nathanaël (NON appliquée, règle du chef de projet) : réduire la carte de |dx − dy| = **1,0 mm par le haut** (bord haut y 70 → 71, carte 104,3 × 81,0 mm) pour des arcs R 5 exactement concentriques en haut. Conséquence mesurée : les 4 textes BACNAT / nom (y 71,9, hauteur 1,4) passeraient à ≈ 0,06 mm du bord ⇒ à descendre d'au moins 1 mm. Inscrit dans `A_FAIRE_A_LA_MAIN.md` (carte 003) comme décision à prendre.
- Autour des coins (fenêtre 10 mm, distance au futur bord, demi-trait compris ; `mesures_avant_controle.txt`) : seuls les remplissages des zones GND 7b810181 (F.Cu) et 8c925856 (B.Cu) passaient sous 0,5 mm (0,5005 → −1,3065 mm, perte 1,807) ⇒ re-remplissage ; sérigraphie la plus proche = traits B.SilkS des entretoises 2,086 mm (haut, perte 0,064) et 1,725 mm (bas, perte 0,425) ; courtyards : cercle B.CrtYd des entretoises 1,475 mm (inchangé) ; pistes ≥ 5,146 mm (perte 0) ; pastille la plus proche SW2.6 1,6475 mm (perte 0) ; textes BACNAT 1,06 mm (perte 0) ; champs F.Fab (non fabriqués) 1,311 mm. Aucune pastille, via, piste, courtyard ni texte requis dans les 4 zones retirées. Le courtyard F.CrtYd de J4 à 0,475 mm du bord gauche est existant, hors zone de coin (perte 0), sans violation DRC.

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| ARR-1 contour arrondi R 5 | CORRIGÉ (1er essai) | 4 `gr_line` rectangulaires → 4 `gr_line` b5d50792 (100 ; 147)–(100 ; 75), d081dc13 (105 ; 70)–(199,3 ; 70), f4c219f5 (204,3 ; 75)–(204,3 ; 147), cea3c0fe (199,3 ; 152)–(105 ; 152) + 4 `gr_arc` e742ae7e (100 ; 75)/(101,464466 ; 71,464466)/(105 ; 70), 33e1c975 (199,3 ; 70)/(202,835534 ; 71,464466)/(204,3 ; 75), da74c48b (204,3 ; 147)/(202,835534 ; 150,535534)/(199,3 ; 152), b548efdd (105 ; 152)/(101,464466 ; 150,535534)/(100 ; 147) ; centres d'arc (105 ; 75), (199,3 ; 75), (199,3 ; 147), (105 ; 147) | `replace_board_outline(shape="rounded_rectangle", x 100, y 70, width 104.3, height 82, cornerRadius 5, unit mm)` : « removed 4 old item(s) » ; même rayon aux 4 coins ⇒ aucun `update_graphic` de géométrie nécessaire. Pas d'essai sur copie : même outil, mêmes paramètres et même résultat qu'au 004 (20:38–20:45), sauvegarde de série faite |
| ARR-2 trait du contour | CORRIGÉ | 0 (écrit par `replace_board_outline`) → 0,15 mm sur les 8 éléments (JLC [ORD] ; 0,10 avant l'étape) | 8 × `update_graphic(uuid, width=0.15)` en un lot : réponses `width 0.15` ; `diff_pcb` : 8 × `w=0.15` |
| ARR-3 remplissage | CORRIGÉ | zones GND à −1,307 mm du futur bord → **0,5005 mm** du bord arrondi (min sur les 4 coins) | `refill_zones` : 212 zones ; `is_dirty` false ; gouttes (`zone_goutte`) inchangées (diff) |
| ARR-4 `.kicad_pro` réécrit par le MCP | CORRIGÉ (restauration de la sauvegarde de série) | à la 1re mutation, le MCP a réécrit le Board Setup : `596D08CC…41AB` → `01599193…0E8C` (19 971 o), 7 clés exactement (`004_fin_pro_diff.py`, `fin\pro_reecrit_vs_restaure.txt`) : min_hole_clearance 0,35 → 0,25, min_hole_to_hole 0,5 → 0,25, min_silk_clearance 0,15 → 0, min_text_height 1,0 → 0,8, min_text_thickness 0,15 → 0,08, silk_line_width et silk_text_thickness 0,15 → 0,1 → après `close_project(save=false)` et 0 `.lck`, `.kicad_pro` de `_sauvegarde_2026-12-16_avant_arrondis` recopié : **`596D08CC…41AB` (19 973 o)** = fin de FINITION | version réécrite conservée : `arrondis\kicad_pro_reecrit_par_MCP_01599193.kicad_pro` (= fin de S3, même piège qu'au 004) |

### Contrôle final (FAITS, `arrondis\fin\`, fichiers du projet, 20:50)
- **diff_pcb (série `avant_arrondis` → fin)** (`fin\diff_pcb_serie.txt/.json`) : gr_arc 0 → 4 (+4), gr_line 4 → 4 (+4 −4) ; **rien d'autre** (0 empreinte, 0 piste, 0 via, 0 texte, 0 zone_goutte ; remplissages changés, non listés par l'outil, attendu). CRLF conservées (43 723, 0 LF seule). 1 562 792 → 1 581 537 o.
- **diff_sch** racine et Relais (série → fin) : 0 / 0 / 0 (schéma non touché, SHA inchangés).
- **pcbcheck** : contour `present`, 104,30 × 82,00 mm (xmin 100, ymin 70, xmax 204,3, ymax 152), primitives {line 4, arc 4}, **extrémités non appariées 0, contour fermé True**, `rectangle_axes` False (attendu) ; 20 violations (mêmes types et nombres qu'en FINITION) ; **pcbcheck_derog : 20 couvertes, 0 non couverte, code 0** (D-003-01 à 06). RJ12 J9/J11 et J1 inchangés ; 7 TP.
- **netcompare** : 0 différence (73 composants, 73 empreintes, 252 pastilles, 86 nets).
- **DRC `drc_copie.py`** (`.kicad_dru` du projet + Board Setup restauré, canari OUI 68/68, `--refill-zones`, parité) : **0 erreur, 0 non connecté, parité 0, 12 avertissements** (11 `silk_over_copper` de bibliothèque + 1 `lib_footprint_mismatch` C7) ; **0 `copper_edge_clearance`, 0 `silk_edge_clearance`**, 0 `invalid_outline`. `004_drc_compare.py` FINITION ↔ ARRONDIS : 0 seulement A, 0 seulement B, 0 description changée.
- **DRC `audit_JLC.kicad_dru`** : canari OUI 68/68, mêmes 12 avertissements, 0 cuivre/perçage, 0 non connecté ; comparaison FINITION ↔ ARRONDIS : 0 / 0 / 0.
- **ERC** : 0 erreur, 11 avertissements (9 `lib_symbol_mismatch`, 1 `missing_unit`, 1 `multiple_net_names`), inchangé.
- Contrôle point par point sur le fichier final (`fin\mesures_apres.json`, `fin\mesures_apres_controle.txt`) : distance minimale au bord arrondi en zone de coin : remplissage cuivre 0,5005 ; pastille 1,6475 ; piste 5,146 ; courtyard 1,475 (entretoise) ; sérigraphie 1,725 ; trou NPTH 3,40 ; **0 cuivre à < 0,5 mm** ; seuls objets < 0,5 mm : 2 traits F.CrtYd de J4 à 0,475 mm (existants, hors coin, perte 0).
- `get_backend_state` final (après `close_project(save=false)`, `is_dirty` false avant) : `loadedProject false`, `loadedBoard false`.
- **SHA-256 fin** (`fin\sha256_fin.txt`, 0 `.lck`) : pcb **`690E6838F7B8A60B808EE2F8F4AA99649ABE8021B4F5C3324E25AEA74CFB6936`** (1 581 537 o) ; pro `596D08CCD32EACD28E49C02C07AAEDC06F5AC8ABB9EC342B5FDA583C0E3D41AB` (19 973 o) ; sch `60836D4EB1E0D5C37BF2D3C7DD347E238DFA8D0C7FC24A48AEF4CCB924264997` ; Relais `2E72575F674B555CEF41FD0936F0203BC94260B9376B516F4BA08D999D046D8B` ; dru `2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB` ; fp-lib-table `E40572EE…6C78` ; sym-lib-table `193D2396…6215` ; `.kicad_prl`, `_drc_violations.json`, `.dsn`, `ERC.rpt` non touchés.

### HYPOTHÈSES
- H1 : `replace_board_outline` écrit un trait de 0 (comme au 004) ; d'où les 8 `update_graphic(width)`.
- H2 : avec r imposé = min(dx, dy) = 5, l'écart de 1,0 mm en haut est le minimum de la règle ; un arc tangent R 5,5 (centre (105,5 ; 75,5)) réduirait l'écart à 0,707 mm, mais sort de la règle du chef de projet : non appliqué.

### RECOMMANDATIONS
- **Étape FIN** (suivante) : régénérer gouttes et remplissage (exception b) à partir du PCB `690E6838…6936` ; réappliquer et relire le Board Setup **après** la dernière mutation MCP (restauré ici à `596D08CC`, mais `min_track_width` 0,381 reste à ajouter, voir `ETAT_REPRISE.md` et `verification_1.md` V1-01).
- **Fabrication** : contour 104,3 × 82,0 mm, coins R 5 mm (bas centrés sur les trous M3, haut tangents à 1,0 mm du centre des trous) ; regarder le Gerber Edge.Cuts (4 arcs) ; LISEZMOI à mettre à jour.
- Décision de Nathanaël : option « réduire de 1,0 mm par le haut » (ci-dessus), non appliquée.

## Étape FINITION n° 2 — après ARRONDIS : écarts V1-01 à V1-04, Board Setup `min_track_width`, gouttes et remplissage, contrôle final (16.12.2026, 20:59–21:05)

Fichiers : `COORD\003\correction_2026-12-16\finition_2\` (`test_pro\`, `board_setup_avant\`, `pro_diff_generale.txt`, `fin\`) et `…\gouttes_2\` (`copie\`, `copie_drc_save.json`, `diff_projet_copie.txt/.json`, `gouttes_compare.txt/.json`, `blocs_projet_copie.txt`). **Aucune mutation MCP dans cette étape** (aucun outil MCP n'était utile, voir la recherche) : le MCP n'a donc pas pu réécrire le `.kicad_pro`. Scripts réutilisés tels quels (aucun nouveau) : `pro_board_setup.py` (py_compile 0, pyflakes 0), `004_fin_pro_diff.py`, `004_fin_gouttes.py`, `004_verif3_blocs.py` (lecture seule), `004_drc_compare.py`, `diff_pcb.py`, `diff_sch.py`, `drc_copie.py`, `netcompare.py`, `pcbcheck.py`, `pcbcheck_derog.py`.

### Contrôles de départ et reprise (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE » (004 FIN finie à 20:58) ; aucune sauvegarde `avant_finition_2`, aucun dossier `finition_2\` ; SHA-256 des 11 fichiers du projet = fin d'ARRONDIS (pcb `690E6838…6936`, pro `596D08CC…41AB`, sch `60836D4E…4997`, Relais `2E72575F…8D8B`, dru `2386A195…36FB`) ⇒ étape jamais commencée, rien à reprendre.
- `*.lck` : 0 (20:59, avant l'écriture du `.kicad_pro`, à la fin, 21:04). `JETON_MCP.txt` : « 003 / Etape FIN (finition apres ARRONDIS) debut 2026-12-16 20:59 ». `get_backend_state` : aucune carte chargée ; `close_project(save=false)` avant le Board Setup : « No project was loaded ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_finition_2\` (le nom `avant_finition` existe depuis 18:53) : **301 fichiers, 4 588 158 o** = source, 0 SHA-256 différent. Piège : le 1er passage n'avait copié que 34 fichiers, car `.history` est caché (`Get-ChildItem` sans `-Force`) ; complété par les 267 fichiers manquants, puis revérifié.

### Recherche d'outils MCP pour les points « à la main » (FAITS, `search_tools` + schémas lus, 21:00)
| Mot-clé | Résultat |
|---|---|
| exclude, teardrop, silk, attribute, fp_line, title | 0 outil |
| schematic_text | `add_schematic_text` (schéma lu : ajout seulement), `list_schematic_texts` |
| text, update, edit, delete | outils PCB (`add_board_text`, `update_graphic`, `delete_graphic`, `move_footprint_text`, `edit_component`…) et `update_symbol_from_library` ; aucun n'édite ni ne supprime un texte de schéma |
| free | 4 outils d'autoroutage (`autoroute`, `export_dsn`, `import_ses`, `check_freerouting`) |
| via | `add_via` (schéma lu : net, position, viaType), `modify_trace` (schéma lu : layer, net, width) : aucun « free » / « teardrops » |
| pad, footprint | `edit_footprint_pad` (schéma lu : pastille d'un fichier `.kicad_mod` de bibliothèque, taille / position / perçage / forme), `set_footprint_type`, `create_footprint` : rien sur les `fp_line` d'une empreinte posée |
| bom, dnp, no_connect, zone, label, plugin | exports ; variantes ; ajout de NC ; zones ; labels ; `kicad_run_action_plugin` / `kicad_gui_*` (clics dans Pcbnew, interdits) |
| rule | `set_design_rules` (schéma lu) a `minTrackWidth`, mais c'est une mutation MCP qui réécrit le Board Setup (FAIT en ARRONDIS) ⇒ exception (a) retenue |

⇒ note « F1 : 250 mA », 14 vias libres sans goutte (V1-04), 9 `lib_symbol_mismatch`, C7, traits de bibliothèque, enregistrement Eeschema après renommage, cartouche M9 : **restent À FAIRE À LA MAIN** (inchangés).

### Corrections (FAITS)
| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| V1-01 / 003-A01 `min_track_width` | CORRIGÉ (exception a) | 0,2 → **0,381** ; les 7 autres clés déjà aux cibles | essai sur copie (`finition_2\test_pro\`) : `--essai` 1 clé ; refus code 2 avec un `.lck` ; écriture ; 2e passage « rien à changer ». Projet (0 `.lck`) : 1 clé, 0 CRLF / 809 LF conservées, 19 973 → 19 975 o, SHA `596D08CC…41AB` → **`31788F1F…6392`** (= copie de test) ; sauvegarde `finition_2\board_setup_avant\` ; 2e passage `--essai` : « rien à changer ». `004_fin_pro_diff.py` GÉNÉRALE → projet (`pro_diff_generale.txt`) : 8 clés Board Setup + 3 `track_width` de classe, rien d'autre. Relu à la fin (`fin\board_setup_relu.txt`) : 0,381 / 0,35 / 0,5 / 1,0 / 0,15 / 0,15 ; défauts 0,15 / 0,15 / 1,0 / 1,0 |
| Sérigraphie révélée par le Board Setup | SANS OBJET | 0 nouvel avertissement : `min_track_width` ne touche pas la sérigraphie ; DRC FIN2 = ARRONDIS (12 = 12) | `004_drc_compare.py` ARRONDIS ↔ FIN2 : 0 / 0 / 0 |
| V1-02 statuts manquants | CORRIGÉ (dossier) | A08, A09, C01, C03, M9 sans statut → lignes ajoutées au tableau récapitulatif | ce fichier |
| V1-03 explication des gouttes | CORRIGÉ (dossier) | « bruit de méthode » → gouttes piste-piste, mesure à l'appui | section FINITION, H1, ligne 003-C01 |
| FIN2-2 gouttes et remplissage (exception b) | CORRIGÉ : déjà à jour, **fichier du projet non remplacé** | copie `gouttes_2\copie\` (29 fichiers, PCB `690E6838…`) ; sur la COPIE seulement : `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8) : 12 violations, 0 non connecté, 0 parité, « PCB sauvegardé », code 0 ; SHA `87E45AB6…718B`, 1 581 537 o (même taille) ; projet inchangé pendant ce temps | `diff_pcb.py` projet → copie : **0 ajout, 0 retrait, 0 modifié** (zones de goutte comprises), CRLF 43 723 des deux côtés ; `004_verif3_blocs.py` : 977 blocs des deux côtés, **multiensemble identique** (remplissages compris), 0 bloc seulement d'un côté, seul l'ordre diffère (208 rangs, blocs `zone`). `004_fin_gouttes.py` : 210 → 210, ancrées avec piste 195 → 195, Ø 0,6 : 0 → 0, sans ancrage 14 → 14 (piste-piste), sans piste 1 → 1, ancrages perdus 0, gagnés 0 ; vias 68 dont 14 libres sans bloc `teardrops` (V1-04). netcompare copie : 0. Choix : ne pas copier un fichier de même contenu (cela changerait le SHA sans rien changer, comme au 004). `--save-board` jamais lancé sur le projet |

### Contrôle final (FAITS, `finition_2\fin\`, fichiers du projet, 21:03)
- **netcompare** : 0 différence (73 composants, 73 empreintes, 252 pastilles, 86 nets).
- **ERC** kicad-cli : **0 erreur**, 11 avertissements = 9 `lib_symbol_mismatch` (à la main, facultatif) + 1 `missing_unit` (K7 unité C, existant) + 1 `multiple_net_names` VDD/+5V (voulu).
- **DRC `drc_copie.py`** (`.kicad_dru` du projet + Board Setup complet, canari OUI 68/68, `--refill-zones`, parité) : **0 erreur, 0 non connecté, parité 0, 12 avertissements**, tous justifiés : 11 `silk_over_copper` (U08, traits de bibliothèque F1 ×4, F2 ×4, D2 ×1, logo U4 ×2 ; Q2 acceptés, JLC rogne) + 1 `lib_footprint_mismatch` C7 (arrondi de 2 µm, facultatif). ARRONDIS ↔ FIN2 : 0 seulement A, 0 seulement B, 0 description changée.
- **DRC `audit_JLC.kicad_dru`** : canari OUI 68/68, 12 avertissements (mêmes), **0 cuivre/perçage**, 0 non connecté ; ARRONDIS ↔ FIN2 : 0 / 0 / 0.
- **DRC sans `--refill-zones`** (`fin\sans_refill_drc.json`, sous-copie inchangée) ↔ avec : 12 = 12, 0 / 0 / 0 ⇒ remplissage enregistré à jour.
- **pcbcheck** : contour 104,30 × 82,00 mm, fermé, {line 4, arc 4} ; pistes {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169}, 0 < 0,381 ; vias {0,7/0,3 : 57 ; 1,0/0,5 : 11}, R06 0 (min 1,004) ; trous 68 + 61 + 10 = **139** ; textes sérigraphie h min 1,0 / trait min 0,15 ; nom et BACNAT doublés F.Cu/F.SilkS, écart 0,0 ; 7 TP ; RJ12 J9/J11 1/6 BUS_12V, 2/5 GND, 3 A, 4 B et J1 inchangés ; **20 violations** ; **pcbcheck_derog : 20 couvertes, 0 non couverte, code 0** (D-003-01 1/1, 02 1/1, 03 1/1, 04 6/6, 05 4/4, 06 9/9).
- **diff_pcb (série `avant_finition_2` → fin)** : 0 / 0 / 0 (PCB identique, SHA inchangé). **diff_pcb (GÉNÉRALE → fin)** (`fin\diff_pcb_generale.txt/.json`) : footprint 66 → 73 (+7 ~9), gr_arc 0 → 4, gr_line 4 → 4 (+4 −4), gr_poly 0 → 133, gr_text 30 → 31 (+4 −3 ~7), segment 436 → 444 (+33 −25 ~60 largeur), via 68 → 68 (+14 −14), zone_goutte 234 → 210 (+98 −122 ~24) = S1 + S2 + S3 + FINITION + ARRONDIS.
- **diff_sch (GÉNÉRALE → fin)** : racine +15 / −0 / ~1 (TP1–TP7, #PWR016/017, 5 global_labels, lib_symbol TP, valeur U3) ; Relais 0 / 0 / 0.
- **SHA-256 fin** (`fin\sha256_fin.txt`, 0 `.lck`) : pcb `690E6838F7B8A60B808EE2F8F4AA99649ABE8021B4F5C3324E25AEA74CFB6936` (1 581 537 o, **inchangé**) ; pro **`31788F1FEA11BF9A29B845D5419BB5B9FB9F4F2201B854006A36453870DC6392`** (19 975 o, **seul fichier modifié**) ; sch `60836D4EB1E0D5C37BF2D3C7DD347E238DFA8D0C7FC24A48AEF4CCB924264997` ; Relais `2E72575F674B555CEF41FD0936F0203BC94260B9376B516F4BA08D999D046D8B` ; dru `2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB` ; fp-lib-table `E40572EE…6C78` ; sym-lib-table `193D2396…6215` ; prl `F1DBC532…3B99`, `_drc_violations.json` `F723B7D3…82CF`, `.dsn` `8DD3B882…CDD9`, `ERC.rpt` `B6E15D3F…E308` non touchés.

### HYPOTHÈSES
- H1 : `refill_zones` du MCP (ARRONDIS) a déjà produit le même remplissage et les mêmes gouttes que kicad-cli ; seul l'ordre d'écriture des zones diffère (FAIT à l'appui : multiensemble identique).
- H2 : `min_track_width` du Board Setup ne change pas les Gerbers (le `.kicad_dru` impose déjà 0,381 par U02 ; PCB inchangé).

### RECOMMANDATIONS
- Vérification n° 2, puis renommage A10 (agent séparé) à partir du PCB `690E6838…6936` et du `.kicad_pro` `31788F1F…6392` ; après le renommage, `pro_board_setup.py --essai` doit répondre « rien à changer ».
- Fabrication (A08, A09) après le renommage : 139 trous, contour 104,3 × 82,0 mm à coins R 5 (bas concentriques aux trous M3, haut tangents à 1,0 mm du centre des trous), Gerber Edge.Cuts à regarder (4 arcs), LISEZMOI à mettre à jour.
- Après toute retouche par le MCP ou dans KiCad : relancer `pro_board_setup.py` (KiCad et MCP fermés) et régénérer gouttes et remplissage (exception b).

## Étape RENOMMAGE — 003-A10, `003_Contrôleur_Phares_Aileron` → `003_Contrôleur_Phares_Aileron_Urgence` (16.12.2026, 21:23–21:30)

Sorties : `COORD\003\correction_2026-12-16\renommage\` (`avant_enregistrement\`, `apres_sync\`, `fin\sha256_fin.txt`). Nouveaux chemins :
- CARTE = `CE\003_Contrôleur_Phares_Aileron_Urgence\` ;
- PROJET = `CARTE\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron_Urgence\` ;
- ancienne carte archivée = `CE\_archives\2026-12-16\003_Contrôleur_Phares_Aileron\`.

### Contrôles de départ (FAITS)
- 0 `*.lck` dans l'ancienne carte (récursif, `-Force`) ; aucun processus kicad/eeschema/pcbnew.
- `get_backend_state` : `loadedProject: false`, aucune carte chargée ⇒ pas de `close_project` à faire. `JETON_MCP.txt` pris à 21:23 (avant : « LIBRE / 002 … fin 21:22 »).
- 11/11 SHA-256 de l'ancien projet = `finition_2\fin\sha256_fin.txt` (pcb `690E6838…6936`, pro `31788F1F…6392`).

### Copie et renommage (FAITS)
- `robocopy <ancienne carte> <CARTE> /E /XD "*-backups" /COPY:DAT /DCOPY:T` : code 1 (copie réussie). 2 461 fichiers et 59 484 957 o des deux côtés ; **2 461/2 461 SHA-256 identiques**. Exclus : 66 fichiers (71,7 Mo) dans `003_Contrôleur_Phares_Aileron-backups\` et `.mcp-backups\`, conservés dans l'archive.
- `Rename-Item` dans la copie : dossier projet → `…_Urgence\`, puis 5 fichiers → `003_Contrôleur_Phares_Aileron_Urgence.kicad_pro/.kicad_sch/.kicad_pcb/.kicad_prl/.kicad_dru`. Leur contenu n'a pas changé (SHA identiques aux anciens). `Relais.kicad_sch`, `fp-lib-table`, `sym-lib-table`, `lib_*`, `.dsn`, `_drc_violations.json` et `ERC.rpt` n'ont pas été touchés.

### Contrôles AVANT tout enregistrement (FAITS, `avant_enregistrement\`)
- `netcompare.py` : **0 différence** (73 / 73 / 252 / 86).
- `kicad-cli sch export netlist` : 73 composants, **0 référence « ? »**, 0 doublon.
- `drc_copie.py` projet : canari OUI 68/68 ; 12 avertissements (11 `silk_over_copper` + C7), 0 erreur, 0 non connecté, parité 0. `004_drc_compare.py` contre `verif_2\drc_projet` : 0 seulement A, 0 seulement B, 0 description changée. ERC : 11 = 11 (mêmes types et mêmes positions).
- `drc_copie.py --dru audit_JLC.kicad_dru` : canari OUI, 12 avertissements, 0 cuivre/perçage ; 0/0/0 contre `verif_2\drc_jlc`.
- pcbcheck : 20 violations ; `pcbcheck_derog.py` : 20/20 couvertes, code 0. `derogations.json` reste valable sans modification : il ne contient aucun chemin de projet, les uuid sont inchangés et la regex D-003-06 accepte le nouveau nom.
- Inventaire `compte_noms.py` (scratchpad, py_compile + pyflakes 0) :
  - `.kicad_pro` : 5 × l'ancien nom (l. 495, 665, 784, 785, 795) ;
  - `.kicad_prl` : 1 × l'ancien nom (l. 66) ;
  - `.kicad_dru` : 0 (le commentaire d'origine a été remplacé par `003_FINAL`) ;
  - PCB : 39 `sheetfile`, 7 `sheetname` sur l'ancien nom, et les 2 textes déjà au nouveau nom ;
  - racine : 61 `(project "003_Contrôleur_Phares_Aileron"`, Relais : 68.

### MCP (FAITS)
- Sauvegarde de série : `PROJET\_sauvegarde_2026-12-16_avant_renommage_mcp\`, 301 fichiers / 4 588 160 o des deux côtés (sans `*-backups`, `.mcp-backups`, `snapshots`, `_sauvegarde*`).
- `search_tools` avec « rename » (seulement `rename_symbol`, qui renomme un symbole de bibliothèque), « instance » (même liste), « project » (`create/open/close/save_project`, `snapshot_project`, `get_project_info`), « sheet » et « save » (`save_project`, `save_as`, `save_board`). Schémas lus : `save_as`, `save_board`, `set_sheet_property` (les propriétés intégrées sont refusées), `get_sheet_properties`, `repair_flat_symbols`, `replace_instance_lib_ids` (lib_id seulement). **Aucun outil ne réécrit les instances `(project …)`.**
- `open_project(<PROJET>\003_Contrôleur_Phares_Aileron_Urgence.kicad_pro)` : OK. Ensuite `get_backend_state` donne le bon chemin, `dirty: false`, et aucun fichier n'a été écrit.
- `sync_schematic_to_board(dryRun=true)` : « 0 footprints added … 0 footprints updated », 239 pastilles assignées, 13 sans net (connues).
- `sync_schematic_to_board(dryRun=false)` : même résultat (0 changement). **Fichiers écrits** :
  - PCB `690E6838…` → `B8BC585E…66EA`, même taille. `diff_pcb.py` : +0 −0 ~0. `004_verif3_blocs.py` : 977 = 977 blocs, multiensemble identique (0 / 0) ; seul l'ordre de 210 blocs `zone` change. Les 39 `sheetfile` gardent l'ancien nom.
  - `.kicad_pro` `31788F1F…` → `5E830378…181C` (19 999 o, LF). `004_fin_pro_diff.py` : **exactement 3 clés**, `meta.filename`, `schematic.top_level_sheets[0].filename` et `.name`, passées au nouveau nom. Board Setup intact : `pro_board_setup.py --essai` répond « Rien a changer ».
  - `.kicad_sch`, Relais, `.kicad_prl`, `.kicad_dru` : SHA inchangés. `diff_sch` 0/0/0 pour les 2 feuilles.
- `is_dirty` : false ; `close_project(save=false)` ; `get_backend_state` : aucune carte chargée.

### Contrôle final (FAITS, `apres_sync\`, fichiers du nouveau projet)
- netcompare **0** ; DRC 12 avertissements, 0 erreur, 0 non connecté, parité 0, **0/0/0 contre V2** ; ERC 11 ; pcbcheck 20 violations ; pcbcheck_derog code 0 (6/6) ; **139 trous** (68 + 61 + 10) ; contour 104,3 × 82,0 mm, fermé, {line 4, arc 4}.
- **Archivage** : `Move-Item` de l'ancienne carte vers `CE\_archives\2026-12-16\003_Contrôleur_Phares_Aileron\`. Avant le déplacement : 0 `.lck`. Les comptes sont les mêmes avant et après : 2 527 fichiers / 131 143 748 o. L'ancien chemin n'existe plus.
- **SHA-256 fin** (`renommage\fin\sha256_fin.txt`) :
  - pcb `B8BC585E54CB4272EA6EB0D31F68F1AE78E0FCC64E8D19AA9243405F81A366EA` (1 581 537 o) ;
  - pro `5E83037889CF168651C0AE4A10896C8883F69B62F5511E34227E6DED9040181C` (19 999 o) ;
  - sch `60836D4E…4997` (inchangé) ; Relais `2E72575F…8D8B` ; dru `2386A195…36FB` ; prl `F1DBC532…3B99` ; fp-lib-table `E40572EE…6C78` ; sym-lib-table `193D2396…6215`.

### Restent À FAIRE À LA MAIN (aucun outil MCP, aucune exception)
1. **Eeschema** : ouvrir `PROJET\003_Contrôleur_Phares_Aileron_Urgence.kicad_pro`, **ne pas annoter**, puis Fichier → Enregistrer. Les 129 blocs `(project …)` (61 + 68) doivent passer au nouveau nom. Profiter de la même session pour la note « F1 : 250 mA ».
2. **Pcbnew** : Outils → Mettre à jour le PCB depuis le schéma (F8), pour les 39 `sheetfile` et les 7 `sheetname`. HYPOTHÈSE : 0 autre changement, puisque la sync MCP en trouve 0. Ensuite enregistrer et fermer KiCad.
3. Contrôles à refaire : `diff_sch.py` (1 seul nom de projet, 129 blocs), netcompare, `drc_copie.py` (projet + JLC), `pcbcheck_derog.py`, `pro_board_setup.py --essai`. Si le PCB change : exception (b), puis refaire la fabrication.

### HYPOTHÈSES
- H1 : à l'ouverture et à l'enregistrement, KiCad réécrit `sheets[0][1]` du `.kicad_pro` et `meta.filename` du `.kicad_prl`. NON VÉRIFIÉ, car kicad-cli n'écrit pas ces fichiers. Ces deux clés n'ont aucun effet sur la netlist, le DRC ou les Gerbers (FAIT : contrôles identiques).
- H2 : `specctra_dsn` désigne l'export `.dsn` du 03.12, obsolète et gardé sous l'ancien nom. Il ne sert qu'à l'export Specctra et n'est pas à corriger.
- H3 : kicad-cli retrouve le schéma par le nom du projet ou par `top_level_sheets`. FAIT : parité 0 avant et après la mise à jour de `top_level_sheets`.

### RECOMMANDATIONS
- Fabrication (A08 BOM, A09 Gerber + implantation) à faire maintenant depuis PROJET, PCB `B8BC585E…66EA` (même contenu que `690E6838…`). Si les points à la main 1 et 2 sont faits avant, il faut la faire depuis le nouveau SHA.
- Les scripts et les rapports à venir doivent utiliser les nouveaux chemins. Les anciens chemins cités plus haut dans ce fichier, et dans `verification_1/2.md`, désignent maintenant l'archive.

## Étape 5 — FABRICATION (agent fabrication, sans MCP, 16.12.2026, 21:39–21:47)

Aucun outil `mcp__kicad__*` ; schéma, PCB et `.kicad_pro` non modifiés. Travail : `COORD\003\fabrication_2026-12-16\`. Options kicad-cli lues dans `--help` (10.0.8) : `pcb export gerbers`, `drill`, `pdf`, `pos`, `sch export bom` ; `pygerber render raster --help` (2.4.3).

### FAITS (avec source)
- **Départ** : PCB SHA-256 `B8BC585E54CB4272EA6EB0D31F68F1AE78E0FCC64E8D19AA9243405F81A366EA` (1 581 537 o) = vérification n° 9 ; 0 `.lck`. **Fin** : 11/11 SHA du dossier projet identiques au départ (`sha256_projet_debut.txt` ↔ `sha256_projet_fin.txt`, 0 différence), 0 `.lck`.
- **Rien à archiver** : `Documents\Gerber_JLC\`, `Documents\Implantation\` et `Documents\BOM\` n'existaient pas (Test-Path False) ; `Documents\Gerber_Eurocircuits\` (10.12) laissé en place, signalé PÉRIMÉ dans le LISEZMOI.
- **Exports** depuis `copie_ascii\003_Controleur_Phares_Aileron_Urgence.*` (même SHA, relu après les exports : inchangé). Commandes exactes : `LISEZMOI.txt` § 5.
- **A09 Gerber** : 7 Gerbers X2 (F.Cu 482 TO.N, B.Cu 133 TO.N), 4.6 mm, Protel, masque soustrait ; PTH.drl 129 + NPTH.drl 10 (Excellon, mm, décimal, absolu, oblongs « alternate » : 0 oblong). `004_fab_gerber_controle.py` : 0 échec (contour 104,3 × 82,0 = pcbcheck ; 139 = 68 + 61 + 10 ; dates 21:39:53–54 > PCB 21:26:51). `004_fab2_contour_arcs.py` : 8 éléments, droites 94,3 / 72,0 / 94,3 / 72,0, 4 arcs 90° R 5,000 ; centres (105 ; 147) et (199,3 ; 147) = trous M3 (écart 0,000) ; (105 ; 75) et (199,3 ; 75) pour des trous en y 76 (écart 1,000) ; trou → bord 3,40 mm. Masques : aucune ouverture Ø 0,7 / Ø 1,0 (68 vias couverts).
- **Zip** `003_Controleur_Phares_Aileron_Urgence_Gerber_JLC_2026-12-16.zip` : 9 fichiers ASCII, 282 308 o, SHA-256 `FBC49638D77C6D4F69480F7562A8C1199EF8CDC92087828D132B1A2133DB91B0` ; `004_fab2_zip_controle.py` : 9/9 identiques, testzip OK.
- **PNG** (`controle\png\`) : 7 rendus pygerber 2.4.3 (`venv_gerber`, déjà installé) + 1 perçage ; les 8 regardés (descriptions : `LISEZMOI.txt` § 6).
- **Implantation** : `003_Controleur_Phares_Aileron_Urgence_Implantation_face_avant.pdf` (5 pages A4 paysage : réf. 2:1, valeurs 2:1, 3 détails 4:1 avec table ; contour retrouvé dans le PDF 104,30 × 82,00 mm) ; liste de montage `.xlsx` / `.pdf` (73 réf., 24 polarisées, net de la pastille 1). 7 pages rendues en PNG (`rendus\`) et regardées : lisibles ; sur la page des valeurs (2:1), valeurs de bibliothèque superposées dans la rangée des relais (G6S-2F / ENTRÉE / SORTIE, 1N4148W / FDN337N) et autour de U3 → couvertes par les pages 3–5 et la liste. Relecture openpyxl de la liste : 73 réf., seul « en trop » = JP2 (exclu de la BOM par le schéma, présent sur le PCB).
- **Polarités** contrôlées sur le net de la pastille 1 : C6 + = VDD, C8 + = BUS_12V_F, D2 (TVS) K = BUS_12V_F, D3/D5–D8 K = VDD (roue libre), D1 K = GND, U5 broche 1 = BUS_12V_F, U1 broche 1 = VDD, U2 broche 1 = RX1 (RO), U3 broche 1 = RX1, Q broche 1 = CMD_*.
- **A08 BOM** : `bom_xlsx.py` (schéma renommé `60836D4E…4997`) ; `bom_fournisseurs.json` sauvegardé (`fabrication_2026-12-16\bom_fournisseurs_avant_fabrication.json`, `96225929…2CD4`) puis 2 clés changées (`nom`, `etat`). 72 réf., 31 lignes + 2 accessoires ; statuts 24 À CHOISIR, 8 NON VÉRIFIÉ (1332113, 1354599, 2076221, 2518832, 2848984, 3515970, 7277733, 9695915), 1 SANS ACHAT (U4) ; 0 stock école ; prix connus 41,34 CHF. Relecture indépendante (`004_fab2_relecture_xlsx.py` contre une BOM kicad-cli refaite sur la copie ASCII) : 72 = 72, 0 manquante, 0 en trop, somme des Qte 72. Aucun essai Farnell.
- Scripts nouveaux (py_compile 0, pyflakes 0, exécutés code 0) : `scripts\003_fab_liste_montage.py`, `scripts\003_fab_implantation_pdf.py`.

### HYPOTHÈSES
- H1 : `--check-zones` ne change pas les remplissages (vérification n° 9 : régénération sur copie = multiensemble identique).
- H2 : relais G6S-2F : orientation imposée par la pastille 1, polarité de bobine NON VÉRIFIÉE (fiche Omron non relue).

### RECOMMANDATIONS
- Commande JLC : zip `FBC49638…91B0`, options du `LISEZMOI.txt` § 7 (Single PCB, 5 pièces, HASL, vert/blanc, Tented). 104,3 mm > 102 mm : pas de tarif spécial petite carte.
- Si les points « à la main » (V9-01 à V9-03) changent le PCB, refaire ce dossier (commandes `LISEZMOI.txt` § 5, scripts ci-dessus).

## Routage V2 (exigences du 16.12 22:55) — exécution MCP du plan approuvé (17.12.2026, 09:33–09:44)

Plan exécuté : `COORD\003\routage_v2\PLAN_MCP_V2.json` (tour 5, 109 appels, variante DB1 « un_via »), synthèse `PLAN_ROUTAGE_V2.md`. Travail et mesures : `COORD\003\routage_v2\execution\` (`depart\`, `L1\` à `L8\`, `finition\`, `final\`, `images\`) et `COORD\003\routage_v2\gouttes\` (copie, contrôles de la copie). Jeton : `COORD\JETON_MCP.txt` « 003 / ROUTAGE V2 » pris à 09:34.

### Contrôles de départ (FAITS)
- 0 `.lck` dans le 003. (Il y en a dans `005_Contrôleur_LEDS`, `006_RS485_BDT` et `999_Commande_JLC` : hors de cette carte, non touchés.)
- SHA-256 de départ = ceux du plan : PCB `B8BC585E54CB4272EA6EB0D31F68F1AE78E0FCC64E8D19AA9243405F81A366EA`, schéma racine `60836D4E…4997`, `Relais.kicad_sch` `2E72575F…6D8B`, `.kicad_pro` `5E830378…181C`, `.kicad_dru` `2386A195…36FB`. Le plan s'applique donc tel quel, sans adaptation.
- Sauvegarde de série : `<projet>\_sauvegarde_2026-12-16_avant_routage_v2\`, faite par `scripts\002_sauvegarde_serie.ps1`. 29 fichiers et 2 262 024 octets, 0 SHA différent (conforme).
- Mesures de départ (`execution\depart\`) :
  - `angles_pistes` : 444 segments ; 15 hors 45° (26,5 mm) ; 1 coude aigu ; 8 coudes hors 45° ; 5 segments < 0,3 mm.
  - `drc_copie` (règles du projet) : canari 68/68, 0 erreur, 12 avertissements, 0 non connecté, parité 0. ERC : 0 erreur, 11 avertissements.
  - netcompare : 0 (73 / 73 / 252 / 86).
- **Backend du MCP : `ipc`** (pas `swig` comme lors de la sonde). Nathanaël avait KiCad ouvert sur **`006_RS485_BDT`, avec des modifications non enregistrées** (titre « *006_RS485_BDT »).
  - Lu dans le code du serveur (`KiCAD-MCP-Server-stable\python\kicad_interface.py`, `_pin_session_backend`, l. 1007-1031) : la session n'est attachée à IPC que si le KiCad ouvert contient **la même carte**. Sinon elle est attachée à SWIG.
  - `open_project` a rendu `sessionBackend: "swig"`. Les 105 mutations ont ensuite toutes rendu `_backend: swig`. Le 006 de Nathanaël n'a jamais été touché.
  - SHA du PCB et du `.kicad_pro` après `open_project` : inchangés.

### Exécution (FAITS ; un contrôle après chaque lot, `execution\Lx\`)

| Lot | Appels | Résultat | Après le lot : hors 45° / coudes aigus / coudes hors 45° | DRC contre le départ |
|---|---|---|---|---|
| L1 GND rangée Q (C01–C04) | 16 | 4 vias GND 0,7/0,3 en (132,75 / 145,25 / 176,75 / 188,25 ; 118,5625), 4 segments F horizontaux de 1,1 mm | 11 / 1 / 8 | 0 nouveau, 0 disparu |
| L2 GND U3.29, DB0, TX1, DIR (C05–C08) | 19 | 2 vias (GND (130,2 ; 99,5), TX1 (137,2 ; 87,6)), 8 segments | 7 / 1 / 4 | 0 / 0 |
| L3 DB1 (C09) | 10 | 5 segments et 2 vias retirés ; via DB1 (121,1 ; 89,2) ; B (112 ; 89,2) → (121,1 ; 89,2) ; F à 45° → (123,1 ; 91,2) ; **67 vias** | 5 / 0 / 3 | 0 / 0 |
| L4 CMD_REL_URGENCE (C10, C11) | 12 | via (128,575 ; 95,925), 5 segments, palier B retiré | 2 / 0 / 1 | 0 / 0 |
| L5 RX1 + TP7 | 9 | via RX1 (137,2 ; 85,6), 2 segments ; TP7 → (144,8 ; 94,0) à 0°, liaison F PCB_ADC de 2,395 mm | **0 / 0 / 0** | +2 avertissements de sérigraphie (TP7/D1, R8/TP7), prévus et levés par L8 |
| L6 titres des borniers | 12 | 6 « ENTRÉE/SORTIE » retirés ; 6 titres 1,2/0,2 posés (ALIM PHARES, → PHARES, POT. AILERON, CARTE AILERON, BOUCLE URGENCE, ALIM 5V EXT.) | 0 / 0 / 0 | +6 `silk_overlap` titre/référence (J2–J7), levés par L8 |
| L7 libellés des bornes | 14 | 14 libellés y 139,95 → 140,15 ; J6 IN/OUT → **BP/BP**, J7 IN/OUT → **KART/KART** | 0 / 0 / 0 | (pas de DRC : textes seuls) |
| L8 références et textes | 13 | 11 `move_footprint_text` (J4, J5, J2, J3, J6, J7, D8, R15, U3, R8, D1) ; « <- ICSP » en (116,884 ; 93,0) ; « BUS RS-485 » en (156,5 ; 95,5) | 0 / 0 / 0 | **0 nouveau, 0 disparu** (12 = 12) |
| L9 fin de série | 4 | `refill_zones` (212 zones) ; `save_board` sans argument ; `is_dirty` : dirty false, diskChangedExternally false ; `close_project(save=false)` ; `get_backend_state` : aucune carte chargée | — | — |

- **109 appels sur 109**, tous `success: true`.
- Les **9 `add_via` ont rendu 0,7/0,3** : aucun `modify_trace(width=0.7)` n'a été nécessaire (0 sur les 9 prévus au plus).
- Le schéma n'est pas touché (pas de `sync_schematic_to_board`) : `60836D4E…` et `2E72575F…` sont inchangés.
- **Résultat = simulation**, vérifié par `scripts\003_rv5_compare_sim.py` (nouveau). Ce script compare la géométrie sans tenir compte des uuid.
  - Après L8, projet contre `simulation\tour_5\pcb_apres_mcp.kicad_pcb` : segments 442 = 442, vias 67 = 67, gr_text 31 = 31, empreintes 73 = 73 ; **0 écart**.
  - Diff sauvegarde → projet : segment +22/−24, via +9/−10, gr_text +6/−6/~16, footprint ~12, soit +37/−40/~28. Ce sont **les chiffres de la simulation**.
- **Écarts résiduels avec la simulation** (`diff_pcb` par uuid, `gouttes\diff_sim_copie.txt`), sans effet géométrique :
  - 4 extrémités de segment à 1 nm près : le MCP convertit 129,2 mm en 129 199 999 nm par troncature, ce qui donne 129,199999 et 130,199999. Le format existe déjà dans le PCB d'origine. Connectivité : 0 non connecté.
  - 8 zones de goutte renumérotées : mêmes nets, priorités permutées.
  - 1 polygone de goutte décalé de 1 nm.
- Hypothèses du plan vérifiées :
  - **H1** : `add_board_text` pose un `PCB_TEXT` centré, sans `justify`. Lu dans `commands\board\outline.py` et constaté au rendu.
  - **H3** : la flèche « → » (U+2192) est bien écrite en UTF-8 dans le `.kicad_pcb`.

### Finition (FAITS)
- **Board Setup** : `.kicad_pro` **non réécrit** par le MCP cette fois (`5E830378…181C` = sauvegarde de série). `pro_board_setup.py --essai` : « Rien a changer » ; les cibles 0,381 / 0,35 / 0,50 / 1,0 / 0,15 / 0,15 / trait 0,15 sont toutes en place. Aucune écriture.
- **Gouttes et remplissage (exception b)** :
  - copie du projet dans `COORD\003\routage_v2\gouttes\copie\`, sans `_sauvegarde*`, `.mcp-backups` ni `.history` ;
  - `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` **sur la copie** : code 0, 12 violations, 0 non connecté, 0 parité.
- `diff_pcb` projet → copie : **seulement `zone_goutte`**. 210 → 208, +112/−114/~50 : 50 contours, dont 1 changement de type, et aucune autre classe d'objet.
- Contrôles complets sur la copie (`gouttes\controles_copie\`) : identiques au contrôle final ci-dessous.
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_gouttes_v2\` : 29 fichiers, 2 260 323 octets, 0 SHA différent. Puis `Copy-Item` du `.kicad_pcb` vérifié (`7FE987A7…D651`) vers le projet. **Jamais de `--save-board` sur le projet.**

### Contrôle final sur les fichiers du projet (FAITS, `execution\final\`, `scripts\003_rv5_controles_complets.ps1`)

| Contrôle | Avant (PCB `B8BC585E`) | Après (PCB `7FE987A7`) |
|---|---|---|
| Segments / vias | 444 / 68 | **442 / 67** |
| Segments hors 45° | 15 (26,5 mm : GND 5, CMD_REL_URGENCE 3, DB1 2, RX1 2, TX1, DB0, DIR) | **0** |
| Coudes aigus | 1 | **0** |
| Coudes hors 45° | 8 | **0** |
| Segments < 0,3 mm | 5 | 5 (VDD d'origine, non touchés) |
| Segments neufs < 0,5 mm | — | 0 (le plus court : 0,566 mm, TX1) |
| DRC, règles du projet (canari) | 68/68 ; 0 erreur ; 12 avertissements ; 0 non connecté ; parité 0 | 67/67 ; **0 erreur ; 12 avertissements ; 0 non connecté ; parité 0** |
| `004_drc_compare` départ → final | — | 0 nouveau, 0 disparu, 0 description changée |
| DRC avec / sans `--refill-zones` | — | **identiques** (12 = 12, 0/0/0) |
| audit_JLC | 0 cuivre/perçage | **0 cuivre/perçage**, 0 non connecté |
| ERC | 0 erreur, 11 avertissements | **0 erreur, 11 avertissements** (9 `lib_symbol_mismatch`, 1 `missing_unit`, 1 `multiple_net_names`), inchangés |
| netcompare | 0 | **0** (73 / 73 / 252 / 86) |
| pcbcheck + derog | 20 couvertes, 0 non couverte | **20 couvertes, 0 non couverte**, code 0 (D-003-01 à 06 : 1/1/1/6/4/9) |
| `003_rel1_textes` | — | vis 0, vias 0 ; 2 « collés » et 4 « pastilles » = faux positifs `${VALUE}` déjà relevés au plan (TP4/R5, TP7/BUS 1,18 mm au rendu) |

- Les 12 avertissements DRC sont justifiés : 11 `silk_over_copper` de bibliothèque (F1 ×4, F2 ×4, D2, logo U4 ×2 ; règle U08, Q2) et 1 `lib_footprint_mismatch` (C7, à la main, facultatif).
- **Détours** (`003_rv3_ratios`, 13 chaînes) : DB0 1,505 (justifié au plan : accès à U3.17 par l'intérieur du TQFP, topologie d'origine à 1,445), DIR 1,156, CMD (U3.27) 1,136, TX1 1,101. Les 9 autres chaînes sont à 1,000. Une seule chaîne dépasse 1,3, c'est DB0. `003_rel2_analyse` : 1 via aller-retour (DB0 `e77838a2`, le même que dans le plan).
- **Rendus regardés** (`execution\images\`, sans remplissage, PCB relu inchangé) :
  - `u3_db1_cmd.png` : DB1 est droit en B puis à 45° en F, parallèle à /MCLR ; CMD fait deux diagonales sans palier.
  - `borniers_g.png`, `borniers_d.png` : chaque titre est au-dessus de ses libellés, hors du corps du bornier, et les références sont dans le corps.
  - `tp7_bus.png`, `rangee_q.png`.
  - Remarque : sur J7, « KART KART » ne laisse qu'environ 0,44 mm entre les deux mots (boîtes rendues par `update_graphic` : 181,07 → 181,51). C'est lisible mais serré ; c'est la position du plan approuvé.

### Chaînes reprises (liste nominative ; uuid retirés → objets neufs)
- **C01–C04, GND Q5.2 / Q2.2 / Q6.2 / Q7.2** : vias 2b6cf912, 6addc7ed, 8fe205ae, 360302ea et segments e253b15d, cba162b2, becbcb3f, e7784472 → vias cad6ca80, f213dca9, 5bc4d47a, 2a57d968 (y 118,5625), segments 826b4a6a, e36ad548, ba99981f, 963ecd31.
- **C05, GND U3.29** : a048cfbe et 45cae505 → via 235ffcfb (130,2 ; 99,5), segment 0601714c à 45°.
- **C06, DB0** : fdb618e7 et 48bc6f42 → 36b91396 (droite) et 76e4e162 (45°). Vias 777d9224 et e77838a2 gardés.
- **C07, TX1** : 3efa3c88, 1d07675a et e8dec4a9 → via 0fcde878 (137,2 ; 87,6), segments e0a2fee6, fb49f259 et 9c3f031a.
- **C08, DIR** : 84348b23 et a645adf5 → 75c75f63 (vertical) et c7cae78f (45°). Via 282c1850 gardé.
- **C09, DB1** : 2ab5d0ad, 0a0f7ae2, b70b1808, ef42b6f1, 33ebfab8 et les vias 22a0a3c5 et 23baa32d → via 994a2a7e (121,1 ; 89,2), segments 2aa73a85 (B, 9,1 mm) et 011d0c14 (F, 45°). b5bed25d gardé.
- **C10, CMD_REL_URGENCE vers U3.27** : ebb81a72, le via eb238ffd, 869b8edb et 16f21102 → via 715f12fe (128,575 ; 95,925), segments 8ca865e1, 577f46ee et a4887cdb. Le coude à 90° au via est justifié au plan (D3).
- **C11, CMD_REL_URGENCE** : 11426ff1 et 6c8b6d55 → 0b5e5b04 et 75d890df. Via 1d07f7b4 gardé.
- **C12, RX1** : cbe6a119, 1c72f9f2 et e5dd7773 → via 20139a57 (137,2 ; 85,6), segments 753d96d3 (F) et eef3b332 (B).
- **TP7 (PCB_ADC)** : liaison B ff087482 de 6,1 mm retirée ; TP7 déplacé en (144,8 ; 94,0) ; liaison F 0d7ab96b de 2,395 mm, en T sur b72c79c5.

### Borniers (sérigraphie posée ; fonctions selon le plan approuvé et la réponse de Nathanaël du 17.12 08:50)

| Bornier | Titre | Libellés des bornes | À brancher |
|---|---|---|---|
| J4 (V_IN, GND_IN) | ALIM PHARES | + / − | l'alimentation des phares |
| J5 (V_OUT, GND_OUT) | → PHARES | + / − | les phares (LED) |
| J2 (GND, CMD_MES, Net-(J2-Pin_3)) | POT. AILERON | GND / MES / 5V | le potentiomètre manuel de l'aileron |
| J3 (GND, CTRL_MES, Net-(J2-Pin_3)) | CARTE AILERON | GND / MES / 5V | l'entrée potentiomètre de la carte de l'aileron |
| J6 (IN_IN, OUT_IN) | BOUCLE URGENCE (titre commun) | BP / BP | les 2 fils du bouton d'arrêt d'urgence |
| J7 (IN_OUT, OUT_OUT) | BOUCLE URGENCE (titre commun) | KART / KART | les 2 fils du faisceau du kart qui allaient au bouton |
| J10 (GND, F1 → LOC_5V) | ALIM 5V EXT. | 0V / +5V (inchangés) | le 5 V local du kart |

Les titres font 1,2/0,2, les libellés 1,2/0,18, et les références J restent dans le corps du bornier, en (x ; 142,6).

### Points de test
- TP7 a été **déplacé, pas retiré** : liaison de 6,1 mm en B → 2,395 mm en F.
- Aucun TP n'a été retiré : le schéma est inchangé, et les 7 TP sont présents (netcompare 0).

### Sérigraphie
- Les 6 anciens titres « ENTRÉE/SORTIE » 1,0/0,15 (justify left) sont remplacés par 6 titres de fonction.
- Les 14 libellés descendent de 0,2 mm, et les 4 libellés de J6/J7 sont renommés.
- 11 références sont déplacées. « <- ICSP » est décalé (il n'est plus collé à « U3 »). « BUS RS-485 » est décalé de +1,0 mm.
- DRC : 0 `silk_overlap`, 0 nouveau `silk_over_copper`.

### SHA-256 de fin (FAITS)
- `.kicad_pcb` : `7FE987A7D1B27EEB2051D504FAD041F50DD8643FEA800EC5BAEA30D867FAD651` (1 576 084 o, CRLF).
- `.kicad_sch` : `60836D4EB1E0D5C37BF2D3C7DD347E238DFA8D0C7FC24A48AEF4CCB924264997`, inchangé.
- `Relais.kicad_sch` : `2E72575F674B555CEF41FD0936F0203BC94260B9376B516F4BA08D999D046D8B`, inchangé.
- `.kicad_pro` : `5E83037889CF168651C0AE4A10896C8883F69B62F5511E34227E6DED9040181C`, inchangé.
- `.kicad_dru` : `2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB`, inchangé.
- 0 `.lck`. `.mcp-backups` : 1 → 20 fichiers (sauvegardes automatiques du MCP, rien supprimé).
- `derogations.json` **non modifié** : aucune dérogation ne change. D-003-04 reste à 6/6 et D-003-05 à 4/4.

### HYPOTHÈSES
- H1 : les 9 vias neufs sont `(free yes)` et n'ont pas de bloc `teardrops` (FAIT relevé dans le fichier). On suppose, comme pour les 14 vias libres du 16.12 (V1-04), que la régénération kicad-cli ne leur donnera pas de goutte. Les 208 gouttes restantes ont été régénérées par KiCad.
- H2 : l'écart de 1 nm aux extrémités (troncature du MCP) n'a aucun effet de fabrication, puisque la résolution Gerber est de 1 µm (format 4.6).

### RECOMMANDATIONS
- Les sorties de fabrication du 16.12 (Gerber `FBC49638…91B0`, implantation) sont **périmées** : elles ont été faites sur le PCB `B8BC585E`. Il faut les régénérer depuis `7FE987A7`, avec les commandes de `fabrication_2026-12-16\LISEZMOI.txt` § 5 (étape « sorties » du workflow).
- Questions pour Nathanaël (reprises du plan) :
  - **Q1** : le « 5V » de J2/J3 est sur le net isolé Net-(J2-Pin_3).
  - **Q2bis** : « BP » est-il clair ? Sinon « BTN ».
  - **Sécurité du mode RC** : en mode RC, le bouton n'est plus dans la boucle.
  - Faut-il espacer « KART KART » ?

## Routage V2 — REPRISE n° 2 (écarts de `verification_routage_v2_1.md`) — exécution MCP (17.12.2026)

Jeton : `COORD\JETON_MCP.txt` « 003 / ROUTAGE V2 REPRISE 2 ». Travail et mesures : `COORD\003\routage_v2\reprise_2\` (`avant\`, `apres\`, `gouttes\`, `gouttes2\`, `zooms\`). Sauvegardes de série : `<projet>\_sauvegarde_2026-12-16_avant_reprise_v2_2\` (PCB `7FE987A7…D651`, 29 fichiers, 0 SHA différent) et `…_avant_reprise_v2_2b\` (PCB `0629DAFB…`, état intermédiaire avec EXT/BUS à x = 151,8).

### Corrections (FAITS, 4 mutations MCP + 2 `update_graphic` de réglage ; backend `swig`, `open_project` -> `sessionBackend: swig`)
- **D1 (bloquant) corrigé** : `move_footprint_text` référence Q6 -> (176,37 ; 120,10) (avant 119,70). Décalage relatif écrit 0 -> 0,4 mm. Mesure (`scratchpad\cand_text.py`, boîte approchée 1,0 × 1,6) : écart texte/cuivre du via GND 5bc4d47a 0,388 mm (avant -0,012 mm, contact) ; écart à la pastille D7.2 0,62 mm. Zoom `reprise_2\zooms\z01_Q6_via.png` regardé : le « 6 » est à environ 0,3 mm sous le rond du via.
- **D2 corrigé** : `add_board_text` « EXT » en (151,3 ; 99,6) et « BUS » en (151,3 ; 104,68), F.SilkS, 1,0/0,15, à gauche de JP1.1 (rect, LOC_5V = 5 V externe) et JP1.3 (BUS_5V = bus RS-485). Netlist : JP1.1 = LOC_5V, JP1.2 = VDD, JP1.3 = BUS_5V. Donc jumper 1-2 = EXT, 2-3 = BUS. Texte posé d'abord en x = 151,8 : le DRC a levé 2 `silk_overlap` (EXT 0,000 mm et BUS 0,144 mm contre le trait gauche x = 152,96 de la sérigraphie de JP1, exigence 0,15) ; corrigé par 2 `update_graphic` en x = 151,3 (marge >= 0,5 mm). Zoom `z02_JP1.png` regardé : EXT en face de la pastille carrée, BUS en face de la 3e, hors pastille, hors trait de JP1. « BUS RS-485 » (156,5 ; 95,5) n'a pas été déplacé.
- **N2 appliqué** : `update_graphic` « ALIM PHARES » (86f12793) x 113,0 -> 114,28 (centre de J4). Zoom `z03_ALIM_PHARES.png` : environ 1,9 mm entre « PHARES » et « → », rien sur pastille.
- **N1 NON appliqué** (facultatif, le libellé « CARTE AILERON » n'est pas faux ; « → CARTE AILERON » ferait 15,5 mm pour 15,4 mm de bornier).
- Fin de série : `save_board` sans argument, `is_dirty` false / diskChangedExternally false, `close_project(save=false)`. Aucun `refill_zones` (textes seuls).
- `diff_pcb` sauvegarde avant -> projet (état final) : texte +2 (EXT, BUS), texte ~1 (ALIM PHARES), empreinte ~1 (Q6 `property[Reference]/at`) et rien d'autre.

### Finition (FAITS)
- **Board Setup** : `pro_board_setup.py --essai` : « Rien a changer : toutes les valeurs sont deja aux cibles ». `.kicad_pro` non réécrit (identique à la sauvegarde).
- **Gouttes / remplissage (exception b)** : `kicad-cli pcb drc … --refill-zones --save-board` sur copies (`gouttes\copie`, `gouttes2\copie`, sans `_sauvegarde*` ni `.mcp-backups`). 1re copie (EXT/BUS à 151,8) : 14 violations dont les 2 `silk_overlap` ci-dessus. 2e copie (état final) : 12 violations, 0 non connecté, 0 parité ; `diff_pcb` projet -> copie : 0 ajout, 0 retrait, 0 modifié (seul l'ordre des zones diffère, SHA `DBD57BC8…`). Les gouttes étaient déjà à jour : **pas de Copy-Item**, le projet garde le fichier écrit par le MCP.

### Contrôle final sur les fichiers du projet (FAITS, `reprise_2\apres\`, `003_rv5_controles_complets.ps1`)
| Contrôle | Avant (`7FE987A7`) | Après (`380E69E9`) |
|---|---|---|
| Segments / hors 45° / coudes aigus / coudes hors 45° | 442 / 0 / 0 / 0 | 442 / 0 / 0 / 0 |
| DRC règles du projet (canari 67/67) | 12 avert., 0 erreur, 0 non connecté, parité 0 | **identique** (12 ; 0 ; 0 ; 0), 0 nouveau, 0 disparu |
| audit_JLC | 12 avert., 0 cuivre/perçage | identique |
| DRC sans `--refill-zones` | identique à avec | **identique** |
| ERC | 0 erreur, 11 avert. | identique |
| netcompare | 0 (73/73/252/86) | 0 (73/73/252/86) |
| pcbcheck + derog | 20 couvertes, 0 non couverte | 20 couvertes, 0 non couverte, code 0 |
| `003_rel1_textes` | vis 0, vias 0 | vis 0, vias 0 (2 « collés » et 4 « pastilles » = faux positifs `${VALUE}` déjà relevés) |
| Détours | DB0 1,505 (justifié), autres <= 1,156 | identique |

### SHA-256 de fin (FAITS)
- `.kicad_pcb` : `380E69E9AEA134C5A747BA4325636DB65FDE9BA0041160B8A7E3E73A9A60732C` (1 576 457 o, CRLF). Les 10 autres fichiers du projet (sch, Relais.sch, pro, dru, prl, tables, dsn, json, rpt) sont identiques octet par octet à la sauvegarde. 0 `.lck`.
- Remplace `7FE987A7…D651` dans les sections ci-dessus (SHA de fin du routage V2).

### HYPOTHÈSES
- Les boîtes de texte de `cand_text.py` sont approchées (0,8 × hauteur par caractère) ; l'écart réel au via est confirmé par le zoom et par 0 nouvel avertissement DRC. Les distances réelles de KiCad (marge de sérigraphie 0,15) sont celles du DRC.

### RECOMMANDATIONS / restes pour Nathanaël
- Les sorties de fabrication du 16.12 restent **périmées** (faites sur `B8BC585E`) : à régénérer depuis `380E69E9` si l'on veut des fichiers de fabrication.
- Questions toujours ouvertes : Q1 (« 5V » de J2/J3 sur le net isolé), Q2bis (« BP » assez clair ?), « KART KART » serré (0,44 mm), « BUS RS-485 » doit-il rester au-dessus de JP1 (maintenant que EXT/BUS sont posés) ?
- Remarque facultative : refs R7 et R18 à 0,1-0,2 mm de vias d'origine (non déplacées).