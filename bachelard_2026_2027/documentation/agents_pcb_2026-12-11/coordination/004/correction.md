# Correction carte 004 — 004_Contrôleur_Direction — 2026-12-16

Fichiers de travail : `COORD\004\correction_2026-12-16\<étape>\`. Sauvegarde générale (jamais modifiée) : `CE\_sauvegardes\2026-12-16_1631_avant_corrections\004_Contrôleur_Direction\…`.

## Tableau récapitulatif (mis à jour à chaque étape)

Tableau final (fin de l'étape FINITION, 16.12.2026 18:27 ; remplace celui de S3). Mesures de référence : départ = sauvegarde générale (`CE\_sauvegardes\2026-12-16_1631_avant_corrections\…`), fin = `finition\fin\`. PCB final SHA-256 `831FB3DC…6582`. **Mise à jour ARRONDIS (16.12, 20:45)** : PCB `664503B6…E3D7` (seul le contour Edge.Cuts et les remplissages changent, ligne « ARR » ci-dessous). **Mise à jour FINITION n° 2 (16.12, 20:53–20:58)** : PCB inchangé `664503B6…E3D7` (gouttes et remplissage régénérés sur copie : contenu identique) ; `.kicad_pro` `F9F60A16…F30B` (`min_track_width` 0,2 → 0,381) ; lignes « FIN2 » ci-dessous. **Mise à jour FABRICATION n° 2 (16.12, 21:06–21:25, sans MCP)** : Gerbers, perçage, zip, implantation et BOM refaits depuis le PCB `664503B6…E3D7` (V3-01) ; anciens fichiers déplacés dans `CE\_archives\2026-12-16\004_fabrication_avant_arrondis\` ; lignes A14, A15 et ARR ci-dessous.

| ID | Statut | Avant → après (mesure) | Étape |
|---|---|---|---|
| 004-A01 PWR_FLAG | CORRIGÉ | ERC 2 erreurs `power_pin_not_driven` → 0 erreur | S1 |
| 004-A02 marqueur NC de U3.5 | À FAIRE À LA MAIN (recherche refaite en FIN et FIN2 : aucun outil) | NC f563926a (105,41 ; 113,03) toujours là : 1 avertissement ERC `no_connect_connected` | S1, FIN |
| 004-A03 JP2 + TERM_B au schéma | CORRIGÉ (exclusion de BOM/simulation de JP2 : À FAIRE À LA MAIN, essai MCP côté PCB fait et annulé en FIN) | R5.1 sur B → R5.1 = JP2.1 = /TERM_B, JP2.2 = B (pcbcheck : JP2 {1: /TERM_B, 2: B}) | S1, FIN |
| V1-01 gouttes périmées | CORRIGÉ (exception b) ; 15 vias MCP sans goutte : À FAIRE À LA MAIN (V1-05) | 176 gouttes dont 36 sans ancrage et 53 dessinées pour Ø 0,6 → 156 dont 15 sans ancrage (= bruit de méthode) et 0 pour Ø 0,6 ; 31 vias agrandis sur place + R5.1/R5.2 regagnent une goutte | FIN |
| V1-02 légende JP1 / étiquette VDD de TP2 | CORRIGÉ | 1 `silk_overlap` + 1 `silk_over_copper` 0,1358 mm → 0 ; légende « 1/2 : 5V EXT / 2/3 : 5V BUS » → « EXT » au-dessus de JP1.1 + « BUS » au-dessus de JP1.3 | FIN |
| V1-03 chiffre trou–cuivre | CORRIGÉ (texte) | 0,465 mm annoncé → 0,3505 mm réel (NPTH RJ12 ↔ zones GND) ; DRC final avec `min_hole_clearance` 0,35 : 0 `hole_clearance` | FIN |
| V1-04 preuve des easter eggs | CORRIGÉ (texte) | précision ajoutée en S3 ; DRC final : 0 violation sur c4bc1f4f, 86bfed0d, c35bd8ec | FIN |
| V1-05 15 vias `(free yes)` sans bloc `teardrops` | À FAIRE À LA MAIN | 15 → 15 ; aucun outil MCP (recherche « free », « via », `modify_trace` = layer/net/width ; refaite en FIN2 : même résultat) ; après régénération : 0 goutte sur ces 15 vias | FIN, FIN2 |
| V1-06 Board Setup | CORRIGÉ (exception a, `pro_board_setup.py`) | 0,25 / 0,25 / 0,8 / 0,08 / 0 / 0,10 / 0,10 → 0,35 / 0,5 / 1,0 / 0,15 / 0,15 / 0,15 / 0,15 | FIN |
| Sérigraphie révélée par `min_silk_clearance` 0,15 | CORRIGÉ 13 / À FAIRE À LA MAIN 20 | 33 `silk_overlap` → 20 (tous entre traits de bibliothèque de LED voisines, 0,010 mm) | FIN |
| ARR coins arrondis concentriques aux trous M3 (demande du 16.12, 19:22) | CORRIGÉ (étape ARRONDIS, 20:38–20:45) | contour rectangle 4 `gr_line` trait 0,10 → 4 `gr_line` + 4 `gr_arc` R 5,00 centrés sur M3x1–M3x4 (écart 0,0000 mm), trait 0,15 ; 100,0 × 54,0 inchangé ; DRC 29 → 29 (0 apparue) ; **PCB SHA `664503B6…E3D7`** ; Gerbers du 18:40 périmés → **refaits à 21:08 (FABRICATION n° 2)** : Edge.Cuts Gerber = 4 droites + 4 arcs G02 R 5,000, centres = trous M3 (écart 0,000) | ARRONDIS, FAB2 |
| FIN2-1 Board Setup `min_track_width` 0,381 (R04, 003-A01) | CORRIGÉ (exception a, `pro_board_setup.py` complété) | 0,2 → 0,381 (1 clé) ; 8 clés Board Setup relues à la fin ; DRC 29 → 29 (0 apparue) | FIN2 |
| FIN2-2 gouttes et remplissage après ARRONDIS | CORRIGÉ (déjà à jour : rien à copier) | régénération kicad-cli sur copie : 158 blocs de zone (156 gouttes + 2 GND) identiques au caractère près à ceux du projet, seul l'ordre change ; 156 → 156 gouttes, 0 ancrage perdu/gagné ; DRC avec/sans `--refill-zones` : 0 / 0 / 0 | FIN2 |
| 004-A04 5 TP au schéma | CORRIGÉ | 0 → 5 TP (GND, VDD, 12V = BUS_12V_F, A, B) ; pcbcheck « TP requis absent » 5 → 0 | S1 |
| 004-A05 valeur U3 | CORRIGÉ | `PIC18F45K22-IP` → `PIC18F45K22-I/PT` (schéma + PCB) | S1 |
| 004-A06 `.kicad_dru` unifié (U04 0,35, U12/U13 réécrites) | CORRIGÉ | absent → `UNIFIE_2026-12-16` (canari OUI 46/46) | S1 |
| 004-A07 R5/JP2 + pistes A/B/TERM_B | CORRIGÉ | 6 non connectés + 1 `track_dangling` (fin S1) → 0 / 0 | S1 + S2 |
| 004-A08 45 vias 0,7/0,3 (31 sur place, 14 déplacés) + via B neuf = 46 | CORRIGÉ (gouttes des 15 vias neufs : À FAIRE À LA MAIN) | 45 `via_diameter` + 45 `annular_width` → 0 ; couples {0,6/0,3 : 45} → {0,7/0,3 : 46} ; R06 min 1,046 mm (inchangé, ≥ 1,0) | S2 |
| 004-A09 5 segments RJ12 à 0,40 mm | CORRIGÉ (dérogation D-004-04) | 8 `clearance` 0,256–0,291 → 0 | S2 |
| 004-A10 décalages TX1, DIRECTION, PULSE-, RX1, GND | CORRIGÉ | 9 `clearance` 0,271–0,298 → 0 | S2 |
| 004-A11 5 TP + liaisons | CORRIGÉ (sauf l'étiquette de TP2 : recouvrement NON CORRIGÉ, voir S3) | 0 TP → 5 TP connectés (0 non connecté) | S1 + S2 |
| 004-A12 textes `004_Contrôleur_Direction V1` + `BACNAT - 16.12.2026`, B.Cu + B.SilkS miroir | CORRIGÉ | pcbcheck BACNAT False → True, NATBAC True → False, jumeaux 0,0 mm, miroir ; « 11.12.2026 » retiré de l'identification (réutilisé pour E1/E2) | S3 |
| 004-A13 6 textes F.SilkS 0,9 → 1,0 mm | CORRIGÉ | DRC `text_height` 6 → 0 ; pcbcheck « texte sérigraphie < 1,00 » 6 → 0 (h min 1,0) | S3 |
| 004-A14 BOM | CORRIGÉ (agent fabrication, 16.12 18:45–18:55 ; **refaite en FAB2 à 21:14**, schéma inchangé SHA 4731296E) : `Documents\BOM\004_Liste_Composants.xlsx` depuis le schéma final | brouillon d'avant corrections (sans TP ni JP2) → 52 réf. / 26 lignes + 2 accessoires ; relecture `bom_xlsx.py --relire` 52/52 et relecture indépendante openpyxl (`004_fab2_relecture_xlsx.py`) : 52 réf., somme Qte 52, 0 manquante / 0 en trop / 0 doublon / 0 écart de quantité | `fabrication_2026-12-16_v2\bom_resume.json`, `bom_relecture.json` |
| 004-A15 Gerber JLC | CORRIGÉ (**FAB2, 16.12 21:08, depuis le PCB `664503B6…E3D7`** ; le jeu de 18:40, contour rectangulaire, est archivé) : `Documents\Gerber_JLC\2026-12-16\` (7 couches X2 + PTH/NPTH, zip ASCII `C9D0B730…1C1D` 176 768 o, LISEZMOI) | contour Gerber 100,0 × 54,0 = pcbcheck, 4 arcs R 5,000 centrés sur les M3 (écart 0,000) ; 101 trous (91 PTH dont 46 vias + 10 NPTH) = pcbcheck ; dates 21:08:07 > PCB 20:42:49 ; 7 PNG rendus depuis les Gerbers + 1 PNG de perçage, regardés | `Documents\…\controle\controle_gerber.json` (0 échec), `fabrication_2026-12-16_v2\contour_arcs.json` |
| 004-A16 easter eggs E1/E2/E3 | CORRIGÉ | DRC avant/après : 11 → 11, 0 apparue, 0 disparue ; netcompare 0 → 0 | S3 |
| 004-C01 traits 0,12 des bibliothèques (+ logo, entretoises 0,10) | DÉROGATION D-004-01 (219 traits), D-004-02 (logo, 3), D-004-03 (entretoises 0,10, 24 ; correction de bibliothèque À FAIRE À LA MAIN) | pcbcheck_derog : 1 violation agrégée non couverte → couverte (code 0) | S3 |
| 004-C02 contours F1/F2/D2 à 0,09 mm des pastilles | À FAIRE À LA MAIN (aucun outil MCP) | 9 `silk_over_copper` 0,090–0,094 mm, inchangés (JLC les rogne) | S3 |
| 004-C03 classe Default 0,508 / 0,30, via 0,7/0,3 | CORRIGÉ (le reste du Board Setup : CORRIGÉ en FIN, voir V1-06) | 0,2/0,2, via 0,6 → 0,508/0,30, via 0,7/0,3 | S1 |
| 004-C04 `lib_TestPoint` + tables `${KIPRJMOD}` | CORRIGÉ | 3 → 4 bibliothèques | S1 |
| Sérigraphie créée par le placement (S1) : R5, R8 sur TP5/JP2 | CORRIGÉ | 1 `silk_over_copper` 0,000 (R5/TP5) + 1 `silk_over_copper` 0,113 + 3 `silk_overlap` (R8/JP2) → 0 | S3 |
| Sérigraphie : étiquette VDD de TP2 / légende JP1 e5ca5ab0 | CORRIGÉ en FIN (voir V1-02) | 1 `silk_overlap` + 1 `silk_over_copper` 0,1358 mm → 0 | S3, FIN |
| ERC `lib_symbol_mismatch` (#FLG01, #FLG02, JP2) | À FAIRE À LA MAIN | 3 avertissements inchangés (`update_symbol_from_library` sans effet, sonde du 16.12) | S1 |

Dérogations nommées appliquées (`004\derogations.json`, toutes « decidee », `pcbcheck_derog.py` code 0) : D-004-01 (traits 0,12, 219), D-004-02 (logo U4, 3 surfaces), D-004-03 (entretoises 0,10, 24), D-004-04 (5 segments RJ12 0,40), D-004-05 (4 segments de bornier 0,508), D-004-06 (5 étiquettes cuivre TP h 1,4).

## Étape S1 — règles, bibliothèque, schéma, mise à jour du PCB, placement (16.12.2026, 17:07–17:20)

### Contrôles de départ (FAITS)
- `*.lck` dans le projet : 0 (avant la série et avant les écritures PCB). `get_backend_state` : aucune carte chargée, puis après `open_project` : chemin = vrai `004_Contrôleur_Direction.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- `JETON_MCP.txt` : « 004 / Étape S1 … début 17:07 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_regles_schema\` : 22 fichiers, 1 306 452 octets = source (sans `.mcp-backups`, `*-backups`, `_sauvegarde*`) ; contient `004_Contrôleur_Direction_drc_violations.json` (26 888 octets, 11.12).
- SHA-256 de départ (`S1\depart\sha256_depart.txt`) : pcb `64D0537F…811E`, sch `DAAFD279…CEFE`, pro `64DE7F9D…1A44`.
- Mesures de départ (`S1\depart\`) : DRC règles du projet (sans `.kicad_dru`) 0 violation, 0 non connecté, 0 parité ; ERC 4 (2 erreurs `power_pin_not_driven`, 1 `multiple_net_names`, 1 `no_connect_connected`) ; DRC `audit_UNIFIE.kicad_dru` 128 (45 `via_diameter`, 45 `annular_width`, 23 `clearance`, 9 `silk_over_copper`, 6 `text_height`), canari OUI 45/45 ; netcompare 0 (46 composants, 158 pastilles, 57 nets) ; pcbcheck 106 violations.

### Corrections

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 004-A06 | CORRIGÉ | pas de `.kicad_dru` → `004_Contrôleur_Direction.kicad_dru` = `COORD\scripts\UNIFIE_2026-12-16.kicad_dru` (2 696 octets, 0 CR, SHA-256 `2386A195…36FB` identique aux deux endroits) | `drc_copie.py --dru` : canari OUI (45/45), 128 violations ; puis sans `--dru` sur le projet : canari OUI, 128, mêmes violations (`S1\regles\projet_avec_dru_*`) |
| 004-C03 (classe) | CORRIGÉ | Default 0,2 / 0,2, via 0,6/0,3 → 0,508 / 0,3, via 0,7/0,3 | `create_netclass` (`persisted: true`) ; diff JSON du `.kicad_pro` : 3 clés changées seulement (track_width, clearance, via_diameter) ; `set_design_rules` non appelé (`min_clearance` reste 0) |
| 004-C04 | CORRIGÉ | 3 → 4 bibliothèques dans `fp-lib-table` et `sym-lib-table` | `lib_TestPoint` copiée du 001 (3 fichiers, SHA-256 identiques) ; `register_footprint_library` / `register_symbol_library` (scope project) → `${KIPRJMOD}/lib_TestPoint/TestPoint_EPTM.pretty` et `.kicad_sym` ; tables en LF (585 / 598 octets) |
| 004-A01 | CORRIGÉ | 2 erreurs ERC → 0 | #FLG01 sur l'extrémité du fil VDD et la broche de #PWR022 (24,13 ; 152,40), #FLG02 sur la broche de #PWR024 GND (39,37 ; 187,96) (broche du symbole lue : mêmes coordonnées) ; `find_wires_crossing_symbols` : 0 broche au milieu d'un fil ; ERC MCP et kicad-cli : 0 erreur |
| 004-A05 | CORRIGÉ | `PIC18F45K22-IP` → `PIC18F45K22-I/PT` (schéma et PCB) | `diff_sch` + `diff_pcb` : property[Value] de U3 ; netcompare 0 |
| 004-A03 | CORRIGÉ (sauf exclusion de BOM) | R5.1 sur B → R5.1 = JP2.1 = `/TERM_B`, JP2.2 = B | fil 57f1cedb supprimé ; jonction c5ad2b03 (177,8 ; 88,9) retirée avec lui : il reste 2 fils bout à bout (175,26→177,8 et 177,8→190,5 ; 88,9), B continu (sync : seule R5.1 quitte B) ; label local TERM_B sur R5.1 (177,8 ; 87,63) orienté à droite ; JP2 `Jumper:SolderJumper_2_Open`, empreinte `Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm`, en (182,88 ; 93,98), broche 1 → label TERM_B, broche 2 → label global B ; valeur `TERM_RS485` et Description recopiées du JP2 du 002 (lu lignes 9776–9853 du `.kicad_sch` du 002). `in_bom no` / `exclude_from_sim yes` du 002 : aucun outil MCP → À FAIRE À LA MAIN (ajouté). |
| 004-A04 | CORRIGÉ | 0 → 5 TP | TP1 GND (empreinte `_GND`), TP2 VDD, TP3 12V (BUS_12V_F), TP4 A, TP5 B ; global_label pour BUS_12V_F, A, B ; `+5V` (#PWR09) et `GND` (#PWR019) posés sur les broches de TP2 et TP1 (symboles déjà utilisés par le schéma ; le net garde le nom VDD). Position : colonne (233,68 ; 113,03 → 123,19), pas 2,54 mm, et non la zone (184–192 ; 89–102) : voir HYPOTHÈSES/choix ci-dessous. |
| 004-A02 | À FAIRE À LA MAIN | NC f563926a toujours là | aucun outil MCP (déjà dans `A_FAIRE_A_LA_MAIN.md` § 2) ; avertissement ERC `no_connect_connected` restant |
| 004-A07 (placement) | PARTIEL → S2 | R5 (156,0 ; 78,5) → (167,8 ; 80,2 ; 0°) ; JP2 (0 ; 0) → (164,3 ; 78,9 ; 90°) | `get_component_pads` : R5.1 /TERM_B (166,8 ; 80,2), R5.2 A (168,8 ; 80,2), JP2.1 /TERM_B (164,3 ; 79,55), JP2.2 B (164,3 ; 78,25) = plan |
| 004-A11 (placement) | PARTIEL → S2 | TP5/B (167,6 ; 77,6), TP4/A (171,3 ; 80,2), TP1/GND (171,0 ; 83,6), TP3/12V (176,5 ; 87,0), TP2/VDD (148,2 ; 104,0), tous à 0° | étiquette `${VALUE}` de l'empreinte en (3,9 ; 0) local, F.SilkS + F.Cu (fichier `.kicad_mod`) → à +3,9 mm à droite avec 0° ; TP3 : pastille BUS_12V_F (176,5 ; 87,0) |

### Règles : effet de la réécriture de U12/U13 (FAITS)
- Sur la carte actuelle (vias 0,6) : `audit_UNIFIE` → `UNIFIE_2026-12-16` = 128 → 128 violations, 0 apparue, 0 disparue, 0 description changée (`S1\regles\compare_audit_vs_UNIFIE_2026-12-16.txt`, script `004_drc_compare.py`).
- Sur la sous-copie d'audit avec vias 0,7 (`audit_travail\sc_vias07_UNIFIE`) : 55 → 55 (40 `clearance`, 9 silk, 6 texte), mêmes objets ; 3 violations restent attribuées à U12 (VDD–via PEND+ 0,2233 ; via LED_PEND–VDD 0,2150 ; via GND–piste OSC2 **B.Cu** 0,2445). FAIT : `intersectsFrontCourtyard('U3')` teste le tracé de la piste contre le courtyard avant, pas la couche de la piste (la piste OSC2 en B.Cu est encore exemptée). La lecture stricte (004-B02) n'est donc pas obtenue par cette réécriture ; B02 reste une proposition non appliquée.

### Mesures de fin d'étape S1 (FAITS, `S1\fin\`)
- **netcompare** : 0 différence (52 composants, 52 empreintes, 165 pastilles, 58 nets).
- **ERC** (kicad-cli via `drc_copie.py`, et `run_erc` MCP identique) : 0 erreur, 5 avertissements : 3 `lib_symbol_mismatch` (#FLG01, #FLG02, JP2 : copie embarquée écrite par le MCP, À FAIRE À LA MAIN § 1) ; 1 `multiple_net_names` VDD/+5V (existant, voulu : VDD = 5 V logique) ; 1 `no_connect_connected` R12.1 / NC (105,41 ; 113,03) (004-A02, à la main).
- **DRC** (`drc_copie.py`, `.kicad_dru` du projet, canari OUI 45/45, zones re-remplies, parité) : 136 violations = 45 `via_diameter` + 45 `annular_width` + 23 `clearance` (inchangés, S2/S3 : A08–A10) + 12 `silk_over_copper` (9 + 3 nouveaux) + 4 `silk_overlap` (nouveaux) + 6 `text_height` (A13) + 1 `track_dangling` ; **6 non connectés** ; parité 0.
  - 6 non connectés, tous attendus (re-routage S2) : JP2.1–R5.1 (/TERM_B) ; piste B y 71,5–TP5 ; TP5–JP2.2 (B) ; R5.2–piste A (158,7 ; 79,2) ; TP4–R5.2 (A) ; TP3–goutte BUS_12V_F de F2 (170,4 ; 89,1). TP1 (GND, zone) et TP2 (VDD, sur la piste 2314c940) sont connectés.
  - 1 `track_dangling` : segment A 8f23662c (157,0 ; 78,5→79,0), ancien talon de R5.2, à supprimer en S2 (plan A07 étape 2).
  - 7 avertissements de sérigraphie nouveaux, dus au placement : champ Référence de R5 (167,8 ; 78,55) sur la pastille de TP5 (0,000 mm) ; champ Référence de R8 (164,0 ; 80,35) sur la sérigraphie de JP2 (3 `silk_overlap`) et à 0,113 mm de JP2.1 ; texte « 1/2 : 5V EXT / 2/3 : 5V BUS » (144,4 ; 106,7) à 0,136 mm de la pastille TP2 et en recouvrement avec l'étiquette « VDD » de TP2.
- **DRC `audit_JLC.kicad_dru`** : 0 erreur cuivre/perçage ; 23 avertissements (12 silk_over_copper, 4 silk_overlap, 6 text_height, 1 track_dangling) + 6 non connectés.
- **pcbcheck** : 106 violations = 45 + 45 (vias) + 4 (B01, non appliquée) + 6 textes 0,9 (A13) + 1 trait silk + **5 textes cuivre 1,4 mm < 1,5** (étiquettes `${VALUE}` cuivre des 5 TP : empreinte de bibliothèque du 001, h 1,4 / trait 0,381) ; « point de test requis absent » 5 → 0 ; JP2 {1: /TERM_B, 2: B}.
- **diff_pcb** (sauvegarde → fin) : +6 empreintes (JP2, TP1–TP5), ~2 (R5 : `at` 156 78,5 → 167,8 80,2, pad[1] B → /TERM_B ; U3 : Value), rien d'autre ; CRLF conservées (26 338 → 27 160, 0 LF seule).
- **diff_sch** (sauvegarde → fin) : +20 / −2 / ~2 : + 3 lib_symbols (PWR_FLAG, SolderJumper_2_Open, TestPoint_EPTM:TP), + #FLG01, #FLG02, JP2, TP1–TP5, #PWR09 (+5V), #PWR019 (GND), + 2 labels TERM_B, + 4 global_labels (B, B, A, BUS_12V_F), + jonction (24,13 ; 152,4) ; − fil 57f1cedb, − jonction c5ad2b03 ; ~ U3 (Value), ~ R5 (champs Reference/Value remontés de 0,635 mm pour dégager le label TERM_B). Schéma passé en LF (13 247 CRLF → 0), comme prévu par MCP_CAPACITES F5. 0 référence en double.
- **SHA-256 fin** : pcb `BBE5EB39…351E` (899 862 o), sch `4731296E…ABA` (263 326 o), pro `86449FB3…7F4E` (16 609 o), dru `2386A195…36FB`, fp-lib-table `8DA330FA…155`, sym-lib-table `7B128F0A…D67`. Projet MCP fermé (`close_project(save=false)` avec `dirty false`) ; SHA-256 inchangés après fermeture.

### HYPOTHÈSES / choix
- Les 5 TP du schéma ne sont pas dans la zone (184–192 ; 89–102) : mesuré, cette zone contient JP2 (182,88 ; 93,98) et ses labels, et elle est bordée par les GND #PWR013 (165,1 ; 100,33) et #PWR010 (194,31 ; 100,33) ; un essai en colonne à x 179,07 donnait 3 recouvrements de textes (label BUS_12V_F sur le texte GND de #PWR013, « 12V » sur le texte GND de #PWR010, texte +5V sur TP2), vus sur le rendu. Colonne déplacée dans la zone vide mesurée (216–285 ; 104–160) = 0 objet : rendu propre. Sans effet électrique (netcompare 0).
- Valeur de JP2 = `TERM_RS485` (celle du 002, consigne « recopie les propriétés du JP2 du 002 »), et non `SolderJumper_2_Open` (audit).

### RECOMMANDATIONS pour S2/S3
- Re-router selon le plan A07/A11 (6 non connectés ci-dessus), supprimer 8f23662c, puis vias A08, pistes A09/A10.
- Sérigraphie : déplacer les champs Référence de R5 et R8 (`move_footprint_text`), et vérifier l'étiquette VDD de TP2 face au texte JP1 (144,4 ; 106,7).
- R21 (texte cuivre 1,5) : les étiquettes cuivre des TP font 1,4 mm (bibliothèque commune avec le 001) → dérogation nommée ou correction de la bibliothèque, à décider pour les 4 cartes de la même façon.

## Étape S2 — PCB cuivre : vias A08, R5/JP2 A07, pistes RJ12 A09, décalages A10, TP A11 (16.12.2026, 17:23–17:34)

Fichiers : `COORD\004\correction_2026-12-16\S2\` (`depart\`, `g1_vias_sur_place\`, `g2_vias_deplaces\`, `g3_A07_A09_A11\`, `fin\`). Nouveau script validé (py_compile, pyflakes 0, exécuté) : `COORD\scripts\004_s2_inventaire.py` (lecture seule : vias du plan, segments posés sur chaque via, extrémités d'une liste de points).

### Contrôles de départ (FAITS)
- `*.lck` : 0. SHA-256 pcb/sch/pro/dru/tables = fin de S1 (pcb `BBE5EB39…351E`). `get_backend_state` : aucune carte, puis après `open_project` : vrai `004_Contrôleur_Direction.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- `JETON_MCP.txt` : « 004 / Étape S2 … début 17:23 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_pcb_cuivre\` : 26 fichiers, 1 342 632 octets = source (sans `.mcp-backups`, `*-backups`, `_sauvegarde*`), 0 SHA-256 différent.
- Mesures de départ (`S2\depart\`) = fin de S1 : DRC 136 (45 + 45 + 23 + 12 + 4 + 6 + 1), 6 non connectés ; ERC 0 erreur / 5 avertissements ; netcompare 0 ; pcbcheck 106.

### Corrections

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 004-A08 (sur place) | CORRIGÉ | 31 vias 0,6/0,3 → 0,7/0,3, centre inchangé (dont 6099285e « aucun déplacement ») | `modify_trace(width=0.7)` × 31 ; `g1\diff.json` : 31 × `via size 0.6 -> 0.7`, rien d'autre ; DRC g1 : `clearance` 23 → 23 (0 apparue, `004_drc_compare.py`) |
| 004-A08 (déplacés) | CORRIGÉ | 13 vias déplacés de 0,05 à 0,269 mm + 674cdb99 (A10), segments posés dessus recréés (même net, couche, largeur) | `delete_trace` + `add_via` (taille rendue 0,6 à chaque fois → `modify_trace 0.7`) + `route_trace` ; DRC g2 : 0 violation nouvelle, `clearance` 23 → 17, non connectés 6 → 6 |
| 004-A07 | CORRIGÉ | 7dbe48dd (155,0→153,6 ; 78,5) → (154,5→153,6 ; 78,5) ; 8f23662c supprimé (track_dangling 1 → 0) ; d4268d69 → (156,8 ; 79,2)–(154,7 ; 81,3) ; 9 segments 0,508 + via B 0,7/0,3 en (161,9 ; 77,6) selon le plan | DRC g3 : 0 non connecté (6 → 0), 0 `clearance` ; netcompare 0 |
| 004-A09 | CORRIGÉ | abff9094, b95213d6 (B), 9809010e, 20dc8720, f6ba2df5 (DB0) : 0,508 → 0,40 mm, uuid conservés | `modify_trace(width=0.4)` × 5 ; diff : 5 × `width 0.508 -> 0.4` ; DRC : 8 `clearance` (0,256–0,291) → 0 ; pcbcheck_derog D-004-04 couvre 5/5 (déjà inscrite, aucun uuid à changer) |
| 004-A10 | CORRIGÉ | TX1 y 82,00 → 82,05 (dd06f6b3, cec91b20, 51b5ccdb, via 674cdb99) ; DIRECTION y 88,70 → 88,75 (6021bebf, 0acecdbb, 960c5d24) ; PULSE- y 89,5 → 89,6, départ (140,5 ; 89,6) (2412f028, f2b0bb43) ; RX1 y 76,70 → 76,65 (0c16e5e3, b8609ded, 3247c1ea) ; coin GND (125,8 → 125,85 ; 87,7) (529254cc, 33b19d2b) | DRC g3 : 9 `clearance` (0,271–0,2982) → 0 ; D-004-05 couvre 4/4 (filtre par bornier) |
| 004-A11 | CORRIGÉ | TP3/12V : piste F.Cu BUS_12V_F 1,27 (171,0 → 176,5 ; 87,0) ; TP2/VDD : 2314c940 (148,2 ; 86,8→108,4) coupée au centre du TP en 2 segments 1,27 ; TP5/B et TP4/A en bout des pistes A07 ; TP1/GND par la zone | DRC fin : 0 non connecté ; pcbcheck : 5 TP sur GND, VDD, BUS_12V_F, A, B |

Correspondance ancien uuid → nouveau uuid (liste complète : `S2\fin\diff_pcb.txt`) :

| Objet | Ancien | Nouveau |
|---|---|---|
| via GND (150,9 ; 81,4) → (150,8 ; 81,35) | f18bcab2 ; seg dd3746c8 | 4c814d5b ; seg 52e66c3c |
| via A (150,9 ; 80,5) → (151,15 ; 80,4) | 2e5ce9e7 ; segs 6534d134, 581b8f55, 5d83e0cc | 6e0ba236 ; segs 4b1dc099, 754b5bb0, 81aab69e |
| via LED_PEND (125,4 → 125,45 ; 75,8) | 4c75f13d ; segs 401f25df, f19b2da8 | 3ad0e870 ; segs e53c195d, af21d042 |
| via DIR (154,8 ; 83,9) → (154,7 ; 84,0) | df2f680e ; segs 5e0462cb, dc98aef8 | 5ef256bc ; segs 48af6416, 31a02c65 |
| via A (154,8 ; 81,2) → (154,7 ; 81,3) | 8a52ad19 ; segs d4268d69 (A07), d9abdca3 | 1a768093 ; segs e6af9468, 5a55ca9a |
| via PEND+ (123,1 → 123,05 ; 75,3) | 86826366 ; segs c0c8eaf4, b330c667 | ce3de840 ; segs bce26cf3, 2cbf9cc6 |
| via GND (132,4 ; 86,2 → 86,15) | 7dbf3fa0 ; seg 301f1577 | 8ab14d7b ; seg 0e889f97 |
| via A (148,7 ; 74,8) → (148,65 ; 74,65) | 6d7705c5 ; segs 73839ac9, e0e97739 | 72e3d98e ; segs 1dd46d4c, bb8fd1bb |
| via A (158,7 ; 79,2) → (158,65 ; 79,25) | 7c003ec0 ; segs 7c8ac45f, 0c7e87bd | d28986a0 ; segs 21fbd05e, 4353f672 |
| via GND (144,8 ; 71,0) → (144,85 ; 71,05) | 3f99ddf9 ; seg 6f3a2ddd | 70b990d3 ; seg d92943d4 |
| via GND (144,8 → 144,75 ; 73,4) | 42c40306 ; seg 5f334673 | 12e8fd7f ; seg 5cdd52b5 |
| via GND (144,8 ; 75,8 → 75,75) | f892e8a7 ; seg 135d3fcb | a1a3c2f8 ; seg bcf87501 |
| via GND (129,0 ; 69,2 → 69,25) | aaa96002 ; seg b9071a61 | 9e4243f7 ; seg 2e6715b7 |
| via TX1 (134,6 ; 82,0 → 82,05) + TX1 (A10) | 674cdb99 ; segs dd06f6b3, cec91b20, 51b5ccdb | f89f6c28 ; segs 8f472e48, b3eb0195, c28e19ba |
| B (A07) | 7dbe48dd | f88f3fc1 |
| DIRECTION (A10) | 0acecdbb, 6021bebf, 960c5d24 | 30b09472, 8b765dc9, a0cb7b88 |
| PULSE- (A10) | 2412f028, f2b0bb43 | bd3855c4, eba5a234 |
| RX1 (A10) | 0c16e5e3, b8609ded, 3247c1ea | 62767d1a, b2efcf94, b57ee585 |
| GND (A10) | 529254cc, 33b19d2b | 22689ed7, b1f463cc |
| VDD (A11) | 2314c940 | d33603ab (86,8→104,0), 57741945 (104,0→108,4) |
| nouveaux (A07/A11) | — | via B cdd10c88 ; B 59c31976 (B.Cu), 046a3e80, 474ac8e4 ; /TERM_B a8f3b8af, 536d198a ; A 1e66ee78, 0c608a91 (B.Cu), 66400f4b ; BUS_12V_F 26616581 |
| supprimé | 8f23662c | — |

### Mesures de fin d'étape S2 (FAITS, `S2\fin\`, zones re-remplies par `refill_zones` : 178 zones)
- **netcompare** : 0 différence (52 composants, 52 empreintes, 165 pastilles, 58 nets).
- **ERC** (kicad-cli, `drc_copie.py`) : 0 erreur, 5 avertissements, inchangés depuis S1 (3 `lib_symbol_mismatch`, 1 `multiple_net_names`, 1 `no_connect_connected` = 004-A02). Schéma non modifié (SHA-256 identique).
- **DRC** (`.kicad_dru` du projet, canari OUI 46/46, `--refill-zones`, parité) : **22** = 12 `silk_over_copper` + 4 `silk_overlap` + 6 `text_height`, tous avertissements de sérigraphie (S3 : A13 et textes créés par le placement) ; **0 erreur**, 0 `clearance`, 0 `via_diameter`, 0 `annular_width`, 0 `track_dangling`, **0 non connecté**, parité 0. Départ : 136, 6 non connectés.
- **DRC `audit_JLC.kicad_dru`** : 0 erreur cuivre/perçage, mêmes 22 avertissements, 0 non connecté.
- **Mesure par règle sonde** (`S2\fin\sonde_mesure.kicad_dru` = dru du projet + hole_clearance 1,0 et clearance 0,45, sous-copie seulement) : trou–cuivre minimal 0,465 mm (piste VDD – via LED_PEND), contre 0,415 au départ (même sonde sur la sauvegarde) ; ≥ U04 0,35. **CORRECTION (étape FINITION, écart V1-03)** : ce chiffre ne compte pas les remplissages de zones (la sonde re-remplissait les zones avec 1,0 mm). Mesure indépendante (`scripts\004_verif1_mesures.py`, pistes + vias + pastilles + remplissages, 101 trous) : **trou–cuivre minimal réel 0,3505 mm** (6 trous NPTH des RJ12 J1, J9, J11 ↔ zones GND, remplissage calé sur U04 0,35) ; vias seuls 0,4636 mm (via PEND+ ce3de840 ↔ goutte VDD). Critère ≥ 0,35 rempli (marge 0,0005 mm). Fin de carte : DRC avec `min_hole_clearance` 0,35 dans le Board Setup et U04 0,35 : 0 `hole_clearance`. Isolation minimale 0,2437 mm (pastille U3.30 OSC1 – piste GND, règle U13 0,24) ; hors pastilles de U3 : 0,2608 mm (piste GND 22689ed7 – pistes OSC1), couverte par U12 (0,25).
- **pcbcheck** : **21** violations (départ 106) : 46 vias 0,7/0,3 (couples {0,7/0,3 : 46}, anneau min 0,20), R06 0 via à < 1,00 mm (**min 1,046 mm**, inchangé), trous 46 + 45 PTH + 10 NPTH = **101** (= A15) ; 243 segments {0,4 : 5 ; 0,508 : 190 ; 1,27 : 48}. `pcbcheck_derog.py` : 14 couvertes (D-004-04 5/5, D-004-05 4/4, D-004-06 5/5), **7 non couvertes, toutes de sérigraphie** (6 textes 0,9 mm = A13 ; 1 groupe de traits : U4 logo 3 traits D-004-02 proposée, entretoises 24 traits 0,10 D-004-03 proposée) ; anomalie D-004-01 : 219 traits 0,12 trouvés contre 211 attendus (JP2 et TP ajoutés en S1) → à recompter en S3.
- **diff_pcb** (sauvegarde de série → fin) : segment 234 → 243 (+46 −37 ~5 width), via 45 → 46 (+15 −14 ~31 size) ; **aucun autre type modifié** (empreintes, textes, zones, réglages : 0). CRLF conservées (27 632, 0 LF seule).
- **SHA-256 fin** (`S2\fin\sha256_fin.txt`) : pcb `E5099517AC6BC0BAF7167E50156FF0D95CBC1473397D67D0904826AA68BE05EB` (956 030 o, = PCB de la sous-copie contrôlée) ; sch `4731296E…ABA`, pro `86449FB3…7F4E`, dru `2386A195…36FB`, fp-lib-table `8DA330FA…155`, sym-lib-table `7B128F0A…D67` (inchangés). Projet MCP fermé (`close_project(save=false)`, `dirty false`).

### HYPOTHÈSES / choix
- Décompte : la consigne parle de « 32 vias sur place + 13 + 674cdb99 » ; le fichier donne **31 sur place** (dont 6099285e) + **14 déplacés** (13 + 674cdb99) = 45 (FAIT, `004_s2_inventaire.py`). Plus le via B neuf d'A07 : 46.
- Le plan A10 « coin GND (125,85 ; 87,7) » fait passer GND–VDD de 0,2982 à > 0,30 mais rapproche la piste GND des pistes OSC1 (0,292 → 0,2608) et de la pastille U3.30 (0,271 → 0,2437) ; les deux restent au-dessus des exceptions U12 (0,25) et U13 (0,24) et le DRC est propre. Le plan est appliqué tel quel (quartz non re-routé). Marge U13 : 0,004 mm.
- Les zones de goutte (teardrops) des vias déplacés et des segments décalés restent à leur ancienne place (aucun outil MCP) ; DRC : 0 isolation et 0 non connecté dus à elles. Les 15 vias créés ont `(free yes)` et pas de bloc `teardrops`.
- `route_trace` a écrit l'extrémité (133,2 ; 80,6) de c28e19ba en 133,199999 (arrondi nm) : 1 nm d'écart avec 3f49a33b, DRC 0 `track_dangling`.
- `.mcp-backups` : 24 fichiers seulement après ≈ 140 mutations (rotation probable du MCP, NON VÉRIFIÉ) ; la sauvegarde de série est la référence.

### RECOMMANDATIONS pour S3
- Sérigraphie : champ Référence de R5 (167,8 ; 78,55) sur TP5, champ Référence de R8 (164,0 ; 80,35) sur JP2 (3 `silk_overlap`), texte « 1/2 : 5V EXT / 2/3 : 5V BUS » (144,4 ; 106,7) contre l'étiquette VDD de TP2 ; A13 (6 textes 0,9 → 1,0) ; A12 textes face B ; recompter D-004-01 (219 traits).
- À la main (fin de carte) : régénérer les gouttes (Édition → Gouttes), re-remplir, DRC (A_FAIRE_A_LA_MAIN § 2).


## Étape S3 — textes, sérigraphie, easter eggs, contrôle final (16.12.2026, 17:36–17:50)

Fichiers : `COORD\004\correction_2026-12-16\S3\` (`depart\` rendus, `textes\` DRC t1, `eggs_avant\`, `eggs_apres\`, `serigraphie\`, `fin\`).

### Contrôles de départ (FAITS)
- `*.lck` : 0. SHA-256 des 6 fichiers = fin de S2 (pcb `E5099517…05EB`, 956 030 o). `get_backend_state` : aucune carte ; après `open_project` : vrai `004_Contrôleur_Direction.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- `JETON_MCP.txt` : « 004 / Etape S3 … début 17:36 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_textes_serigraphie\` : 26 fichiers, 1 398 800 octets = source ; 26/26 SHA-256 identiques.
- Mesures de départ = `S2\fin\` (PCB identique octet pour octet) : DRC 22 avertissements (12 `silk_over_copper`, 4 `silk_overlap`, 6 `text_height`), 0 erreur, 0 non connecté ; pcbcheck 21 ; pcbcheck_derog 7 non couvertes.

### Corrections

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 004-A12 | CORRIGÉ | B.Cu e434a957 + B.SilkS c85b35d0 « DIRECTION » (176 ; 105,5) → « 004_Contrôleur_Direction V1 » (175,4 ; 106,5) ; B.Cu bf13c115 + B.SilkS 9fe9b869 « V1.0 NATBAC » (176 ; 108) → « BACNAT - 16.12.2026 » (176,0 ; 109,9) ; h 1,5 / trait 0,3, `justify mirror` conservé (lu dans le fichier) | `update_graphic` un calque à la fois (texte + position) ; boîtes rendues par le MCP : titre (159,03–191,77 ; 105,10–107,90) = 32,74 mm dans la zone mesurée 157,8–193,0 ; BACNAT (163,06–188,94 ; 108,50–111,30) ; écart vertical 0,60 mm ; trou NPTH M3x4 (195 ; 109) Ø 3,2 à ≥ 1,7 mm. pcbcheck : BACNAT=True, NATBAC=False, jumeaux 0,0 mm. DRC : 0 violation sur ces textes |
| 004-A12 (paire « 11.12.2026 ») | CORRIGÉ (retirée de l'identification, réutilisée) | c4bc1f4f (B.SilkS) → (109,5 ; 88,8) puis E1 ; 86bfed0d (B.Cu → B.SilkS) → (110,5 ; 92,3) puis E2 | déplacée AVANT la pose de BACNAT pour ne jamais superposer deux textes ; miroir conservé (fichier) |
| 004-A13 | CORRIGÉ | 6 textes F.SilkS 0,9/0,15 → 1,0/0,15 (nouveaux uuid) : ALARM c5dc1ecb → 9b34f3ef (132,54 ; 73,4) ; PEND 5ee3bb4b → f398899b (132,92 ; 71,0) ; PWR 7892cb9a → f8c677cd (133,33 ; 68,6) ; CCW cd57f4b2 → 18c37484 (133,33 ; 75,8) ; PUL 94cd9554 → be9561db (133,34 ; 80,6) ; CW 4fb71d7c → bd0b04e4 (133,82 ; 78,2) | `delete_graphic` + `add_board_text(size 1.0, thickness 0.15)` ; justification par défaut = centrée (comme l'original) ; centre décalé à gauche pour garder le bord droit d'origine (135,02 ; écart −0,03 à +0,00 mm, boîtes `list_graphics`). DRC `text_height` 6 → 0, aucune violation nouvelle |
| Sérigraphie R5 | CORRIGÉ | champ Référence (167,8 ; 78,55) sur TP5 (0,000 mm) → (167,8 ; 81,95), sous R5 | `move_footprint_text` ; DRC : 0 violation |
| Sérigraphie R8 | CORRIGÉ | champ Référence (164,0 ; 80,35) sur JP2 (3 `silk_overlap`, 0,113 mm de JP2.1) → (163,5 ; 83,75), sous R8 | `move_footprint_text` ; pastilles R8 y ≤ 82,7, via GND b6a33d94 (165,0 ; 83,7) à ≈ 0,2 mm ; DRC : 0 violation |
| Sérigraphie F2 | CORRIGÉ (déplacement induit) | champ Référence (163,5 ; 85,0) → (163,5 ; 89,5), dans le contour du corps du fusible (158,6–168,4 ; 87,0–92,0) | nécessaire pour libérer la place de la référence de R8 (sinon 0,05 mm entre « R8 » et « F2 ») ; DRC : 0 violation |
| Étiquette VDD de TP2 / légende JP1 | NON CORRIGÉ (3 options évaluées sans écriture : déplacer la légende, déplacer TP2 sur sa piste, déplacer l'étiquette) → À FAIRE À LA MAIN | inchangé : `silk_overlap` étiquette `${VALUE}` TP2 (152,1 ; 104,0) ↔ légende e5ca5ab0 « 1/2 : 5V EXT / 2/3 : 5V BUS » (144,4 ; 106,7) ; `silk_over_copper` légende ↔ pastille TP2 0,1358 mm (< 0,15) | cause chiffrée : légende 10,92 × 3,48 mm (boîte MCP 144,40–155,32 ; 103,49–106,97) ; place libre autour : bande y 102,2 (U5) – 107,3 (JP1) et x 149,8 (TP2) – 155,4 (C6) = 5,6 × 4,9 mm seulement ; dessous : bord à 114,0 et pastille (141 ; 109) ; gauche : empreinte x ≤ 143,8. Déplacer TP2 sur sa piste VDD : `004_zones_libres.py` (gabarit tp, x 147,7–148,7, y 86–108) = 52 positions, toutes en y 91,8–92,5, et l'étiquette cuivre y touche F2.1 (marge ≤ 0,165 mm) et le contour de F2. Les étiquettes `${VALUE}` sont des textes utilisateur de l'empreinte (lib_TestPoint) : aucun outil MCP validé pour les déplacer un par un. |
| 004-A16 | CORRIGÉ | voir ci-dessous | DRC et netcompare identiques avant/après |
| 004-C01 / dérogations | CORRIGÉ (par dérogation) | D-004-01 `nombre_traits` 211 → 219 (recompte : + 8 traits 0,12 de JP2 ; TP : 0) ; D-004-02 et D-004-03 « proposee » → « decidee » (décision de l'agent S3 au titre de « fais tout ce qui est le meilleur selon toi » ; texte dans `derogations.json`) | `derog_inspecte.py silk` (S3\fin\silk_sous_015.json) : 246 traits < 0,15 = 219 × 0,12 + 24 × 0,10 (M3x1–M3x4) + 3 × 0 (logo U4) ; copie avant : `S3\fin\derogations_avant_S3.json` |
| 004-C02 | À FAIRE À LA MAIN | 9 `silk_over_copper` internes aux empreintes, inchangés : F1 (124,7 ; 109,5) 0,0939, (128,6 ; 109,5) 0,0939, (124,7 ; 103,5) 0,0939, (128,6 ; 103,5) 0,0900 ; F2 (154,7 ; 86,5) 0,0939, (158,6 ; 86,5) 0,0900, (154,7 ; 92,5) 0,0939, (158,6 ; 92,5) 0,0939 ; D2 (170,95 ; 95,85) 0,0900 | aucun outil MCP sur les `fp_line` (MCP_CAPACITES § 2) ; JLC rogne la sérigraphie sur le cuivre nu |

### Easter eggs 004-A16 (posés en dernier)

| N° | Contenu | Calque | Centre (mm) | Boîte (mm) | Taille | Objet |
|---|---|---|---|---|---|---|
| E1 | « 1 pas = 0,36° » | B.SilkS, miroir | (111,6 ; 88,8) | 102,91–120,29 ; 87,40–90,20 | 1,5 / 0,30 (taille du texte réutilisé) | c4bc1f4f (ex-« 11.12.2026 » B.SilkS) |
| E2 | « JP2 = fin de bus » | B.SilkS, miroir | (111,8 ; 92,3) | 101,50–122,10 ; 90,90–93,70 | 1,5 / 0,30 | 86bfed0d (ex-« 11.12.2026 » B.Cu passé en B.SilkS) |
| E3 | « Tout droit ! » | F.SilkS (aucun texte miroir de plus : `add_board_text` ne met pas en miroir) | (108,0 ; 94,6) | 102,65–113,35 ; 93,55–95,65 | 1,2 / 0,20 | c35bd8ec (neuf) |

- Zone mesurée (FAITS, `get_component_properties`) : courtyard de U3 jusqu'à y 85,945 ; C3 à partir de x 123,475 (y 87,3–89,3) ; Y1 à partir de x 123,825 (y 89,6–95,4) ; J10 à partir de y 102,19 ; bord de carte x 100,0. Les boîtes des eggs restent dans x 101,5–122,1 ; y 87,4–95,65 : aucune empreinte sur l'autre face, aucune pastille, aucun texte requis, pas de 48 V. E3 est à 0,36 mm (vertical) de la boîte de « GND / 5V EXT » (113,07 ; 96,01).
- Choix : la zone de l'audit (x ≤ 117) était trop étroite pour E1/E2 à 1,5 mm (17,4 et 20,6 mm de large ; la hauteur d'un texte réutilisé ne change pas par `update_graphic`) ; la zone libre mesurée va jusqu'à x 123,4 pour y ≥ 86,0.
- Avant (`S3\eggs_avant\`, PCB SHA `8F01C18A…FF15` = sous-copie contrôlée) : DRC 11 (10 `silk_over_copper`, 1 `silk_overlap`), 0 non connecté, parité 0 ; netcompare 0. **Précision (étape FINITION, écart V1-04)** : cet état « avant » contient déjà les deux textes « 11.12.2026 » réutilisés (c4bc1f4f et 86bfed0d), placés dans la zone des eggs (109,5 ; 88,8) et (110,5 ; 92,3) à l'étape A12, avant t1 ; la comparaison avant/après couvre donc le changement de leur texte et la pose de E3, pas l'arrivée de ces deux objets dans la zone. Preuve complémentaire : le DRC final (`finition\fin\drc_projet\projet_drc.json`, avec `min_silk_clearance` 0,15) ne cite **aucun** des uuid c4bc1f4f, 86bfed0d, c35bd8ec (0 occurrence). Après (`S3\eggs_apres\`) : DRC 11, mêmes types ; `004_drc_compare.py` : seulement avant 0, seulement après 0, description changée 0 ; netcompare 0.

### Contrôle final (FAITS, `S3\fin\`)
- `refill_zones` (178 zones) puis `save_board` sans argument ; `is_dirty` : `dirty false` ; `close_project(save=false)`.
- **netcompare** : 0 différence (52 composants, 52 empreintes, 165 pastilles, 58 nets).
- **ERC** kicad-cli : 0 erreur, 5 avertissements, inchangés depuis S1 : 3 `lib_symbol_mismatch` (#FLG01, #FLG02, JP2 : copies embarquées écrites par le MCP, À FAIRE À LA MAIN) ; 1 `multiple_net_names` VDD/+5V (voulu : VDD = 5 V logique, existant) ; 1 `no_connect_connected` = 004-A02 (À FAIRE À LA MAIN). Schéma non modifié en S3 (SHA `4731296E…ABA`).
- **DRC** (`.kicad_dru` du projet, canari OUI 46/46, `--refill-zones`, `--all-track-errors`, parité) : **0 erreur, 0 non connecté, parité 0, 11 avertissements** (départ S3 : 22 ; départ carte : 0 sans règles / 128 avec règles unifiées) :
  - 9 `silk_over_copper` = contours internes F1 ×4, F2 ×4, D2 ×1 (004-C02, bibliothèque, À FAIRE À LA MAIN) ;
  - 1 `silk_over_copper` légende JP1 ↔ pastille TP2 (0,1358 mm) et 1 `silk_overlap` étiquette VDD de TP2 ↔ légende JP1 (NON CORRIGÉ ci-dessus, À FAIRE À LA MAIN).
- **DRC `audit_JLC.kicad_dru`** : 0 violation cuivre/perçage ; mêmes 11 avertissements de sérigraphie ; 0 non connecté.
- **pcbcheck** : 15 violations (départ S3 : 21 ; départ carte : 106) = 4 bornier (D-004-05) + 5 RJ12 0,40 (D-004-04) + 5 étiquettes cuivre TP 1,4 (D-004-06) + 1 agrégée traits < 0,15 (D-004-01/02/03) ; textes sérigraphie h min 1,0 / trait min 0,15 ; 46 vias 0,7/0,3 ; R06 min 1,046 mm ; trous 46 + 45 + 10 = **101**. **pcbcheck_derog : 15 couvertes, 0 non couverte, code 0** (aucune anomalie).
- Sonde (sous-copie seulement, `S3\fin\sonde_silk015.kicad_dru` = règles du projet + `silk_clearance 0,15` pour toute sérigraphie) : 199 `silk_overlap` (plafond possible). La règle s'applique aussi au cuivre sous masque, au courtyard et au F.Fab : elle surcompte. FAIT utile : avec un `min_silk_clearance` 0,15 réglé à la main dans le Board Setup, « ALARM » serait à 0,0623 mm d'un trait de U3 (repère de broche 1), contre ≈ 0,4 mm avec l'ancienne hauteur 0,9.
- **diff_pcb (sauvegarde de série → fin)** : gr_text 27 → 28 (+7 −6 ~6), footprint ~3 (champs Référence de R5, F2, R8), rien d'autre (`S3\fin\diff_pcb_serie.txt`).
- **diff_pcb (sauvegarde GÉNÉRALE → fin)**, liste nominative complète dans `S3\fin\diff_pcb_generale.txt/.json` : footprint 46 → 52 (+6 : JP2, TP1–TP5 ; ~4 : R5 position + pad 1 B → /TERM_B + Référence, U3 Value, F2 et R8 Référence) ; gr_text 27 → 28 (+7 : 6 textes A13 + E3 ; −6 : textes 0,9 ; ~6 : 4 titres A12 + 2 eggs) ; segment 234 → 243 (+46 −37 ~5 largeur RJ12) ; via 45 → 46 (+15 −14 ~31 taille). Zones : 0 changement de contour ni de réglage. CRLF conservées (27 640, 0 LF seule).
- **diff_sch (sauvegarde GÉNÉRALE → fin)** (`S3\fin\diff_sch_generale.txt`) : +20 / −2 / ~2, identique à la liste de S1 (3 lib_symbols, #FLG01, #FLG02, JP2, TP1–TP5, #PWR09, #PWR019, 2 labels TERM_B, 4 global_labels, 1 jonction ; − fil 57f1cedb, − jonction c5ad2b03 ; ~ R5 champs, ~ U3 Value) ; 0 référence en double ; 1 seul nom de projet dans les instances (78).
- **SHA-256 fin** (`S3\fin\sha256_fin.txt`, relus après tous les contrôles : 6/6 identiques ; PCB = PCB de la sous-copie contrôlée) : pcb `4C2BDD0ECD3A9A4DE776A85315DE907672767E614802D263CDD8661BA75B0204` (955 905 o) ; sch `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` (263 326 o) ; pro `86449FB3D94781DD0C92BCC00BEF4B1B8631CDAD3380FB30CE3AD35E90934F7E` ; dru `2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB` ; fp-lib-table `8DA330FA…0155` ; sym-lib-table `7B128F0A…6D67`.

### HYPOTHÈSES / choix
- Date de `BACNAT` = 16.12.2026, date de la correction (décision Q5).
- Eggs E1/E2 en 1,5 mm (taille des textes miroir réutilisés) au lieu de 1,2 mm proposés : seule façon d'avoir un texte en miroir en face B par le MCP ; ≥ 1,0 / 0,15 respecté.
- La référence de F2 entre dans le contour du corps du fusible : elle sera masquée par le fusible une fois monté (HYPOTHÈSE : lisible au montage, porte-fusible vide).
- D-004-02 et D-004-03 décidées par l'agent (et non par Nathanaël directement) en application de sa réponse générale du 16.12 ; à relire par le chef de projet.

### RECOMMANDATIONS
- À la main (Pcbnew) : étiquette VDD de TP2 et légende de JP1 (voir `A_FAIRE_A_LA_MAIN.md`, carte 004) ; gouttes ; NC de U3.5 ; mise à jour des symboles ; exclusion de BOM de JP2 ; Board Setup. Après toute retouche : `refill`, `drc_copie.py`, netcompare, `pcbcheck_derog.py`.
- Fabrication (autres agents) : Gerber depuis le PCB de SHA `4C2BDD0E…0204` ; 101 trous attendus. **Remplacé par l'étape FINITION : Gerber depuis le PCB de SHA `831FB3DC…6582`.**

## Étape FINITION — écarts V1-01 à V1-06, Board Setup, gouttes (16.12.2026, 18:16–18:27)

Fichiers : `COORD\004\correction_2026-12-16\finition\` (`test_pro\`, `sim_pro\`, `board_setup_avant*\`, `lot1_*`, `lot1b_drc\`, `lot2_*`, `fin\`) et `…\gouttes\` (`copie\`, `drc_copie_projet\`, `drc_copie_jlc\`, `diff_projet_copie.*`, `gouttes_compare.json`). Nouveaux scripts (py_compile 0, pyflakes 0, exécutés) : `scripts\pro_board_setup.py` (exception a), `scripts\004_fin_geo.py` (lecture : champs, traits de sérigraphie et pastilles d'empreintes, gr_text d'une fenêtre), `scripts\004_fin_gouttes.py` (lecture : gouttes ancrées / sans ancrage, ancrages perdus/gagnés, vias `free`), `scripts\004_fin_pro_diff.py` (lecture : diff JSON de deux `.kicad_pro`).

### Contrôles de départ (FAITS)
- `*.lck` : 0 (avant chaque série et avant chaque écriture du `.kicad_pro` et du `.kicad_pcb`). SHA-256 des 6 fichiers = fin de S3 (pcb `4C2BDD0E…0204`, sch `4731296E…ABA`, pro `86449FB3…7F4E`). `get_backend_state` : aucune carte ; après `open_project` : vrai `004_Contrôleur_Direction.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- `JETON_MCP.txt` : « 004 / Etape FINITION … début 18:16 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_finition\` : 26 fichiers, 1 398 675 octets = source, 0 SHA-256 différent. Puis `<projet>\_sauvegarde_2026-12-16_avant_gouttes\` : 26 fichiers, 1 398 837 octets, 0 SHA-256 différent.

### Recherche d'outils MCP pour les points « à la main » (FAITS, `search_tools` + schémas lus)
| Mot-clé | Résultat |
|---|---|
| exclude, attribute, simulation, silk, setup, teardrop, marker | 0 outil |
| bom | 20 outils d'export seulement |
| dnp | 5 outils de variantes (`set_component_variant` : DNP par variante, pas `in_bom`) |
| no_connect | `add_no_connect`, `batch_add_no_connects` (ajout seulement) ; catégories `schematic` (39), `schematic_layout` (13), `schematic_batch` (6) parcourues : aucun outil ne supprime un NC |
| property / footprint | `set_schematic_component_property`, `edit_schematic_component` (champs, pas les attributs `in_bom`/`exclude_from_sim`) ; **`set_footprint_type(exclude_from_bom)`** côté PCB (essayé, voir JP2) |
| via, free | `modify_trace` (layer, net, width), `add_via` : aucun paramètre « free » ni « teardrops » |
| rule | `set_design_rules` (schéma fermé, sans les minimums du Board Setup) → exception (a) |

### Corrections

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| V1-06 Board Setup | CORRIGÉ (exception a) | `rules` : min_hole_clearance 0,25 → 0,35 ; min_hole_to_hole 0,25 → 0,5 ; min_text_height 0,8 → 1,0 ; min_text_thickness 0,08 → 0,15 ; min_silk_clearance 0 → 0,15 ; `defaults` : silk_line_width 0,1 → 0,15 ; silk_text_thickness 0,1 → 0,15 ; silk_text_size_h/v 1,0 (déjà ≥ 1,0, inchangés) | `pro_board_setup.py` : diff des clés = 7 clés exactement, 672 LF conservées, 16 609 → 16 611 o, SHA `5BCE63E8…F6E2` ; test sur copie (`finition\test_pro\`) : même SHA, 2e passage « rien à changer », refus code 2 avec un `.lck`. **FAIT : le MCP réécrit le `.kicad_pro` avec les anciennes valeurs à la 1re mutation PCB** (SHA revenu à `86449FB3…` après le lot 1, sans message) : le script a été relancé après chaque `close_project` (3 fois, sauvegardes `board_setup_avant`, `_2`, `_3`). Valeurs relues à la fin (`004_fin_pro_diff.py` GEN → projet : 7 clés Board Setup + 3 clés de classe Default, rien d'autre). |
| Sérigraphie révélée par `min_silk_clearance` 0,15 (simulation sur copie `sim_pro\` : DRC 11 → 43, 32 `silk_overlap` nouveaux) | CORRIGÉ pour 12 + V1-02 ; À FAIRE À LA MAIN pour 20 | ALARM 9b34f3ef ↔ repère broche 1 de U3 0,0623 (×2) ; réf. D1, D3–D7 ↔ leur contour 0,0598 (×6) ; R10 ↔ R11 0,1262 ; J9 ↔ son contour 0,1098 ; J11 ↔ son contour 0,1098 et 0,1204 → 0 | `update_graphic` ALARM (132,54 ; 73,40) → (132,59 ; 73,28) (boîte 130,13–135,05) ; `move_footprint_text` : D1/D3/D5/D6/D7 x 144,70 → 144,80, D4 → 144,86 (2e essai : 0,1122 à 144,80), R10 (136,4 ; 67,0) → (136,4 ; 67,13) (2e essai : 0,149999 à 67,10), J9 (158,8 ; 74,9) → (158,8 ; 74,97), J11 (175,2 ; 74,9) → (175,15 ; 74,97). DRC (Board Setup appliqué) : 33 → 20 `silk_overlap`. |
| 20 `silk_overlap` entre LED voisines | À FAIRE À LA MAIN (ou accepté) | 20 inchangés, 0,0100 mm : traits du contour `00_Led:LED_SMD_1206_3216Metric_Pad1.42x1.75mm_HandSolder` (± 1,135 mm, largeur 0,12) de D1, D3–D7 posées au pas de 2,4 mm (x 139,9–143,96 ; y 69,7–81,7) | aucun outil sur les `fp_line` d'une empreinte ; déplacer les LED = re-routage (interdit) ; sans effet de fabrication (deux traits qui se touchent presque). Correction possible : raccourcir le contour de 0,07 mm dans la bibliothèque puis mettre à jour les 6 empreintes. |
| V1-02 légende JP1 / étiquette VDD de TP2 | CORRIGÉ (1er essai refusé, 2e retenu) | e5ca5ab0 « 1/2 : 5V EXT / 2/3 : 5V BUS » (144,4 ; 106,7), boîte 144,40–155,32 × 103,49–106,97 → « EXT » (144,45 ; 107,0), boîte 144,45–147,47 × 105,40–107,27 (centre 145,96 ≈ JP1.1 x 146,0) + nouveau « BUS » 296429d4 F.SilkS 1,0/0,2 centré (151,08 ; 106,336) (≈ JP1.3 x 151,08) ; 1 `silk_overlap` + 1 `silk_over_copper` 0,1358 → 0 | 1er essai « 1-2 EXT 2-3 BUS » sur une ligne : boîte MCP 144,00–158,59 (14,59 mm) > place libre mesurée 143,75 (F1) – 155,41 (C6) = 11,66 mm → refait. Bande libre utilisée : y 105,25 (TP2) – 107,47 (JP1). Sens conservé : cavalier côté EXT (1-2) ou côté BUS (2-3) ; « 1 2 3 » reste sous les broches. JP1 (empreinte, champs, brochage) non touché (diff). Rotation de TP2 écartée : à 90° / 270° l'étiquette cuivre tomberait sur la piste VDD d33603ab / 57741945 (x 148,2), à 180° à 0,25 mm de F1.2. |
| V1-06 JP2 `in_bom` / `exclude_from_sim` | À FAIRE À LA MAIN (essai MCP fait, annulé) | `set_footprint_type(JP2, exclude_from_bom=true)` : attribut PCB écrit, mais DRC parité 0 → **1 `footprint_symbol_mismatch`** (« 'Exclure de la liste du matériel' diffèrent ») ; remis à `false` : attr = état de départ (`exclude_from_pos_files allow_soldermask_bridges`, diff série : 0 changement d'attr), parité 0 | le symbole (`in_bom yes`, `exclude_from_sim no`) n'a aucun outil MCP ; il faut le faire au schéma puis « Mettre à jour le PCB ». |
| V1-06 NC f563926a (004-A02) | À FAIRE À LA MAIN | inchangé, 1 avertissement ERC | aucun outil (tableau ci-dessus) |
| V1-01 gouttes et remplissage | CORRIGÉ (exception b) | voir ci-dessous | — |
| V1-05 15 vias `(free yes)` | À FAIRE À LA MAIN | 15 vias libres, 0 bloc `teardrops` → inchangé ; après régénération : 0 goutte sur ces 15 vias (KiCad ne les génère pas) | aucun outil (tableau ci-dessus) |
| V1-03, V1-04 | CORRIGÉ (texte de ce fichier) | voir S2 (trou–cuivre) et S3 (easter eggs) | — |

### Gouttes et remplissage (exception b), en dernier (FAITS)
- Après la dernière mutation MCP : `close_project(save=false)` ; Board Setup réappliqué ; copie du projet (sans sauvegardes) dans `gouttes\copie\004_Contrôleur_Direction\` (PCB SHA `40E45460…4AE7` = projet).
- Sur la COPIE seulement : `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8 ; `.kicad_dru` et `.kicad_pro` du projet dans la copie) : 29 violations, 0 non connecté, 0 parité, « PCB sauvegardé ».
- `diff_pcb.py` projet → copie : **seul type changé `zone_goutte`** 176 → 156 (+108 −128 ~23 contours) ; remplissages changés (non listés par l'outil, attendu) ; 0 autre objet. CRLF conservées (26 939, 0 LF seule).
- `004_fin_gouttes.py` (même méthode que la vérification 1) : avant 176 gouttes, 82 ancrées avec piste, **53 pour des vias Ø 0,6**, **36 sans ancrage**, 5 sans piste ; après **156**, 140 ancrées, **0** pour Ø 0,6, **15 sans ancrage** (12 VDD F.Cu, 2 DB0, 1 B ; étalonnage GEN : 12 = bruit de méthode), 1 sans piste (OSC1 Y1.1, bruit déjà présent sur GEN). Ancrages perdus : 1 (via A 1a768093, un via MCP libre dont l'« ancrage » avant était une ancienne goutte périmée de 8a52ad19) ; gagnés : 33 (les 31 vias agrandis sur place + R5.1, R5.2).
- Copie : netcompare 0 (52/52/165/58) ; `drc_copie.py` projet : canari OUI 46/46, 29 avertissements, 0 erreur, 0 non connecté, parité 0 ; JLC : 29, 0 cuivre/perçage ; `004_drc_compare.py` lot 2 ↔ copie : 0 seulement A, 0 seulement B, 0 description changée.
- Appliqué : sauvegarde `_sauvegarde_2026-12-16_avant_gouttes` vérifiée, puis `Copy-Item` du seul `.kicad_pcb` de la copie sur celui du projet : SHA `40E45460…4AE7` → **`831FB3DCECD369E1A43D4AB474159C67F40C495D612469DF94849F8503C56582`** (931 707 o) = copie. `--save-board` jamais lancé sur le fichier du projet. Aucune mutation MCP après.

### Contrôle final (FAITS, `finition\fin\`, fichiers du projet)
- **netcompare** : 0 différence (52 composants, 52 empreintes, 165 pastilles, 58 nets).
- **ERC** kicad-cli : 0 erreur, 5 avertissements = 3 `lib_symbol_mismatch` (#FLG01, #FLG02, JP2 ; à la main) + 1 `multiple_net_names` VDD/+5V (voulu) + 1 `no_connect_connected` R12.1 / NC f563926a (004-A02, à la main).
- **DRC** (`drc_copie.py`, `.kicad_dru` du projet + Board Setup, canari OUI 46/46, `--refill-zones`, parité) : **0 erreur, 0 non connecté, parité 0, 29 avertissements** = 9 `silk_over_copper` (004-C02, contours F1/F2/D2 à 0,090–0,094 mm, bibliothèque, à la main, JLC rogne) + 20 `silk_overlap` (contours de LED voisines à 0,010 mm, bibliothèque, à la main). 0 `hole_clearance`, 0 `hole_to_hole`, 0 `text_height`, 0 `text_thickness` avec les nouveaux minimums.
- **DRC `audit_JLC.kicad_dru`** : canari OUI, 29 avertissements de sérigraphie, **0 violation cuivre/perçage**, 0 non connecté.
- **DRC sans `--refill-zones`** (copie, `fin\sans_refill_drc.json`) ↔ avec : 0 seulement A, 0 seulement B, 0 description changée → remplissage enregistré à jour.
- **pcbcheck** : 15 violations (4 bornier, 5 RJ12 0,40, 5 étiquettes cuivre TP 1,4, 1 agrégée traits < 0,15) ; **pcbcheck_derog : 15 couvertes, 0 non couverte, code 0** ; brochage RJ12 J9/J11 inchangé (1/6 BUS_12V, 2/5 GND, 3 A, 4 B).
- **diff_pcb (série `avant_finition` → fin)** : footprint ~9 (champs Référence D1, D3–D7, R10, J9, J11), gr_text +1 (« BUS ») ~2 (ALARM position ; e5ca5ab0 texte + position), zone_goutte 176 → 156 ; rien d'autre (JP1, JP2, cuivre, vias : 0).
- **diff_pcb (GÉNÉRALE → fin)** (`fin\diff_pcb_generale.txt/.json`) : footprint 46 → 52 (+6 ~13), gr_text 27 → 29 (+8 −6 ~7), segment 234 → 243 (+46 −37 ~5), via 45 → 46 (+15 −14 ~31), zone_goutte 176 → 156 (+108 −128 ~23) : la liste de S3 + les changements de cette étape.
- **diff_sch (GÉNÉRALE → fin)** : identique à S3 (+20 / −2 / ~2) ; schéma non modifié dans cette étape (SHA `4731296E…ABA`).
- **SHA-256 fin** (`fin\sha256_fin.txt`, 0 `.lck`) : pcb `831FB3DCECD369E1A43D4AB474159C67F40C495D612469DF94849F8503C56582` (931 707 o) ; pro `5BCE63E8B5F6E50421922CFB6A23DE1AC40747A199E822C93BECE7BD31F6F6E2` (16 611 o) ; sch `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` ; dru `2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB` ; fp-lib-table `8DA330FA…0155` ; sym-lib-table `7B128F0A…6D67` ; `.kicad_prl` et `_drc_violations.json` = sauvegarde générale.

### HYPOTHÈSES
- H1 : le MCP garde en mémoire les réglages de projet lus à l'ouverture précédente de cette carte et les réécrit à chaque mutation (observé : 2 fois sur 2) ; le Board Setup doit donc toujours être appliqué **après** la dernière mutation MCP et `close_project`, puis relu.
- H2 : les 15 vias `(free yes)` n'ont pas de goutte parce qu'ils n'ont pas de bloc `teardrops` (gouttes désactivées par via) ; « via libre » ne change pas la connectivité ici (netcompare 0, 0 non connecté).
- H3 : la légende « EXT » / « BUS » au-dessus des broches 1 et 3 se lit comme l'ancienne (cavalier vers EXT = 1-2 = 5 V externe, vers BUS = 2-3 = 5 V du bus) ; le mot « 5V » a été retiré faute de place (11,66 mm disponibles).

### RECOMMANDATIONS
- Fabrication (A15) : Gerber depuis le PCB de SHA `831FB3DC…6582` ; 101 trous attendus.
- À la main, dans une seule session KiCad (liste dans `A_FAIRE_A_LA_MAIN.md`, carte 004) : NC f563926a ; JP2 exclu de BOM et de simulation puis « Mettre à jour le PCB » ; symboles depuis la librairie ; 15 vias « libres » + gouttes ; contours de LED et de F1/F2/D2 (ou accepter). Ensuite relancer : `drc_copie.py` (projet + JLC), netcompare, `pcbcheck_derog.py`, et vérifier que le Board Setup est toujours dans le `.kicad_pro`.

## Étape 5 — FABRICATION (agent fabrication, sans MCP, 16.12.2026, 18:39–18:58)

Aucun outil `mcp__kicad__*` ; schéma, PCB et `.kicad_pro` non modifiés (8/8 SHA du projet identiques avant et après, 0 `.lck`). Exports depuis des **copies** (`fabrication_2026-12-16\copie_ascii\`, `copie_orig\`, même SHA `831FB3DC…6582`). Options kicad-cli lues dans `--help` (10.0.8) : `pcb export gerbers`, `drill`, `pdf`, `pos`, `sch export bom`.

- **004-A15 CORRIGÉ** : `Documents\Gerber_JLC\2026-12-16\` — `gerber\` (7 Gerbers X2 + netlist, Protel, 4.6 mm, masque soustrait de la sérigraphie ; PTH.drl 91 trous + NPTH.drl 10 trous, Excellon mm décimal, origine absolue, oblongs en mode alterné : 0 oblong), `004_Controleur_Direction_Gerber_JLC_2026-12-16.zip` (9 fichiers ASCII, 171 937 o, SHA `600E9189…7A6D`, contenu = sources), `LISEZMOI.txt` (carte, trous, couches, options JLC recommandées), `controle\` (rapport et cartes de perçage, `controle_gerber.json`, 8 PNG). Contrôles : contour Gerber 100,0 × 54,0 mm = pcbcheck (écart 0) ; trous 46 + 45 + 10 = 101 = pcbcheck ; dates Gerber 18:40:24 > PCB 18:24:49 ; export ASCII ↔ export au nom d'origine : seules 6 lignes d'en-tête (date, nom) diffèrent.
- **004-A14 CORRIGÉ** : `Documents\BOM\004_Liste_Composants.xlsx` par `bom_xlsx.py` ; `004\bom_fournisseurs.json` : état « FINALE », remarque JP2 (sauvegarde : `fabrication_2026-12-16\bom_fournisseurs_avant_fabrication.json`). 52 réf., 26 lignes + 2 accessoires ; statuts : 20 À CHOISIR, 5 NON VÉRIFIÉ (codes Farnell 2518832, 2848984, 3515970, 7277733, 9695915 ; aucun nouvel essai Farnell), 1 stock école (F1), 2 SANS ACHAT (JP2, U4) ; prix connus 18,05 CHF (U2 6,72 + U5 11,33) ; relecture 52/52.
- **Implantation** : `Documents\Implantation\004_Controleur_Direction_Implantation_face_avant.pdf` (3 pages A4 paysage : références 2,5:1, valeurs 2,5:1, détail 5:1 de la zone x 108–152 / y 62–96 avec table de 25 composants ; échelle contrôlée dans le PDF : contour 100,00 × 54,00 mm) ; `004_Controleur_Direction_Liste_montage.xlsx` / `.pdf` (52 réf. triées par valeur, 12 polarisées ; JP2 ajouté hors fichier de position). Polarités vérifiées sur les nets des pastilles : D1/D3 pastille 1 = GND (cathode), D2 pastille 1 = BUS_12V_F (cathode), C6/C7 pastille 1 = VDD / BUS_12V_F (+), U5 pastille 1 rectangulaire = BUS_12V_F (Vin).
- Scripts nouveaux (py_compile 0, pyflakes 0, exécutés code 0) : `004_fab_gerber_controle.py`, `004_fab_percage_png.py`, `004_fab_liste_montage.py`, `004_fab_implantation_pdf.py`. Outil de rendu Gerber : pygerber 2.4.3 (PyPI) dans `scripts\venv_gerber` (rien n'était installé).
- Limites (FAITS) : sur la page des valeurs, les valeurs de bibliothèque se chevauchent dans la colonne des LED et près de U3/R1 (positions des champs dans le PCB, non modifiables ici) → page de détail + liste de montage. Trait de contour 0,10 mm (JLC suggère 0,15 [ORD]) : sans effet, non modifié.

## Étape ARRONDIS — coins arrondis concentriques aux trous M3 (16.12.2026, 20:38–20:45)

Demande de Nathanaël (16.12, 19:22) : « que tous mes PCB aient des coins arrondis alignés avec les trous pour les vis ». Fichiers : `COORD\004\correction_2026-12-16\arrondis\` (`mesures_avant.json`, `test\` + `test_controle\` = essai complet sur copie, `fin\`, `kicad_pro_reecrit_par_MCP_86449FB3.kicad_pro`). Nouveau script (lecture seule, commun aux 4 cartes ; py_compile 0, pyflakes 0, exécuté code 0) : `scripts\arrondis_coins.py --pcb <pcb> [--fenetre 10] [--json]` (contour Edge.Cuts, trous des coins, dx/dy, rayon et centre d'arc selon la règle du chef de projet, distance de chaque objet au bord actuel et au futur bord arrondi).

### Contrôles de départ (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE » ; aucune sauvegarde `avant_arrondis` ; PCB `831FB3DC…6582` = fin de FINITION ⇒ étape jamais commencée, rien à reprendre.
- `*.lck` : 0 (avant la sauvegarde, avant l'essai, avant l'écriture réelle, à la fin). `JETON_MCP.txt` : « 004 / Etape ARRONDIS … début 20:38 ». `get_backend_state` : aucune carte ; après `open_project` du vrai `.kicad_pro` : vrai `004_Contrôleur_Direction.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_arrondis\` : 26 fichiers, 1 374 479 o = source, 0 SHA-256 différent.
- État de départ = fin de FINITION (mêmes SHA) : DRC de référence `finition\fin\drc_projet\projet_drc.json` (29 avertissements, 0 erreur).

### Mesures (FAITS : fichier + `list_graphics("Edge.Cuts")` + `get_pads`, concordants)
- Contour avant : 4 `gr_line` Edge.Cuts, trait 0,10 mm : fd91d1ee (100 ; 60)–(200 ; 60), f81ad7c2 (100 ; 114)–(100 ; 60), 85d29561 (200 ; 60)–(200 ; 114), 33ddf5b7 (200 ; 114)–(100 ; 114) ⇒ 100,0 × 54,0 mm.
- Trous : 4 × `00_Mecanic:Spacer_M3x10mm`, empreintes non tournées, pastille `np_thru_hole` 3,2 / perçage 3,2 au centre de l'empreinte (`get_pads` : mêmes centres).

| Coin | Trou (centre) | dx | dy | Rayon | Centre de l'arc | Écart arc–trou | Verdict |
|---|---|---|---|---|---|---|---|
| haut-gauche (100 ; 60) | M3x1 (105,000 ; 65,000) | 5,000 | 5,000 | 5,00 | (105,000 ; 65,000) | 0,0000 mm | concentrique exact |
| haut-droit (200 ; 60) | M3x2 (195,000 ; 65,000) | 5,000 | 5,000 | 5,00 | (195,000 ; 65,000) | 0,0000 mm | concentrique exact |
| bas-gauche (100 ; 114) | M3x3 (105,000 ; 109,000) | 5,000 | 5,000 | 5,00 | (105,000 ; 109,000) | 0,0000 mm | concentrique exact |
| bas-droit (200 ; 114) | M3x4 (195,000 ; 109,000) | 5,000 | 5,000 | 5,00 | (195,000 ; 109,000) | 0,0000 mm | concentrique exact |

- Autour des coins (fenêtre 10 mm, `arrondis_coins.py`, distance au futur bord, demi-trait compris) : bord du trou M3 → bord 3,40 mm (inchangé) ; sérigraphie la plus proche = hexagone de l'entretoise (B.SilkS) 1,725 mm (2,150 avant, perte 0,425 sur le côté du coin) ; courtyard le plus proche en zone de coin = cercle B.CrtYd R 3,5 de l'entretoise 1,475 mm (inchangé) ; J4/J2 (courtyard 0,975, sérigraphie 1,14) et textes BACNAT / identification (3,20 / 4,35) hors des zones retirées (perte 0) ; pistes : la plus proche à 6,565 mm (coin bas-droit, perte 0) ; aucune pastille, via ni piste dans les 4 zones retirées ; texte F.Fab (non fabriqué) 1,311 mm. Le débordement de J1 sur le bord gauche (courtyard −4,525) est sur la partie droite du bord, pas dans un coin (perte 0).
- Contrôle point par point (52 885 points d'objets) sur l'état avant : seuls les remplissages des zones GND 029232af (F.Cu) et ad1659c7 (B.Cu) passaient sous 0,5 mm du futur bord (−1,307 mm, 34 points) ⇒ à re-remplir ; rien d'autre.

### Corrections

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| ARR-1 contour arrondi R 5 concentrique | CORRIGÉ (1er essai) | 4 `gr_line` rectangulaires → 4 `gr_line` (100 ; 109)–(100 ; 65), (105 ; 60)–(195 ; 60), (200 ; 65)–(200 ; 109), (195 ; 114)–(105 ; 114) + 4 `gr_arc` (100 ; 65)/(101,464466 ; 61,464466)/(105 ; 60), (195 ; 60)/(198,535534 ; 61,464466)/(200 ; 65), (200 ; 109)/(198,535534 ; 112,535534)/(195 ; 114), (105 ; 114)/(101,464466 ; 112,535534)/(100 ; 109) ; milieu d'arc à 5,0000 mm du trou | `replace_board_outline(shape="rounded_rectangle", x 100, y 60, width 100, height 54, cornerRadius 5, unit mm)` : « removed 4 old item(s) » ; uuid neufs 8f80516e, 1b460367, 9cd3f198, 0f078fe7 (lignes), 574afe87, 53e59226, 6b8e2afc, f86ebe56 (arcs). Essai identique d'abord sur copie (`arrondis\test\`) : même résultat, DRC 29 = 29. |
| ARR-2 trait du contour | CORRIGÉ | 0 (valeur écrite par `replace_board_outline`) → 0,15 mm sur les 8 éléments (JLC [ORD] ; 0,10 avant l'étape) | 8 × `update_graphic(uuid, width=0.15)` en un lot : réponses `width 0.15` ; `diff_pcb` : 8 × `w=0.15`. |
| ARR-3 remplissage | CORRIGÉ | zones GND à −1,307 mm du futur bord → 0,5006 mm du bord arrondi (min sur les zones de coin) | `refill_zones` : 158 zones ; gouttes (`zone_goutte`) 156 → 156, inchangées (diff). |
| ARR-4 effet de bord du MCP sur le `.kicad_pro` | CORRIGÉ (restauration de la sauvegarde de série) | à la 1re mutation, le MCP a réécrit le Board Setup avec les anciennes valeurs : `5BCE63E8…F6E2` → `86449FB3…4F7E` (7 clés exactement, `004_fin_pro_diff.py` : min_hole_clearance 0,35 → 0,25, min_hole_to_hole 0,5 → 0,25, min_silk_clearance 0,15 → 0, min_text_height 1,0 → 0,8, min_text_thickness 0,15 → 0,08, silk_line_width et silk_text_thickness 0,15 → 0,1) → `.kicad_pro` de la sauvegarde `avant_arrondis` recopié après `close_project(save=false)` et 0 `.lck` : SHA `5BCE63E8…F6E2` (16 611 o) = fin de FINITION | version réécrite conservée : `arrondis\kicad_pro_reecrit_par_MCP_86449FB3.kicad_pro`. FAIT nouveau : sur la copie d'essai (autre chemin), le `.kicad_pro` n'a PAS été réécrit (SHA inchangé) ; H1 de FINITION se précise : le MCP réécrit des réglages mémorisés pour le chemin du vrai projet. |

### Contrôle final (FAITS, `arrondis\fin\`, fichiers du projet)
- **diff_pcb (série `avant_arrondis` → fin)** (`fin\diff_pcb_serie.txt/.json`) : gr_arc 0 → 4 (+4), gr_line 4 → 4 (+4 −4) ; **rien d'autre** (0 empreinte, 0 piste, 0 via, 0 texte, 0 zone_goutte ; remplissages changés, non listés par l'outil, attendu). CRLF conservées (27 140, 0 LF seule). 931 707 → 949 921 o (remplissage le long des arcs).
- **diff_sch** : 0 / 0 / 0 (schéma non touché, SHA `4731296E…ABA`).
- **pcbcheck** : contour `present`, 100,0 × 54,0 mm (xmin 100, ymin 60, xmax 200, ymax 114), primitives {line 4, arc 4}, **extrémités non appariées 0, contour fermé True**, `rectangle_axes` False (attendu) ; 15 violations (mêmes 4 types qu'en FINITION) ; **pcbcheck_derog : code 0, tout couvert**. Brochage RJ12 J9/J11 inchangé.
- **netcompare** : 0 différence (52 composants, 52 empreintes, 165 pastilles, 58 nets).
- **DRC `drc_copie.py` (`.kicad_dru` du projet + Board Setup restauré, canari OUI 46/46, `--refill-zones`, parité)** : **0 erreur, 0 non connecté, parité 0, 29 avertissements** (9 `silk_over_copper` + 20 `silk_overlap`, les mêmes qu'en FINITION) ; **0 `copper_edge_clearance`, 0 `silk_edge_clearance`, 0 `courtyards_overlap`/`invalid_outline`**. `004_drc_compare.py` FINITION ↔ ARRONDIS : 0 seulement A, 0 seulement B, 0 description changée.
- **DRC `audit_JLC.kicad_dru`** : canari OUI 46/46, 29 avertissements de sérigraphie, 0 cuivre/perçage, 0 non connecté ; comparaison FINITION ↔ ARRONDIS : 0 / 0 / 0.
- **ERC** : 5 avertissements, 0 erreur (inchangé : 3 `lib_symbol_mismatch`, 1 `multiple_net_names`, 1 `no_connect_connected`).
- Contrôle point par point sur le fichier final (53 515 points) : distance minimale au nouveau bord des objets situés en zone de coin : cuivre (remplissage) 0,5006 ; courtyard 1,475 ; sérigraphie 1,725 ; trou NPTH 3,40 ; **0 objet à < 0,5 mm**.
- `get_backend_state` final (après `close_project(save=false)`, `is_dirty` false avant) : `loadedProject false`, `loadedBoard false`, « swig backend; no board loaded ».
- **SHA-256 fin** (`fin\sha256_fin.txt`, 0 `.lck`) : pcb **`664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7`** (949 921 o) ; pro `5BCE63E8B5F6E50421922CFB6A23DE1AC40747A199E822C93BECE7BD31F6F6E2` (16 611 o) ; sch `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` ; dru `2386A195…36FB` ; fp-lib-table `8DA330FA…0155` ; sym-lib-table `7B128F0A…6D67` ; `.kicad_prl` `CFAE4520…AA81` et `_drc_violations.json` `0470871A…2F6D` non touchés.

### HYPOTHÈSES
- H1 : `replace_board_outline` écrit un trait de 0 (largeur par défaut de KiCad au tracé) ; d'où les 8 `update_graphic(width)`.
- H2 : les gouttes ne dépendent pas du contour (aucune n'est près d'un coin) ; l'étape FIN les régénère de toute façon.

### RECOMMANDATIONS
- **Étape FIN** (suivante) : régénérer gouttes et remplissage (exception b) à partir du PCB `664503B6…E3D7` ; réappliquer et relire le Board Setup **après** la dernière mutation MCP (ici restauré à `5BCE63E8`, mais `min_track_width` 0,381 reste à ajouter, voir `ETAT_REPRISE.md`).
- **Fabrication** : les Gerbers, l'implantation et le zip du 16.12 18:40 (`Documents\Gerber_JLC\2026-12-16\`, contour rectangulaire) sont **périmés** : à refaire depuis le PCB final ; regarder le Gerber Edge.Cuts (4 arcs R 5) ; LISEZMOI : « 100,0 × 54,0 mm, coins arrondis R 5 mm centrés sur les trous M3 ».
- Option non appliquée (sans objet ici) : aucun coin n'a dx ≠ dy, aucune réduction de carte n'est à proposer.

## Étape FINITION n° 2 — après ARRONDIS : Board Setup `min_track_width`, gouttes et remplissage, contrôle final (16.12.2026, 20:53–20:58)

Fichiers : `COORD\004\correction_2026-12-16\finition_2\` (`test_pro\`, `board_setup_avant\`, `fin\`) et `…\gouttes_2\` (`copie\`, `copie_drc_save.json`, `diff_projet_copie.*`, `gouttes_compare.*`). Aucune mutation MCP dans cette étape (aucun outil MCP n'était utile, voir la recherche) : le `.kicad_pro` n'a donc pas pu être réécrit par le MCP.

### Contrôles de départ et reprise (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE » (003 ARRONDIS fini à 20:51) ; aucune sauvegarde `avant_finition_2` ; SHA des 8 fichiers du projet = fin d'ARRONDIS (pcb `664503B6…E3D7`, pro `5BCE63E8…F6E2`) ⇒ étape jamais commencée, rien à reprendre.
- `*.lck` : 0 (au début, avant l'écriture du `.kicad_pro`, à la fin). `JETON_MCP.txt` : « 004 / Etape FIN (finition apres ARRONDIS) debut 20:53 ». `get_backend_state` : aucune carte chargée ; `close_project(save=false)` avant le Board Setup : « No project was loaded ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_finition_2\` (le nom `avant_finition` existe déjà depuis 18:16) : 26 fichiers, 1 392 693 o = source, 0 SHA-256 différent.

### Recherche d'outils MCP pour les points « à la main » (FAITS, `search_tools` + schémas lus)
| Mot-clé | Résultat |
|---|---|
| exclude, attribute, teardrop, silk, simulation | 0 outil |
| bom | 20 outils d'export seulement |
| dnp | 5 outils de variantes ; `set_component_variant` (schéma lu) = DNP et champs **par variante**, pas `in_bom` / `exclude_from_sim` |
| no_connect | `add_no_connect`, `batch_add_no_connects` (ajout seulement) ; `delete_schematic_wire` (schéma lu) = segment de fil par coordonnées, pas un NC ; `delete_schematic_component` = symbole par référence |
| free, via | autoroute (4) ; `modify_trace` (layer, net, width), `add_via` (net, position, viaType) : aucun paramètre « free » ni « teardrops » |
| symbol | `update_symbol_from_library` (déjà essayé le 16.12 : sans effet sur `lib_symbol_mismatch`) |
| footprint, delete, zone | `set_footprint_type(exclude_from_bom)` côté PCB seulement (essai de FIN : 1 `footprint_symbol_mismatch`) ; rien sur les `fp_line` |
| rule | `set_design_rules` **a** un `minTrackWidth`, mais c'est une mutation MCP, et le MCP réécrit le Board Setup avec les anciennes valeurs à la 1re mutation (FAIT 3 fois) ⇒ exception (a) retenue |

⇒ 004-A02 (NC f563926a), JP2 `in_bom` / `exclude_from_sim`, 3 `lib_symbol_mismatch`, 15 vias `free` sans goutte, 9 + 20 avertissements de sérigraphie de bibliothèque : **restent À FAIRE À LA MAIN** (inchangés).

### Corrections
| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| FIN2-1 `min_track_width` (R04, 003-A01) | CORRIGÉ (exception a) | `board.design_settings.rules.min_track_width` 0,2 → **0,381** ; les 7 autres clés étaient déjà aux cibles | `scripts\pro_board_setup.py` complété d'une ligne (`('rules', 'min_track_width', 0.381, False)`, commun aux 4 cartes) ; py_compile 0, pyflakes 0 ; test sur copie (`finition_2\test_pro\`) : `--essai` 1 clé, refus code 2 avec un `.lck`, écriture, 2e passage « rien à changer » ; projet : diff = 1 clé exactement, 672 LF conservées, 16 611 → 16 613 o, SHA `5BCE63E8…F6E2` → `F9F60A16…F30B` (= copie de test) ; sauvegarde `finition_2\board_setup_avant\`. Diff GÉNÉRALE → projet : 8 clés Board Setup + 3 clés de classe Default, rien d'autre. Relu à la fin : 0,381 / 0,35 / 0,5 / 1,0 / 0,15 / 0,15 ; défauts 0,15 / 0,15 / 1,0 / 1,0. |
| FIN2-2 gouttes et remplissage après ARRONDIS (exception b) | CORRIGÉ : déjà à jour, **fichier du projet non remplacé** | copie `gouttes_2\copie\` (26 fichiers, PCB `664503B6…`) ; sur la COPIE : `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8) : 29 violations, 0 non connecté, 0 parité, « PCB sauvegardé », SHA `FB548E6A…6533`, 949 921 o (même taille) | `diff_pcb.py` projet → copie : **0 ajout, 0 retrait, 0 modifié** (zones de goutte comprises) ; comparaison des 158 blocs `(zone …)` en multiensemble (remplissage compris) : **identiques au caractère près**, 0 bloc seulement d'un côté ; texte hors zones identique ; seul l'ordre des blocs diffère (157 rangs) ; CRLF 27 140 des deux côtés. `004_fin_gouttes.py` : 156 → 156, ancrées 140 → 140, Ø 0,6 : 0 → 0, sans ancrage 15 → 15 (bruit de méthode, étalonné en FIN), ancrages perdus 0, gagnés 0. Choix : ne pas copier un fichier de même contenu (changer le SHA sans rien changer aurait périmé la fabrication refaite depuis `664503B6`). Aucune `--save-board` sur le projet. |

### Contrôle final (FAITS, `finition_2\fin\`, fichiers du projet)
- **netcompare** : 0 différence (52 composants, 52 empreintes, 165 pastilles, 58 nets).
- **ERC** kicad-cli : 0 erreur, 5 avertissements = 3 `lib_symbol_mismatch` (PWR_FLAG ×2, SolderJumper_2_Open) + 1 `multiple_net_names` VDD/+5V (voulu) + 1 `no_connect_connected` (004-A02) — tous à la main ou voulus.
- **DRC `drc_copie.py` (règles du projet, Board Setup avec `min_track_width` 0,381, canari OUI 46/46, `--refill-zones`, parité)** : **0 erreur, 0 non connecté, parité 0, 29 avertissements** = 9 `silk_over_copper` (004-C02, F1/F2/D2, U08, bibliothèque) + 20 `silk_overlap` (contours des LED D1, D3–D7 à 0,010 mm, bibliothèque). `004_drc_compare.py` ARRONDIS ↔ FIN2 : 0 seulement A, 0 seulement B, 0 description changée ⇒ `min_track_width` 0,381 n'ajoute rien (pistes min 0,40 mm).
- **DRC `audit_JLC.kicad_dru`** : canari OUI 46/46, 29 avertissements de sérigraphie, **0 cuivre/perçage**, 0 non connecté ; ARRONDIS ↔ FIN2 : 0 / 0 / 0.
- **DRC sans `--refill-zones`** (copie `fin\sans_refill\`, PCB inchangé) ↔ avec : 29 = 29, 0 seulement A, 0 seulement B, 0 description changée ⇒ remplissage enregistré à jour.
- **pcbcheck** : contour 100,00 × 54,00, fermé, {line 4, arc 4} ; pistes {0,4 : 5 ; 0,508 : 190 ; 1,27 : 48} ; vias {0,7/0,3 : 46}, min 1,046 mm ; trous 101 ; BACNAT True, NATBAC False ; RJ12 J9/J11 inchangés ; 15 violations ; **pcbcheck_derog : 15 couvertes, 0 non couverte, code 0**.
- **diff_pcb (série `avant_finition_2` → fin)** : 0 / 0 / 0 (PCB identique). **diff_pcb (GÉNÉRALE → fin)** (`fin\diff_pcb_generale.txt/.json`) : footprint 46 → 52 (+6 ~13), gr_arc 0 → 4, gr_line 4 → 4 (+4 −4), gr_text 27 → 29 (+8 −6 ~7), segment 234 → 243 (+46 −37 ~5), via 45 → 46 (+15 −14 ~31), zone_goutte 176 → 156 (+108 −128 ~23) = la liste de FINITION + ARRONDIS.
- **diff_sch (GÉNÉRALE → fin)** (`fin\diff_sch_generale.txt/.json`) : +20 / −2 / ~2, identique à S3 (schéma non touché depuis S1).
- **SHA-256 fin** (`fin\sha256_fin.txt`, 0 `.lck`) : pcb `664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7` (949 921 o, **inchangé**) ; pro **`F9F60A16735509CD511EC17EBDDC00C1E2C29C9A9464B8231949BE11E563F30B`** (16 613 o, seul fichier modifié) ; sch `4731296E…6C4ABA` ; dru `2386A195…36FB` ; fp-lib-table `8DA330FA…0155` ; sym-lib-table `7B128F0A…6D67` ; prl `CFAE4520…AA81` ; `_drc_violations.json` `0470871A…2F6D`.

### HYPOTHÈSES
- H1 : `refill_zones` du MCP (étape ARRONDIS) a déjà régénéré les gouttes et le remplissage comme kicad-cli : la régénération donne les mêmes 158 blocs. Seul l'ordre d'écriture des zones diffère entre les deux outils.
- H2 : `min_track_width` du Board Setup ne change pas les Gerbers (le `.kicad_dru` imposait déjà 0,381, et le PCB est inchangé).

### RECOMMANDATIONS
- Fabrication : Gerbers, zip et implantation depuis le PCB `664503B6…E3D7` (inchangé par cette étape) ; le `.kicad_pro` change, mais seulement par `min_track_width` (sans effet sur les sorties).
- Après toute retouche par le MCP ou dans KiCad : relancer `pro_board_setup.py`, KiCad et MCP fermés. Il doit répondre « rien à changer ».

## Étape 5 bis — FABRICATION n° 2 après ARRONDIS (agent fabrication, sans MCP, 16.12.2026, 21:06–21:25)

Réponse à l'écart V3-01 de la vérification n° 3. Aucun outil `mcp__kicad__*` ; schéma, PCB et `.kicad_pro` non modifiés. Travail : `COORD\004\fabrication_2026-12-16_v2\`.

### FAITS (avec source)
- **PCB contrôlé avant de commencer** : SHA-256 `664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7` = vérification n° 3 ; 0 `.lck`. **Fin** : 8/8 SHA du projet identiques à `verif_3\sha256_controle.txt` (`fabrication_2026-12-16_v2\sha256_projet_fin.txt`), 0 `.lck`.
- **Fichiers périmés déplacés, rien supprimé** : 38 fichiers (2 152 913 o) de `Documents\` (Gerber_JLC\2026-12-16\ entier, 3 fichiers d'Implantation\, BOM\004_Liste_Composants.xlsx) → `CE\_archives\2026-12-16\004_fabrication_avant_arrondis\Documents\…` (chemins relatifs gardés) ; contrôle SHA-256 : 38/38 identiques (`inventaire_avant_deplacement.csv`).
- **Exports** depuis `copie_ascii\004_Controleur_Direction.*` (même SHA ; PCB de la copie relu après export : inchangé). Options lues dans `--help` (kicad-cli 10.0.8) de `pcb export gerbers`, `drill`, `pdf`, `pos` et `sch export bom` ; commandes exactes dans `LISEZMOI.txt` § 5. Premier essai refusé par kicad-cli (code 1, « 1 argument(s) expected ») : la barre oblique finale de `-o "…\"` échappait le guillemet sous PowerShell 5.1 ; refait sans barre finale dans un dossier ASCII, puis copié.
- **004-A15 (Gerber)** : 7 Gerbers X2 (F.Cu 318 TO.N, B.Cu 117 TO.N), 4.6 mm, Protel, masque soustrait ; PTH.drl 91 + NPTH.drl 10 (Excellon, mm, décimal, absolu, oblongs « alternate » : 0 oblong) ; dates 21:08:07–21:08:08 > PCB 20:42:49. `004_fab_gerber_controle.py` : 0 échec (contour 100,0 × 54,0 = pcbcheck ; 101 = 46 + 45 + 10). `004_fab2_contour_arcs.py` (nouveau) : 8 éléments, 4 droites (90 / 44 / 90 / 44 mm) + 4 arcs de 90°, rayon 5,000, centres (105 ; 65), (195 ; 65), (105 ; 109), (195 ; 109) = trous NPTH Ø 3,20 (écart 0,000 mm), fermé. Masques : aucune ouverture Ø 0,7 (vias couverts). Par rapport au jeu de 18:40 (dates exclues) : masques, sérigraphies et perçages identiques (0 ligne), Edge.Cuts / F.Cu / B.Cu changés (38 / 441 / 423 lignes), ce qui est compatible avec H2 de FIN2 sans la prouver pour le cuivre.
- **Zip** `004_Controleur_Direction_Gerber_JLC_2026-12-16.zip` : 9 fichiers ASCII, 176 768 o, SHA-256 `C9D0B7304D21C2E7AA343C2A75BEF8720DB639E118B80DB400F910438DD11C1D` ; `004_fab2_zip_controle.py` (nouveau) : 9/9 identiques aux sources, testzip OK.
- **PNG** (`controle\png\`) : 7 rendus par pygerber 2.4.3 (`venv_gerber`) depuis les Gerbers + 1 perçage (`004_fab2_percage_png.py`, nouveau : contour à arcs ; l'ancien `004_fab_percage_png.py` trace les arcs en cordes). Les 8 regardés (description dans `LISEZMOI.txt` § 6).
- **Implantation** : `004_Controleur_Direction_Implantation_face_avant.pdf` (3 pages A4 paysage, 2,5:1, 2,5:1, 5:1 ; contour retrouvé dans le PDF : 100,00 × 54,00 mm, coins R 5) par `004_fab2_implantation_pdf.py` (nouveau : copie de `004_fab_implantation_pdf.py` + `--rayon`, car l'ancien cherchait des traits de 100 et 54 mm, qui n'existent plus) ; liste de montage `.xlsx` / `.pdf` (`004_fab_liste_montage.py`) : 52 réf., 12 polarisées, face avant seule ; positions identiques à 18:45 (0 ligne de différence dans `pos_both.csv`). 4 pages rendues en PNG (`rendus\`) et regardées : lisibles ; même limite qu'à 18:50 (valeurs de bibliothèque superposées dans la colonne des LED et près de U3/R1 sur la page 2, couvertes par la page 3 et la liste).
- **004-A14 (BOM)** : `bom_xlsx.py` sur le schéma final (SHA `4731296E…`, inchangé depuis la première fabrication) avec `004\bom_fournisseurs.json` **inchangé** (déjà « FINALE », TP1–TP5 et JP2 présents : `ajouts_presents` 6/6) : 52 réf., 26 lignes + 2 accessoires ; statuts 20 À CHOISIR, 5 NON VÉRIFIÉ (2518832, 2848984, 3515970, 7277733, 9695915), 1 stock école (F1 150 mA), 2 SANS ACHAT (JP2, U4) ; prix connus 18,05 CHF. Aucun nouvel essai Farnell.
- Scripts nouveaux (py_compile 0, pyflakes 0, exécutés code 0) : `004_fab2_contour_arcs.py`, `004_fab2_percage_png.py`, `004_fab2_zip_controle.py`, `004_fab2_implantation_pdf.py`, `004_fab2_relecture_xlsx.py`.

### HYPOTHÈSES
- H1 : les remplissages re-calculés par `--check-zones` à l'export sont ceux du fichier (vérification n° 3 : 544/544 blocs identiques après refill) ; non revérifié par un second export sans `--check-zones`.

### RECOMMANDATIONS
- Commande JLC : téléverser le zip de 21:08 (SHA `C9D0B730…1C1D`) et suivre `LISEZMOI.txt` § 7 ; sur « Confirm Production File », vérifier les 4 coins arrondis à l'aperçu.
- Toute retouche « à la main » du PCB change son SHA : refaire ce dossier (commandes dans `LISEZMOI.txt` § 5, scripts ci-dessus).

## Routage V2 (exigences du 16.12 22:55)

Exécuté le 17.12.2026 (12:22 à environ 13:00) par l'agent d'exécution du routage V2 (Sonnet, effort high), sous le jeton MCP, d'après le plan approuvé `004\routage_v2\PLAN_ROUTAGE_V2.json/.md` (simulation `r3_it4`). Fichiers de contrôle : `004\routage_v2\execution\` (un dossier par lot L1 à L10 : `angles.json`, `diff.json`, `drc\`), `004\routage_v2\gouttes\` (copie, DRC, contrôles), photos `execution\photos\`. Scripts nouveaux : `scripts\004_rv6_ctrl.ps1` (contrôle après chaque lot), `scripts\004_rv6_vias.py` (uuid des vias créés, lecture seule).

### FAITS : avant -> après (PCB du projet, fichier final)

| Mesure | Avant (16.12 22:55) | Après | Origine du 16.12 |
|---|---|---|---|
| segments | 243 | **234** | 234 |
| hors 45 deg | 23 (53,5 mm) | **0** | 0 |
| coudes aigus | 2 | **0** | 2 |
| coudes hors 45 deg | 16 | **0** | 0 |
| segments < 0,3 mm | 14 | 9 (tous d'origine) | 13 |
| vias | 46 | 44 | |
| DRC (dru du projet, canari 44/44) | 29 avertissements, 0 erreur | **29 avertissements identiques (9 silk_over_copper + 20 silk_overlap), 0 erreur, 0 non connecté, parité 0** ; `004_drc_compare` : 0 seulement avant, 0 seulement après, 0 changé | |
| DRC audit_JLC | 0 cuivre/perçage | 0 cuivre/perçage, mêmes 29 avertissements de sérigraphie | |
| DRC sans et avec `--refill-zones` | | identiques (29 / 0 non connecté) | |
| ERC | 5 avertissements | 5 avertissements (3 lib_symbol_mismatch, 1 multiple_net_names, 1 no_connect_connected), 0 erreur | |
| netcompare | 0 | **0 différence** (52 / 52 / 165 / 58) | |
| pcbcheck / pcbcheck_derog | 15 / 15 couvertes | 15 violations, 15 couvertes, **0 non couverte, code 0** ; D-004-04 garde ses 5 uuid (D-004-06 : 5/5) | |

Déroulé : 10 lots (L1 à L10) ; après chaque lot, `diff_pcb`, `angles_pistes`, `drc_copie` (dru du projet) : tous identiques au tableau du plan (segments 243, 242, 239, 237, 235, 235, 236, 236, 234, 234 ; hors 45 deg 20, 16, 16, 10, 8, 6, 4, 0, 0, 0 ; DRC 29 sauf 30 en L4 = `track_dangling` attendu, retiré en L5 ; 0 non connecté et 0 erreur à chaque lot). 11 vias créés par `add_via` (tous rendus en 0,6 puis passés à 0,7 / perçage 0,3 par `modify_trace` : conforme au plan). Aucun écart de résultat avec la simulation (voir § Écarts).

### Chaînes reprises (18)

R01 D7.1 -> via GND (145,0 ; 71,0) ; R02 D5.1 -> via GND (144,75 ; 75,75) ; R03 C4.2 (GND, horizontale y 69,25) ; R04 C1.2 -> via GND (132,45 ; 86,15) ; R05 U3.29 -> C3.2 ; R06 doublon GND `ad125e02` retiré ; R07 U2.5 (GND, horizontale y 81,35) ; R08 net A J9.3 -> U2.6 (14,18 -> 9,87 mm, 3 vias -> 1) ; R09 via A (158,6 ; 79,2) ; R11-R12 DIR (B.Cu y 82,3, 45 deg, via (154,7 ; 84,0), F.Cu y 84,0, 45 deg, x 163,0) ; R13 TX1 (via (134,65 ; 82,05)) ; R14 PEND+ (via (123,05 ; 75,25)) ; R15 LED_PEND (via (125,45 ; 75,75)) ; R16 TP3 ; R17 A J11.3 -> TP4 (18,00 -> 7,94 mm) ; R18 net B J9.4 -> U2.7 (17,05 -> 13,18 mm ; départ horizontal depuis le centre de J9.4, via (154,0 ; 78,865)) ; R20 quartz OSC1 (13,22 -> 10,00 mm ; vias (128,263 ; 94,0) et (128,263 ; 87,0)). Uuid retirés et créés : `plan_mcp_r3\appels_mcp_liste.md`. Largeurs et couches inchangées (0,508 ; 1,27 BUS_12V_F). Le routage d'origine propre n'est pas touché (BUS_12V autour de J9/J11, TX1, LED_PEND, OSC2).

### Points de test

TP3 déplacé de (172,35 ; 98,0) à (172,35 ; 102,0), liaison verticale de 4,0 mm (avant 5,5 mm) ; TP4 non déplacé, liaison reprise (J11.3 -> TP4 en B.Cu 7,94 mm, avant 18,00 mm) ; aucun TP retiré (les 5 sont requis, schéma inchangé, SHA `4731296E…4ABA`). Étiquette « B » de TP5 : **non déplacée** (voir A_FAIRE_A_LA_MAIN : le MCP ne sait déplacer que la 1re étiquette `${VALUE}` ; en déplacer une seule sépare le texte cuivre du texte sérigraphie ; décision du relecteur final : les deux ou aucune).

### Borniers (libellés ajoutés en F.SilkS, lisibles hors du corps du bornier, 1,0 / 0,15 minimum, titres 1,1 à 1,2 / 0,2) + peigne de séparation (5 polygones F.SilkS, `import_svg_logo` + `reload_board`)

- **DRIVER CL86T** (titre de l'ensemble J4 / J3) ; **J4 « RETOURS »** : J4.1 carré = ALM+ (ALARM+), J4.2 rond = PEND+ ; **J3 « COMMANDE »** : J3.1 carré = PUL- (PULSE-), J3.2 rond = DIR- (DIRECTION) ; **J2 « SORTIE 5V »** : J2.1 carré = +5V (VDD), J2.2 rond = GND (libellés GND / +5V existants conservés) ; **J10 « ENTREE 5V EXT »** : J10.1 carré = GND, J10.2 rond = 5V EXT, « DU WEIDMULLER KART », « PIN1=GND  PIN8=+5V » (note du schéma). Libellés vérifiés contre les pastilles et le schéma par le relecteur 2 et la relecture finale.
- **Non fait, volontairement** : lot L11 (ALM-, PEND-, PUL+ DIR+ sous J2 : hypothèse « anode commune du CL86T » non confirmée par Nathanaël). Le libellé de J2 reste « SORTIE 5V / GND / +5V ». Question 1 ci-dessous.
- Autres textes : « Tout droit ! » -> (108,0 ; 89,05) ; titre d'identification B.Cu / B.SilkS -> (174,8 ; 106,5), hors de la tête de vis M3 (miroir conservé).

### Écarts avec la simulation `r3_it4` (diff_pcb final / simulation)

Uniquement : (1) lot L11 non exécuté (3 textes ajoutés + 4 textes déplacés absents) ; (2) étiquettes de TP5 non déplacées (2 fp_text) ; (3) 2 segments dont une extrémité est à 1 nm de la valeur simulée (`route_trace` arrondit au nm : GND (132,449999 ; 86,15) et TX1 (133,199999 ; 80,6) ; aucun avertissement `track_dangling`, 0 non connecté) ; (4) gouttes régénérées (kicad-cli, ordre différent). Géométrie, vias, largeurs, couches, peigne : identiques à la simulation (peigne : barre x 178,65-178,75, traits y 69,0 / 79,95 / 91,65 / 104,0 de x 178,65 à 188,15, mesurés dans le fichier).

### Pièges rencontrés

- Le MCP a réécrit le `.kicad_pro` à la première mutation (Board Setup remis aux défauts : `min_track_width` 0,2, `min_hole_clearance` 0,25, `min_silk_clearance` 0,0, `min_text_height` 0,8...), ce qui retire les 20 avertissements `silk_overlap` du DRC (faux « 9 »). Les contrôles par lot ont donc été faits sur une copie dont le `.kicad_pro` est celui de la sauvegarde ; à la fin, `.kicad_pro` restauré depuis `_sauvegarde_2026-12-16_avant_routage_v2\` (SHA `F9F60A16…F30B`, identique à avant) ; `pro_board_setup.py --essai` : « Rien à changer ». Version écrite par le MCP gardée dans `004\routage_v2\execution\pro_mcp\`.
- `import_svg_logo` écrit le `.kicad_pcb` en LF seules ; le fichier final (copié depuis kicad-cli) est en CRLF.

### Gouttes et remplissage (exception autorisée, sur copie)

Copie `004\routage_v2\gouttes\copie\` ; `kicad-cli pcb drc --refill-zones --save-board` sur la COPIE ; diff_pcb projet -> copie : seulement `zone_goutte` (+95 -101 ~24), rien d'autre ; contrôles sur la copie (tableau ci-dessus) ; sauvegarde `_sauvegarde_2026-12-16_avant_gouttes_v2\` ; `Copy-Item` du `.kicad_pcb` vers le projet (SHA identiques). Jamais `--save-board` sur le projet. Les 11 nouveaux vias (comme 5 vias plus anciens, 16 en tout) n'ont toujours **pas de goutte** (« via libre » `(free yes)` créé par le MCP) : voir A_FAIRE_A_LA_MAIN.

### SHA-256 (fichiers du projet, final)

- `.kicad_pcb` : `2F9193359CB69268EE59EFC2952FF63C04C341803D34FAC4A3446EBDFC7C7384` (avant : `664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7`)
- `.kicad_sch` : `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` (inchangé)
- `.kicad_pro` : `F9F60A16735509CD511EC17EBDDC00C1E2C29C9A9464B8231949BE11E563F30B` (inchangé)
- Sauvegardes : `_sauvegarde_2026-12-16_avant_routage_v2\` (état avant), `_sauvegarde_2026-12-16_avant_gouttes_v2\` (PCB avant régénération). 0 `.lck`. `derogations.json` inchangé (aucune dérogation ne change).

### HYPOTHÈSES et RECOMMANDATIONS

- Terminaison R5 : le chemin devient J9 -> U2 -> J11 -> TP4 -> R5 (R5.2 -> U2.6 passe de 25,49 à 30,79 mm), topologie RS485 normale, à valider. Quartz : écart de longueur OSC1 / OSC2 de 5,2 mm (OSC1 plus courte), sans effet pour un quartz de quelques MHz, à valider.
- Les Gerbers, le plan d'implantation et la liste de montage du 16.12 (SHA PCB `664503B6…`) sont **périmés** ; Nathanaël a dit qu'il n'en fallait pas, mais à refaire avant toute commande.

### Questions pour Nathanaël

1. J2 : sur le CL86T, le +5V va-t-il sur PUL+ et DIR+, et le GND sur ALM- et PEND- (anode commune) ? Si oui, on ajoute les libellés (lot L11 prêt dans `plan_mcp_r3\`, avec le trait de séparation demandé par la relecture finale).
2. Terminaison R5 en bout de bus : acceptée ?
3. Titres « RETOURS » (J4), « COMMANDE » (J3), « SORTIE 5V » (J2), « ENTREE 5V EXT » (J10) : conviennent-ils ?
4. « Tout droit ! » (108,0 ; 89,05) : l'éloigner de la zone de J10 (vers y 86,5) ou le garder ?
5. Quartz : écart de longueur OSC1 / OSC2 de 5,2 mm accepté ?