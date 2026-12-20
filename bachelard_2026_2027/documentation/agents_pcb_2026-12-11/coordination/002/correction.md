# Correction carte 002 — 002_Contrôleur_MOTEUR — 2026-12-16

Fichiers de travail : `COORD\002\correction_2026-12-16\<étape>\`. Sauvegarde générale (jamais modifiée) : `CE\_sauvegardes\2026-12-16_1631_avant_corrections\002_Contrôleur_MOTEUR\…`. Plan exécuté : `correction_2026-12-16\preparation\PLAN_MCP.json` / `.md`, corrigé par `002\NOTE_CHEF_DE_PROJET.md` (qui prime).

## Tableau récapitulatif (mis à jour à chaque étape)

État à la fin de la FINITION (16.12.2026 21:45). PCB SHA-256 `8C527973…1C2C` (1 323 379 o), `.kicad_pro` `AB1C369D…C82A`. DRC 0 erreur, 0 non connecté, parité 0, 9 avertissements (002-C01) ; JLC 0 cuivre/perçage ; ERC 0 erreur ; netcompare 0 ; pcbcheck_derog code 0. Correction terminée ; vérification indépendante n° 1 faite (critères 1 à 9 remplis) ; **fabrication faite le 16.12 à 21:56–22:05** depuis ce même PCB (étape 5, voir la dernière section).

| ID | Statut | Avant → après (mesure) | Étape |
|---|---|---|---|
| 002-A01 `.kicad_dru` unifié | CORRIGÉ | Eurocircuits du 04.12 (2 058 o, `54967C72…65CA`) → `002_FINAL` = `UNIFIE_2026-12-16` (2 696 o, 0 CR, `2386A195…36FB`) ; canari OUI 78/78 | S1 |
| 002-A02 classe Default + Board Setup | CORRIGÉ (classe en S1 ; Board Setup par l'exception a en FINITION) | track_width 0,3 → 0,508 (clearance 0,3 et via 0,7/0,3 déjà en place) ; Board Setup 8 clés : min_track_width 0,2 → 0,381, min_hole_clearance 0,25 → 0,35, min_hole_to_hole 0,25 → 0,5, min_text 0,8/0,08 → 1,0/0,15, min_silk_clearance 0 → 0,15, silk_line_width et silk_text_thickness 0,1 → 0,15 ; `.kicad_pro` `E5DA6387` → `AB1C369D`, relu « rien à changer » à la fin | S1 + FIN |
| FIN-1 sérigraphie (`min_silk_clearance` 0,15) | CORRIGÉ | 10 `silk_overlap` → 0 (références D1, D2, JP2, U2, Q4, K5 déplacées de 0,02 à 0,12 mm ; « ENTRÉE » ×2 de 0,02 mm) ; aucun texte masqué | FIN |
| FIN-2 gouttes et remplissage | CORRIGÉ (exception b) | 120 → 124 gouttes (+23 −19), ancrages perdus 0, sans piste 7 → 3, sans ancrage 12 = 12 (piste-piste, comme la GÉNÉRALE) ; DRC avec/sans remplissage identiques | FIN |
| 002-A03 16 TP | CORRIGÉ | 0 TP → 16 TP placés et **tous connectés** : non connectés 11 → 0 ; pcbcheck « TP requis absent » 5 → 0 ; 15 pistes de liaison + coupe de 3c05353f sous TP10 ; plan GND B.Cu = 1 polygone, aucune île (îles gardées sur copie) | S1 + S2 |
| 002-A04 vias (R06) | CORRIGÉ (22 vias déplacés) + dérogations nommées pour 3 vias laissés en place | violations R06 45 → **7**, toutes couvertes : D-002-04 OSC1 95e8b700 (2), D-002-05 SPI1_SCK 95c043fb (3), D-002-06 OSC1 de88887d (2, via du quartz laissé en place par la note du chef de projet) | S2 |
| 002-A05 textes 0,8 | CORRIGÉ | `<- ICSP` et `BUS RS-485` 0,8/0,15 → 1,0/0,15 ; DRC `text_height` 2 → 0 | S2 (plan S3) |
| 002-A06 valeur U3 | CORRIGÉ | `PIC18F45K22-IP` → `PIC18F45K22-I/PT` (schéma + PCB), netcompare 0 | S1 |
| 002-A10 easter eggs | CORRIGÉ | EE1 « 1,165 V - 3,245 V », EE2 « 4096 pas », EE3 pictogramme de kart (5 polygones) ; DRC (9 → 9, 0 seulement avant, 0 seulement après) et netcompare (0 → 0) identiques avant/après | S2 (plan S3) |
| Bibliothèque `lib_TestPoint` | CORRIGÉ | 3 → 4 bibliothèques dans `fp-lib-table` et `sym-lib-table` (`${KIPRJMOD}`) | S1 |
| Dérogations D-002-01/02/03/06 | CORRIGÉ (`derogations.json`) | D-002-02, D-002-03 « proposée » → « décidée » (note § 3) ; D-002-06 attendu 0 → 2 ; D-002-01 298 traits confirmés ; pcbcheck_derog code 1 → **0** (26/26 couvertes, 0 anomalie) | S2 |
| Gouttes des 22 vias neufs | À FAIRE À LA MAIN (facultatif, aucun outil MCP) | 22 vias libres → 2 avec goutte après régénération (baea4cca, 077b41f9), 20 sans ; état d'origine de la carte : 2 vias sur 78 avec goutte, 0 bloc `teardrops` ; seul écart à l'origine : 02590e03 PCB_OUT | S2 → FIN |
| TX1 sans TP (002-C03) | À FAIRE À LA MAIN (inchangé) | aucune position (audit) | — |
| 002-C01 sérigraphie de bibliothèque | À FAIRE À LA MAIN (ou accepté, Q2) | 9 `silk_over_copper` F1 ×4, F2 ×4, D2 ×1 (0,090–0,094 mm) ; aucun outil sur les `fp_line` (`search_tools` « fp_line », « silk » : 0) | FIN |
| D-002-03 traits 0,10 des entretoises | À FAIRE À LA MAIN (bibliothèque) | 24 traits B.SilkS, dérogation décidée | FIN |
| 6 `lib_symbol_mismatch` ERC | À FAIRE À LA MAIN (facultatif) | 6 → 6 ; `update_symbol_from_library` sans effet (essai 003) | FIN |
| ARR-1/2/3 coins arrondis | CORRIGÉ | `gr_rect` 74 × 82 trait 0,20 → 4 lignes + 4 arcs R 5, trait 0,15, 74 × 82 inchangé ; bas concentriques (écart 0), haut tangents (écart 1,000 mm, trous à 6,0 mm du bord haut) ; cuivre ≥ 0,5005 mm du bord ; DRC 9 → 9, 0 `copper_edge_clearance` ; contour fermé | ARRONDIS |
| Option « carte − 1,0 mm en haut » | DÉCISION DE NATHANAËL (non appliquée) | arcs haut concentriques si y 70 → 71 (74 × 81 mm) ; 0 objet < 0,5 mm du nouveau bord | ARRONDIS |
| 002-A08 BOM | CORRIGÉ (étape 5, fabrication) | aucune BOM JLC/Farnell → `Documents\BOM\002_Liste_Composants.xlsx` (bom_xlsx.py, schéma `FB56FFD1…5064`) : 65 réf. = BOM kicad-cli (0 manquante, 0 en trop, somme Qte 65), 30 lignes + 2 accessoires, 16 TP et U3 PIC18F45K22-I/PT présents, JP2 exclu au schéma ; 8 codes Farnell NON VÉRIFIÉS, 0 stock école ; prix connus 32,88 CHF | FAB |
| 002-A09 Gerber + implantation | CORRIGÉ (étape 5, fabrication) | Gerber Eurocircuits du 10.12 (rectangle) → `Documents\Gerber_JLC\2026-12-16\` : zip `752DBDA9…548B` (9 fichiers ASCII), contour 74,0 × 82,0 à 4 arcs R 5 = pcbcheck, 148 trous (138 PTH + 10 NPTH) = 78 vias + 60 PTH + 10 NPTH ; 8 PNG regardés ; implantation 4 pages + liste de montage 66 réf. | FAB |
| 002-C02 traits 0,12 de bibliothèque | ACCEPTÉ (Q2), couvert par D-002-01 | 298 traits < 0,15 (pcbcheck_derog : D-002-01 = 1 violation regroupée, couverte) ; statut ajouté à la demande V1-01 de la vérification n° 1 | — |

## Étape S1 — règles, classe Default, bibliothèque, schéma (U3, 16 TP), sync, placement (16.12.2026, 19:05–19:12)

### Contrôles de départ (FAITS)
- `NOTE_CHEF_DE_PROJET.md` lue (18:20) : aucun objet OSC1/OSC2 touché en S1 (aucune piste ni via modifié dans cette étape : `diff_pcb` ne montre que des empreintes).
- `JETON_MCP.txt` avant : « 003 / FINITION … fin 19:02 … jeton libre » ; réécrit « 002 / Etape S1 … début 19:06 ».
- `*.lck` dans le projet : 0 (avant la série, avant la sync, à la fin).
- SHA-256 = ceux de la préparation (`preparation\sha256_projet_debut.txt`) : pcb `32E2995B…DC0D`, sch `A142190C…A4AB`, Relais `C08E7C5C…6BA9`, pro `758CEF5E…DB81`, dru `54967C72…65CA` (`S1\depart\sha256_depart.txt`).
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_regles_schema\` : 29 fichiers, 2 112 930 octets = source (sans `.mcp-backups`, `*-backups`, `_sauvegarde*`, `.history`, `snapshots`) ; contient `002_Contrôleur_MOTEUR_drc_violations.json` (432 o, 10.12).
- `get_backend_state` : aucune carte chargée → `open_project` → boardPath = vrai `002_Contrôleur_MOTEUR.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- Mesures de départ (`S1\depart\`) : DRC `drc_copie.py --dru 002_FINAL` canari OUI 78/78, **11** violations (9 `silk_over_copper` F1 ×4, F2 ×4, D2 ×1 ; 2 `text_height`), 0 non connecté, 0 parité ; ERC 7 avertissements (6 `lib_symbol_mismatch`, 1 `multiple_net_names`) ; netcompare 0 (50 composants, 195 pastilles, 73 nets) ; pcbcheck **55** (45 vias, 5 TP requis absents, 2 textes sérigraphie, 2 textes cuivre, 1 traits) — identique à `preparation\dru_valid\final_resume.txt`.

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 002-A01 | CORRIGÉ | `.kicad_dru` remplacé par `preparation\002_FINAL.kicad_dru` | 2 696 o, 0 CR, SHA-256 `2386A195…36FB` identique à `002_FINAL` et `scripts\UNIFIE_2026-12-16.kicad_dru` ; `drc_copie.py` sans `--dru` sur le projet : canari OUI 78/78, 11 violations (`S1\regles\projet_avec_dru_resume.txt`). Ancien fichier dans la sauvegarde de série. |
| 002-A02 (classe) | CORRIGÉ | Default track_width 0,3 → 0,508 | `create_netclass(Default, 0.508, 0.3, 0.7, 0.3)` : `persisted: true` ; diff JSON du `.kicad_pro` (sauvegarde → fin) : **1 clé** changée (`net_settings/classes[0]/track_width`). `set_design_rules` non appelé. Le `.kicad_pro` a été ré-écrit une 2e fois par la sync (19:11:07, 19 253 → 19 225 o, mise en forme seulement) : contenu toujours = 1 clé changée. |
| Bibliothèque | CORRIGÉ | 3 → 4 bibliothèques | `lib_TestPoint\` copiée du 001 (3 fichiers, SHA-256 identiques : `92D9FFF7…`, `88217419…`, `8C181051…`) ; `register_footprint_library` / `register_symbol_library` (scope project) → `${KIPRJMOD}/lib_TestPoint/TestPoint_EPTM.pretty` et `.kicad_sym` (tables 551 / 564 o, LF). |
| 002-A06 | CORRIGÉ | Value `PIC18F45K22-IP` → `PIC18F45K22-I/PT` | `edit_schematic_component` ; `diff_sch` : 1 changement (property[Value] de U3) ; sync : `U3: value … -> 'PIC18F45K22-I/PT'` ; netcompare final 0. |
| 002-A03 (schéma) | CORRIGÉ | 0 → 16 symboles `TestPoint_EPTM:TP` | Lot S1-L04 (16 appels en 1 message) : `diff_sch` +16 symboles TP1–TP16 (TP1, TP12 en `_GND`), +1 lib_symbol, rien d'autre. Lot S1-L05 (16 appels) : +14 `global_label` (VDD, BUS_12V_F, A, B, PCB_ADC, CMD_MES, CTRL_MES, LOC_5V, CMD_REL_MAN_RC, CMD_REL_DIR_MAN_RC, BUS_5V, BUS_12V, DIR, RX1), tous `snapped_to_pin` sur la broche 1 ; +2 `power:GND` (#PWR06 sur TP1 (43,18 ; 180,34), #PWR07 sur TP12 (86,36 ; 180,34)). Colonnes x 43,18 et 86,36, y 144,78–180,34 (zone libre de la préparation). |
| Lisibilité du schéma (créée par S1) | CORRIGÉ | 2 recouvrements nouveaux → 0 | `check_schematic_legibility` : texte « GND » de #PWR06 / #PWR07 posé au-dessus du symbole, sur les labels CTRL_MES et RX1 (9 problèmes dont 2 nouveaux) → champ Value déplacé sous le symbole (y 185,42) par `edit_schematic_component(fieldPositions)` → 7 problèmes, tous antérieurs (#FLG01, #FLG02, #PWR049/D2, C8, TERM_B/R5) ; rendu vérifié (`get_schematic_view_region`). |
| ERC | 0 erreur | 7 → 7 avertissements (mêmes : 6 `lib_symbol_mismatch` D ×3, PWR_FLAG ×2, SolderJumper ; 1 `multiple_net_names` VDD/+5V) | `run_erc` MCP et `kicad-cli sch erc` (dans le projet, `S1\schema\erc_kicadcli_avant_sync.json`) identiques ; aucun `pin_not_connected` (les 2 GND sont reliés) ; le symbole TP et les GND ajoutés ne créent **aucun** `lib_symbol_mismatch`. |
| Sync | CORRIGÉ | netcompare 17 → 0 | Avant sync : 16 `composant_absent_du_pcb` + 1 `valeur_differente` (U3) (`S1\schema\netcompare_avant_sync.json`). `sync_schematic_to_board` dryRun : +16 empreintes, 16 nets de pastilles, 17 mises à jour (Description des TP, Value U3), 0 suppression ; fichier inchangé (1 160 127 o, SHA `32E2995B…`). Réel = dryRun. `diff_pcb` : +16 empreintes en (0 ; 0), ~U3 Value, rien d'autre. Les 10 pastilles sans net signalées (J1, J9, J11, M3x1–4) sont les trous mécaniques sans numéro, inchangés. |
| 002-A03 (placement) | CORRIGÉ | 16 TP en (0 ; 0) → positions/rotations du plan | Lot S1-L07 (16 `move_component` en 1 message). `diff_pcb` fin : TP1 (156,25 ; 100) 180°, TP2 (115 ; 95,5) 0°, TP3 (162,4 ; 120,08) 90°, TP4 (156,35 ; 81,65) 90°, TP5 (160 ; 78,25) 0°, TP6 (151 ; 123) 0°, TP7 (151 ; 128,25) 0°, TP8 (151 ; 136,75) 0°, TP9 (115,75 ; 116,75) 180°, TP10 (119 ; 103) 90°, TP11 (132,75 ; 81,9) 0°, TP12 (112 ; 120,5) 180°, TP13 (160,25 ; 110,75) 270° (écrit −90), TP14 (163,75 ; 74,75) 180°, TP15 (150,75 ; 97,5) 0°, TP16 (146,75 ; 80,4) 180° ; `get_component_pads` TP3 : BUS_12V_F (162,4 ; 120,08), TP10 : CMD_REL_MAN_RC (119 ; 103). |

### Mesures de fin d'étape S1 (FAITS, `S1\fin\`)
- **netcompare** : **0** différence (66 composants, 66 empreintes, 211 pastilles, 73 nets) (`netcompare_fin.json`).
- **ERC** (kicad-cli via `drc_copie.py`, = `run_erc` MCP) : 0 erreur, 7 avertissements (identiques au départ).
- **DRC** (`drc_copie.py`, `.kicad_dru` du projet, canari OUI 78/78, zones re-remplies, parité) : **11 violations** = les 11 du départ (9 `silk_over_copper` F1/F2/D2 de bibliothèque, 2 `text_height` `<- ICSP` / `BUS RS-485`) ; **0 violation nouvelle due au placement** ; parité 0 ; **11 non connectés**, tous attendus = les 11 TP reliés en S2-L13 : TP2 (VDD), TP4 (A), TP5 (B), TP7 (CMD_MES), TP8 (CTRL_MES), TP9 (LOC_5V), TP11 (CMD_REL_DIR_MAN_RC), TP13 (BUS_5V), TP14 (BUS_12V), TP15 (DIR), TP16 (RX1). Les 5 autres sont déjà connectés : TP1 et TP12 (GND) par la zone, TP10 posé sur l'axe de la piste 3c05353f (coupée en S2-L12), TP3 par recouvrement de 0,235 mm sur la piste 12 V 1d0ba056 (1,1 + 0,635 − 1,5), TP6 par recouvrement de 0,054 mm sur la piste PCB_ADC efa098ed (1,1 + 0,254 − 1,3). Le plan annonçait « 13 ou 14 » : il ne comptait ni la connexion de TP1/TP12 par la zone ni le recouvrement de TP6.
- **DRC `audit_JLC.kicad_dru`** (`fin_JLC_resume.txt`) : canari OUI 78/78, 11 avertissements (mêmes), 0 erreur cuivre/perçage, 11 non connectés (mêmes).
- **pcbcheck** : 55 → **66** = 45 vias (S2) + 2 textes sérigraphie 0,8 (S3) + 18 textes cuivre < 1,5 (2 existants + **16 étiquettes `${VALUE}` des TP**, h 1,4) + 1 traits ; « point de test requis absent » 5 → **0** (GND, VDD, BUS_12V/BUS_12V_F, A, B).
- **pcbcheck_derog** (`derog_fin.json`) : 66 = 38 couvertes (D-002-04 : 2, D-002-05 : 3, D-002-06 : 15, D-002-07 : 2, **D-002-08 : 16** = exactement les 16 étiquettes) + 28 non couvertes = 25 vias (S2) + 2 textes (S3) + 1 agrégée des traits (D-002-02/03 « proposee » dans `derogations.json`, décidées par la note du chef de projet § 3, à passer en « decidee »). Anomalies : D-002-01 compte 0/1 (à recompter), D-002-06 15 au lieu de 0 (attendu tant que S2 n'a pas déplacé les vias ; après S2 : via de88887d resté en place, ses paires à compter).
- **diff_pcb** (sauvegarde S1 → fin, `diff_pcb_fin.json`) : +16 empreintes TP1–TP16, ~U3 (Value), **rien d'autre** (0 via, 0 segment, 0 zone, 0 texte changé) ; CRLF conservées (31 574 → 33 354, 0 LF seule) ; 1 160 127 → 1 200 421 o.
- **diff_sch** racine (sauvegarde → fin) : +33 / −0 / ~1 = +16 TP, +2 #PWR (GND #PWR06/#PWR07, champ Value en y 185,42), +14 global_label, +1 lib_symbol ; ~U3 (Value) ; 0 référence en double ; schéma passé en LF (11 685 CRLF → 0, F5 attendu). `Relais.kicad_sch` : 0 changement.
- **Fichiers hors MCP** : `_drc_violations.json` du projet non touché (432 o, 10.12 08:29) ; `run_drc` MCP et `snapshot_project` non utilisés ; 17 fichiers `.mcp-backups` créés par les mutations PCB (sync + 16 déplacements).
- Projet MCP fermé : `is_dirty` false puis `close_project(save=false)` ; 0 `.lck`.
- **SHA-256 fin** (`S1\fin\sha256_fin.txt`) : pcb `9DA585FEEB1DE5C03393E006205283B7EE4B8D33C9B06DA87B902992820C540F` (1 200 421 o), sch `FB56FFD133F758696DE7C2CFC74E9192E66D8194D719F900FA97C82C61075064` (244 767 o), Relais `C08E7C5C…6BA9` (inchangé), pro `E5DA63878EE2C68D39E019D99311AE47C722E78BF8DE69C9DD2D32703F8E3FEF` (19 225 o), dru `2386A195…36FB`, fp-lib-table `FDB3008F…0BB6`, sym-lib-table `D8D9DFCC…1355`.

### HYPOTHÈSES
- La 2e réécriture du `.kicad_pro` (19:11:07) vient de `sync_schematic_to_board` (export de netlist / enregistrement par le moteur) : contenu identique, mise en forme seule (cause exacte NON VÉRIFIÉE).

### RECOMMANDATIONS pour S2/S3
- S2 doit partir du PCB `9DA585FE…540F` (et non `32E2995B…` : seules des empreintes ont été ajoutées/déplacées, aucun uuid de via ou de segment du plan n'a changé, contrôlé par `diff_pcb` : 0 via, 0 segment).
- S2 : appliquer la note du chef de projet (ne pas déplacer le via OSC1 `de88887d` ni ses 2 segments), puis contrôler le plan GND B.Cu après `refill_zones` (liaisons TP7, TP11, TP4, TP14).
- `derogations.json` : passer D-002-02 et D-002-03 à « decidee » (note du chef de projet § 3), D-002-06 : uuid de88887d + paires recomptées après S2, D-002-01 : recompter.
- Schéma : les 7 problèmes de lisibilité antérieurs (#FLG01/LOC_5V, #FLG02/#PWR015, #PWR049/D2, C8 Reference/Value, TERM_B/R5) se corrigent par `edit_schematic_component(fieldPositions)` (outil vérifié en S1) : à faire dans une étape ultérieure si le chef de projet le demande (hors liste A).

## Étape S2 — plan S2 + S3 : vias A04 (sans le quartz), liaisons des 16 TP, textes A05, easter eggs (16.12.2026, 21:08–21:19)

Fichiers : `COORD\002\correction_2026-12-16\S2\` (`simulation\` = vérification du retrait OSC par l'agent interrompu de 19:17, `L01`…`L13\` diff par lot, `vias\`, `fin\` (fin du cuivre), `A05\`, `eggs_avant\`, `EE_essai1\`, `EE\`, `eggs_apres\`, `silk_test\`, `fin_etape\`). Plan exécuté : `preparation\PLAN_MCP.json` étapes S2 et S3, **moins les 7 appels sur OSC1** (NOTE_CHEF_DE_PROJET point 1).

### Reprise et contrôles de départ (FAITS)
- Reprise : `ETAT_REPRISE.md` (002-S2 « n'avait rien écrit »), `JETON_MCP.txt` « LIBRE / 003 FIN … 21:05 », fin de `correction.md` = S1. Aucune sauvegarde `avant_pcb_cuivre` dans le projet ; PCB SHA `9DA585FE…540F` = fin de S1, schéma `FB56FFD1…5064` = fin de S1 ⇒ **aucun lot du plan S2/S3 n'était appliqué** ; l'agent interrompu (19:17–19:18) n'avait écrit que la simulation sur copies `S2\simulation\` (rien dans le projet). Étape faite en entier, sans doublon.
- Jeton réécrit « 002 / Etape S2 … début 21:08 ». `*.lck` : 0 (avant la série cuivre, avant la série textes, à la fin) ; aucun processus KiCad.
- Sauvegardes de série : `<projet>\_sauvegarde_2026-12-16_avant_pcb_cuivre\` (32 fichiers, 2 179 583 o = source, 0 SHA-256 différent) et `<projet>\_sauvegarde_2026-12-16_avant_textes_ee\` (32 fichiers, 2 277 406 o = source, 0 différent), par `scripts\002_sauvegarde_serie.ps1` (copie sans `.mcp-backups`, `*-backups`, `_sauvegarde*`, `.history`, `snapshots`, puis contrôle nombre / taille / SHA-256).
- Mesures de départ = `S1\fin\` (PCB identique octet pour octet) : DRC 11 avertissements, 11 non connectés (TP), netcompare 0, pcbcheck 66.
- `get_backend_state` : aucune carte → `open_project(.kicad_pro)` → boardPath = vrai `002_Contrôleur_MOTEUR.kicad_pcb`, `dirty false`, `diskChangedExternally false`.

### Retrait des objets OSC1 du plan : vérifié sur copie (FAITS)
- Appels retirés (7) : S2-L01 n° 1–3 (`delete_trace` via **de88887d**, segments **7787ebff** F.Cu et **6af26e5d** B.Cu), S2-L05 n° 1 (`add_via` OSC1 (126,05 ; 95,95)), S2-L07 n° 1 (`modify_trace` de ce via), S2-L09 n° 1–2 (2 `route_trace` OSC1). Aucun autre appel du plan ne vise OSC1/OSC2 (liste des 200 appels S2/S3 filtrée sur « OSC »).
- Simulation sur copie `S2\simulation\sans_osc\` (`scripts\002_s2_simule.py --exclure-via de88887d`, 16.12 19:17, agent précédent) : DRC 11 (= 9 sérigraphie + 2 `text_height`), **0 non connecté**, 0 erreur ; plan GND B.Cu 1 polygone (îles gardées). Le via voisin cc641cec (128,55 ; 96,00) et b6fa7169 (127,40 ; 96,00) ne dépendaient pas de la nouvelle position de de88887d : 0 violation. Le fichier réel l'a confirmé (ci-dessous).

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 002-A04 (suppression) | CORRIGÉ | 22 vias + 40 segments retirés | Lots L01 (15 appels), L02 (20), L03 (18), L04 (9), chacun en un message ; `diff_pcb` cumulé après L04 : via 78 → 56 (−22), segment 459 → 419 (−40), 0 ajout, **0 objet OSC** |
| 002-A04 (pose) | CORRIGÉ | 22 vias posés aux positions du plan | L05 (11) + L06 (11) `add_via` ; **taille rendue 0,7/0,3 pour les 22** (classe Default 0,7 prise en compte, contrairement à la sonde) ⇒ lots L07/L08 (`modify_trace` 0,7) **sans objet, non envoyés** ; `diff_pcb` : 22 vias `size=0.7 drill=0.3`, nets et positions du plan |
| 002-A04 (pistes) | CORRIGÉ | 40 segments recréés (même net, couche, largeur ; extrémité sur le nouveau via) | L09 (18), L10 (20), L11 (2) `route_trace` ; `diff_pcb` après L11 : segment 459 → 459 (+40 −40), via 78 → 78 (+22 −22). 3 extrémités écrites à 1 nm près (130,699999 ; 133,009999 ; 133,949999) : DRC 0 `track_dangling` |
| 002-A04 (contrôle) | CORRIGÉ | R06 45 → 7 | `S2\vias\` : DRC 11 = 11 du départ, 0 isolation, 11 non connectés = les 11 TP de S1 (mêmes objets) ; pcbcheck_derog : D-002-04 2/2, D-002-05 3/3, **D-002-06 2** (de88887d ↔ U3.22, U3.23 : centre–bord 0,65 mm, cuivre 0,30 mm) |
| 002-A03 (coupe TP10) | CORRIGÉ | segment 3c05353f CMD_REL_MAN_RC (124,2 ; 97,8)–(117,6 ; 104,4) retiré | L12 `delete_trace` |
| 002-A03 (liaisons) | CORRIGÉ | 15 pistes : TP2 VDD F.Cu 0,508 ; TP3 BUS_12V_F F.Cu 1,27 ; TP4 A B.Cu 0,508 (→ J9.3) ; TP5 B F.Cu 0,508 ; TP6 PCB_ADC F.Cu 0,508 ; TP7 CMD_MES B.Cu 1,27 (21,45 mm → J2.2) ; TP8 CTRL_MES F.Cu 0,508 ; TP9 LOC_5V B.Cu 1,27 (→ F1.2) ; TP10 2 × F.Cu 0,508 ; TP11 B.Cu 0,508 (14,71 mm → via fe12a6c6) ; TP13 BUS_5V F.Cu 1,27 ; TP14 BUS_12V B.Cu 1,27 (→ J9.6) ; TP15 DIR F.Cu 0,508 ; TP16 RX1 B.Cu 0,508 | L13 (15 appels, 1 message) ; DRC fin du cuivre : **non connectés 11 → 0** |
| Plan GND B.Cu (note § 2) | CORRIGÉ (contrôlé, aucune île) | B.Cu GND : 1 polygone avant et après ; aire (remplissage kicad-cli, îles gardées) 5 113,319 → 5 030,854 mm² (−82,5 mm², liaisons B.Cu de TP7, TP11, TP4, TP14, TP9, TP16) ; remplissage MCP du projet : 1 polygone, 5 031,976 mm² | `scripts\002_iles_copie.py` sur une COPIE du PCB réel (`S2\fin\iles_reel\`), îles gardées (island_removal_mode 1, copie seulement) puis `kicad-cli pcb drc --refill-zones --save-board` sur la copie : **B.Cu 1 polygone** (5 030,854 mm²) ⇒ 0 île créée ; F.Cu 53 polygones contre 51 avant S2 (2 îlots F.Cu de plus, retirés par le mode 0 du projet, non fabriqués). DRC : 0 non connecté, 0 `isolated_copper`. SHA du projet inchangé. |
| 002-A05 | CORRIGÉ | `<- ICSP` 7996d77b (114,5 ; 91,8) 0,8 justifié à gauche → 25505b7b (117,932 ; 91,8) 1,0/0,15 centré ; `BUS RS-485` 49fb67c5 → af052ee4 (155,5 ; 95,5) 1,0/0,15 | `delete_graphic` ×2 puis, dans un message suivant, `add_board_text` ×2 (jamais deux textes identiques au même endroit) ; justification par défaut = centrée (lue dans le fichier) ⇒ positions du plan pour un texte centré ; DRC `text_height` 2 → 0 ; pcbcheck « texte < 1,0 » 2 → 0 |
| 002-A10 EE1, EE2 | CORRIGÉ | + 8c827253 « 1,165 V - 3,245 V » (149,25 ; 72,1) 1,0/0,18 ; + de90dbfb « 4096 pas » (107,25 ; 124,5) 1,2/0,2 | `add_board_text` ; F.SilkS, centrés |
| 002-A10 EE3 | CORRIGÉ (2e tentative) | 5 `gr_poly` pleins F.SilkS, trait 0,15 : caisse (107,25–113,25 ; 130,75–133,25) + 4 roues Ø 1,5 ; ensemble (107,25–113,25 ; 129,25–134,75) = géométrie de la simulation | **Tentative 1** (`width` 8, x 106,25 du plan) : l'outil met à l'échelle la boîte des tracés (6 × 5,5) et non le `viewBox` (8 × 5,5) ⇒ 8,00 × 7,33 mm jusqu'à y 136,58 (+1,83 mm hors de la zone simulée) ; `reload_board`, les 5 polygones retirés par `delete_graphic`. **Tentative 2** : `width` 6, x 107,25 ⇒ 6,00 × 5,50 mm, exact ; `reload_board` aussitôt (le fichier était en LF, 34 470 LF) ; `refill_zones` suivant : CRLF rétablies (34 464, 0 LF seule) |
| Dérogations | CORRIGÉ | voir tableau récapitulatif | `derogations.json` (copie avant : `S2\derogations_avant_S2.json`) et section 2.3 de `DEROGATIONS_2026-12-16.md` (D-002-06 = 2, D-002-08 ajoutée au tableau, note de mise à jour) |

Correspondance ancien → nouveau uuid des vias (complète dans `S2\fin_etape\diff_pcb_serie.txt`) : VDD 769401fa → e7c92dce (145,55 ; 88,15), d8f47112 → 582b45ca (139,7 ; 91,3), e42d965c → 3d70d5b8 (134,4 ; 99,45) ; GND 0a7aaca4 → cc529d82 (128,3 ; 84,55), 2de284a0 → 455cc98b (130,0 ; 87,95), b3fa1680 → a3c39024 (130,7 ; 96,0) ; CTRL_OUT 07b62ef7 → 7d1bf192 (125,5 ; 132,15), 7778d886 → 3b0ffed4 (125,5 ; 135,05) ; PCB_OUT 9921860e → 02590e03 (123,4 ; 132,6) ; CMD_OUT 9ea60d06 → ba3f7987 (125,6 ; 124,85) ; CMD_REL_DIR_MAN_RC 4917ab40 → ab87fd3c (126,2 ; 99,5), cc641cec → fe12a6c6 (128,55 ; 96,0) ; PCB_ADC 8401de5d → 88b8e442 (142,2 ; 94,05) ; DIR 316808c5 → baea4cca (142,95 ; 90,75) ; CMD_REL_MAN_RC b6fa7169 → 27a0c49d (127,4 ; 96,0) ; RX1 56dad7f3 → 077b41f9 (142,95 ; 85,25), 6f88ffd2 → 04fcb294 (137,25 ; 86,9) ; DB0 7e4bea5d → 774ae291 (122,55 ; 93,9), ebeee873 → 2ccb99aa (126,05 ; 93,8) ; SPI1_SCK 8763c730 → 0329fa1c (137,45 ; 91,35) ; TX1 dd5fc3e3 → 3033516d (133,95 ; 90,05), f404523d → b1394119 (143,75 ; 93,05). Laissés en place : OSC1 de88887d (125,7 ; 96,3), OSC1 95e8b700, SPI1_SCK 95c043fb.

### Easter eggs : DRC et netcompare juste avant / juste après (FAITS)
- Avant (`S2\eggs_avant\`, après A05, PCB = sous-copie contrôlée) : DRC 9 (`silk_over_copper` F1 ×4, F2 ×4, D2 ×1), 0 non connecté, parité 0 ; JLC 9 ; netcompare 0 (66/66/211/73) ; pcbcheck_derog code 0.
- Après (`S2\eggs_apres\`, après `refill_zones`) : DRC 9, mêmes ; `004_drc_compare.py` : **0 seulement avant, 0 seulement après, 0 description changée** (projet et JLC) ; netcompare 0, JSON identique au caractère près hors chemin du fichier temporaire.

### Mesures de fin d'étape (FAITS, `S2\fin_etape\`)
- `refill_zones` (122 zones) ; `save_board` **sans argument** : SHA avant/après identique (`941FD94C…E951`) ; `is_dirty` : `dirty false`, `diskChangedExternally false` ; `close_project(save=false)` ; `get_backend_state` : aucune carte.
- **netcompare** : **0** différence (66 composants, 66 empreintes, 211 pastilles, 73 nets).
- **ERC** (kicad-cli, `drc_copie.py`) : 0 erreur, 7 avertissements = ceux de S1 (6 `lib_symbol_mismatch` D3/D5/D6, #FLG01/#FLG02, JP2 ; 1 `multiple_net_names` VDD/+5V voulu). Schéma non modifié dans cette étape (`diff_sch` : 0 ; SHA `FB56FFD1…5064`).
- **DRC** (`.kicad_dru` du projet, canari OUI 78/78, `--refill-zones`, `--all-track-errors`, parité) : **0 erreur, 0 non connecté, parité 0, 9 avertissements** `silk_over_copper` (002-C01 : F1 ×4, F2 ×4, D2 ×1, traits de bibliothèque à 0,090–0,094 mm, à la main / JLC rogne). Départ S2 : 11 + 11 non connectés.
- **DRC `audit_JLC.kicad_dru`** : 9 avertissements (mêmes), **0 cuivre/perçage**, 0 non connecté.
- **pcbcheck** : 26 violations, **toutes couvertes** (`pcbcheck_derog.py` code **0**, 0 anomalie) : D-002-01 1 (298 traits 0,12), D-002-02 1, D-002-03 1, D-002-04 2, D-002-05 3, D-002-06 2, D-002-07 2, D-002-08 16. Départ S2 : 66 (28 non couvertes).
- **diff_pcb série** (`avant_pcb_cuivre` → fin) : via 78 → 78 (+22 −22), segment 459 → 473 (+55 −41), gr_text 22 → 24 (+4 −2), gr_poly 0 → 5 ; **rien d'autre** (0 empreinte, 0 zone, 0 zone de goutte, 0 réglage). CRLF conservées (34 464, 0 LF seule). **diff_pcb total** (`avant_regles_schema` → fin) : la même liste + 16 empreintes TP et ~U3 (S1) = plan § 6 sans les objets OSC1 (22 vias au lieu de 23, 40 segments recréés au lieu de 42).
- **Board Setup (essai sur COPIE, `S2\silk_test\`)** : `pro_board_setup.py` sur une copie du projet : 8 clés (min_hole_clearance 0,35, min_hole_to_hole 0,5, min_silk_clearance 0,15, min_text 1,0/0,15, min_track_width 0,381, silk 0,15/0,15) ; DRC de la copie : 9 `silk_over_copper` + **10 `silk_overlap`**, aucun sur un objet de cette étape : référence D2 (168,6 ; 135,95) 0,120 ; « ENTRÉE » (138,095 ; 138,5) / K2 0,139 et (112,815 ; 138,5) / K4 0,139 ; référence U2 (150,0 ; 91,46) 0,131 ; référence JP2 (155,5 ; 93,9) ×3 0,120–0,129 ; références K5 / Q4 (126,05 ; 121,3) 0,131 ; référence Q4 / contour Q4 0,112 ; référence D1 (146,5 ; 95,78) 0,095. ⇒ à corriger en FINITION par `move_footprint_text` / `update_graphic` (comme 003 et 004).
- Fichiers hors MCP : `_drc_violations.json` non touché (432 o, 10.12 08:29) ; `run_drc` MCP et `snapshot_project` non utilisés ; `.kicad_pro` réécrit par `save_board` (21:17:39) **à contenu identique** (SHA `E5DA6387…3FEF`) ; `.mcp-backups` : 36 fichiers.
- **SHA-256 fin** (`S2\fin_etape\sha256_fin.txt`) : pcb **`941FD94C6DDEB3426CA55B5778968E7D1645281C9BB7BEF7728A1CB7972BE951`** (1 300 983 o) ; sch `FB56FFD133F758696DE7C2CFC74E9192E66D8194D719F900FA97C82C61075064` ; Relais `C08E7C5C…6BA9` ; pro `E5DA63878EE2C68D39E019D99311AE47C722E78BF8DE69C9DD2D32703F8E3FEF` ; dru `2386A195…36FB` ; fp-lib-table `FDB3008F…0BB6` ; sym-lib-table `D8D9DFCC…1355` (tous inchangés sauf le PCB).

### HYPOTHÈSES
- `add_via` a rendu 0,7 parce que la session a lu la classe Default 0,7 du `.kicad_pro` écrite en S1 (la sonde avait vu 0,6 de session) : cause exacte NON VÉRIFIÉE ; le résultat est vérifié dans le fichier (22/22 à 0,7/0,3).
- Aire B.Cu : `refill_zones` du MCP donne 5 031,976 mm², kicad-cli 5 030,854 mm² (+1,12 mm², 0,02 %) : différence de moteur de remplissage (gouttes ?), NON VÉRIFIÉE ; la FINITION régénère le remplissage par kicad-cli (exception b).

### RECOMMANDATIONS pour la FINITION / ARRONDIS
- FINITION : Board Setup par `pro_board_setup.py` (8 clés, essai déjà fait) **après** la dernière mutation MCP ; corriger les 10 `silk_overlap` listés ci-dessus ; régénérer gouttes et remplissage (exception b) : 5 vias déplacés avaient une goutte du même net à < 1 mm (préparation § 8) ; les 22 vias neufs restent sans goutte (`free yes`, à la main).
- Ne toucher à aucun objet OSC1/OSC2 (de88887d, 7787ebff, 6af26e5d, 95e8b700 restent en place).

## Étape ARRONDIS — coins arrondis alignés sur les trous M3 (16.12.2026, 21:31–21:36)

Demande de Nathanaël (16.12, 19:22) : « que tous mes PCB aient des coins arrondis alignés avec les trous pour les vis ». Règle du chef de projet : ne jamais déplacer un trou, ne pas changer les dimensions extérieures ; dx = dy → arc concentrique ; sinon arc tangent de rayon min(dx, dy), centre au plus près du trou, écart rapporté. Fichiers : `COORD\002\correction_2026-12-16\arrondis\` (`mesures_avant.json/.txt`, `mesures_avant_controle.txt`, `test\` = essai sur copie, `fin\`). Scripts : `scripts\arrondis_coins.py` et `scripts\003_arrondis_controle.py` (communs, réutilisés tels quels) ; nouveau `scripts\002_arrondis_bande_haut.py` (lecture seule : distances au bord haut pour l'option non appliquée ; py_compile 0, pyflakes 0, exécuté code 0).

### Contrôles de départ (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE / 003 RENOMMAGE … 21:31 » ; aucune sauvegarde `avant_arrondis`, aucune section ARRONDIS ici ; PCB `941FD94C…E951` = fin de S2 ⇒ étape jamais commencée, rien à reprendre.
- `JETON_MCP.txt` : « 002 / Etape ARRONDIS debut 21:31 ». `*.lck` : 0 (avant la sauvegarde, avant l'écriture, à la fin) ; aucun processus KiCad.
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_arrondis\` : **32 fichiers, 2 280 145 o** = source, 0 SHA-256 différent (`scripts\002_sauvegarde_serie.ps1`).
- `get_backend_state` : aucune carte → `open_project` du vrai `.kicad_pro` → `boardPath` = vrai `002_Contrôleur_MOTEUR.kicad_pcb`, `dirty false`, `diskChangedExternally false`.

### Mesures (FAITS : fichier + `list_graphics("Edge.Cuts")` + `get_component_pads`, concordants)
- Contour avant : **1 `gr_rect`** Edge.Cuts 228caea8, (100 ; 70)–(174 ; 152), trait 0,20 mm ⇒ **74,0 × 82,0 mm** (et non 4 `gr_line` comme au 003/004).
- Trous : 4 × `00_Mecanic:Spacer_M3x10mm` (M3x1–M3x4), pastille `npth` ronde 3,2, perçage 3,2, au centre de l'empreinte.

| Coin | Trou (centre) | dx (bord latéral) | dy (bord haut/bas) | Rayon | Centre de l'arc | Écart arc – trou | Verdict |
|---|---|---|---|---|---|---|---|
| haut-gauche (100 ; 70) | M3x1 (105,000 ; 76,000) | 5,000 | **6,000** | 5,00 | (105,000 ; 75,000) | **1,000 mm** | tangent, non concentrique (point de rapport) |
| haut-droit (174 ; 70) | M3x2 (169,000 ; 76,000) | 5,000 | **6,000** | 5,00 | (169,000 ; 75,000) | **1,000 mm** | tangent, non concentrique (point de rapport) |
| bas-gauche (100 ; 152) | M3x3 (105,000 ; 147,000) | 5,000 | 5,000 | 5,00 | (105,000 ; 147,000) | 0,000 mm | concentrique exact |
| bas-droit (174 ; 152) | M3x4 (169,000 ; 147,000) | 5,000 | 5,000 | 5,00 | (169,000 ; 147,000) | 0,000 mm | concentrique exact |

- Option pour Nathanaël (NON appliquée, règle du chef de projet) : réduire la carte de |dx − dy| = **1,0 mm par le haut** (y 70 → 71, carte 74,0 × 81,0 mm) pour 4 arcs R 5 concentriques. Conséquence mesurée (`fin\option_reduction_haut.txt`, hors remplissages) : **0 objet** à < 0,5 mm du nouveau bord ; le plus proche serait EE1 « 1,165 V - 3,245 V » (F.SilkS, boîte de texte estimée) à 0,50 mm, puis courtyard M3x1 1,475, sérigraphie logo U4 1,508, pastille TP14 2,65, texte BACNAT (F.Cu) 2,76, piste B.Cu 3,115 mm. Inscrit dans `A_FAIRE_A_LA_MAIN.md` § 4.
- Autour des coins (fenêtre 10 mm, distance au futur bord, demi-trait compris ; `mesures_avant_controle.txt`) : seuls les remplissages GND c0f307f6 (F.Cu) et 9fe15980 (B.Cu) passaient sous 0,5 mm (0,5005 → −1,3065 mm, perte 1,807) ⇒ re-remplissage ; sérigraphie : traits B.SilkS des entretoises 2,086 mm (haut, perte 0,064) et 1,725 mm (bas, perte 0,425), J4 F.SilkS 0,64 (perte 0) ; courtyards : cercle B.CrtYd des entretoises 1,475 (inchangé) ; pastille la plus proche TP14.1 3,65 (perte 0) ; pistes ≥ 2,665 mm (perte 0) ; textes requis : TP14/TP5 `${VALUE}` 3,91 / 4,50, « 002_Contrôleur_MOTEUR V1 » 7,16 (perte 0) ; champs F.Fab (non fabriqués) 1,311 mm. Aucune pastille, via, piste, courtyard ni texte requis dans les 4 zones retirées. Courtyards F.CrtYd de J4 et J3 à 0,475 mm du bord bas : existants, hors arc (perte 0), sans violation DRC.

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| ARR-1 contour arrondi R 5 | CORRIGÉ (1er essai) | 1 `gr_rect` → 4 `gr_line` ffea3403 (100 ; 147)–(100 ; 75), 4f45ef68 (105 ; 70)–(169 ; 70), 4169e1c9 (174 ; 75)–(174 ; 147), 1ed11d07 (169 ; 152)–(105 ; 152) + 4 `gr_arc` 1df5a97c (100 ; 75)/(101,464466 ; 71,464466)/(105 ; 70), 6fdad62b (169 ; 70)/(172,535534 ; 71,464466)/(174 ; 75), 2e2b092a (174 ; 147)/(172,535534 ; 150,535534)/(169 ; 152), 2b295a21 (105 ; 152)/(101,464466 ; 150,535534)/(100 ; 147) ; centres (105 ; 75), (169 ; 75), (169 ; 147), (105 ; 147), milieu d'arc à 5,0000 mm du centre | Essai d'abord sur copie (`arrondis\test\`, gr_rect ≠ gr_line du 003/004) : « removed 1 old item(s) », `diff_pcb` = seul le `gr_rect` Edge.Cuts retiré (le `gr_rect` B.CrtYd 26adf344 conservé) ; puis réel : `replace_board_outline(shape="rounded_rectangle", x 100, y 70, width 74, height 82, cornerRadius 5, unit mm)` : même résultat. Même rayon aux 4 coins ⇒ aucun `update_graphic` de géométrie |
| ARR-2 trait du contour | CORRIGÉ | 0 (écrit par `replace_board_outline`) → **0,15 mm** sur les 8 éléments (JLC [ORD] ; 0,20 avant) | 8 × `update_graphic(uuid, width=0.15)` en un lot : réponses `width 0.15` ; fichier et `diff_pcb` : 8 × `w=0.15` |
| ARR-3 remplissage | CORRIGÉ | zones GND à −1,307 mm du futur bord → **0,5005 mm** du bord arrondi (min sur les 4 coins) | `refill_zones` : 122 zones ; `is_dirty` false |
| ARR-4 `.kicad_pro` | sans objet | SHA `E5DA6387…3FEF` avant = après (le MCP ne l'a pas réécrit : le Board Setup du 002 n'est pas encore appliqué, contrairement au 003/004) | SHA comparé à la sauvegarde de série |

### Contrôle final (FAITS, `arrondis\fin\`, fichiers du projet)
- **diff_pcb (série `avant_arrondis` → fin)** (`fin\diff_pcb_serie.txt/.json`) : gr_arc 0 → 4 (+4), gr_line 0 → 4 (+4), gr_rect 2 → 1 (−1, l'Edge.Cuts) ; **rien d'autre** (0 empreinte, 0 piste, 0 via, 0 texte ; remplissages changés, non listés par l'outil, attendu). 0 objet OSC1/OSC2 touché. CRLF conservées (34 700, 0 LF seule). 1 300 983 → 1 320 375 o.
- **Schéma** : SHA racine `FB56FFD1…5064` et Relais `C08E7C5C…6BA9` inchangés (non touchés).
- **pcbcheck** : contour `present`, 74,00 × 82,00 mm (xmin 100, ymin 70, xmax 174, ymax 152), primitives {line 4, arc 4}, **extrémités non appariées 0, contour fermé True**, `rectangle_axes` False (attendu) ; 26 violations (7 vias, 18 textes cuivre, 1 traits : = fin de S2) ; **pcbcheck_derog : 26 couvertes, 0 non couverte, code 0** (D-002-01 à 08, mêmes nombres).
- **netcompare** : 0 différence (66 composants, 66 empreintes, 211 pastilles, 73 nets).
- **DRC `drc_copie.py`** (`.kicad_dru` du projet, canari OUI 78/78, `--refill-zones`, parité) : **0 erreur, 0 non connecté, parité 0, 9 avertissements** `silk_over_copper` (002-C01) ; **0 `copper_edge_clearance`, 0 `silk_edge_clearance`, 0 `invalid_outline`**. `004_drc_compare.py` fin S2 ↔ ARRONDIS : 0 seulement A, 0 seulement B, 0 description changée.
- **DRC `audit_JLC.kicad_dru`** : canari OUI 78/78, mêmes 9 avertissements, 0 cuivre/perçage, 0 non connecté ; comparaison fin S2 ↔ ARRONDIS : 0 / 0 / 0.
- **ERC** : 0 erreur, 7 avertissements (6 `lib_symbol_mismatch`, 1 `multiple_net_names`), inchangé.
- Contrôle point par point sur le fichier final (`fin\mesures_apres.json`, `fin\mesures_apres_controle.txt`) : distance minimale au bord arrondi en zone de coin : remplissage cuivre 0,5005 ; pastille 3,65 ; piste 2,665 ; courtyard entretoise 1,475 ; sérigraphie 0,64 (J4) / 1,70 (entretoise) ; trou NPTH 3,40 ; **0 cuivre à < 0,5 mm** ; seuls objets < 0,5 mm : 4 traits F.CrtYd de J4 et J3 à 0,475 mm (existants, perte 0).
- `close_project(save=false)` après `is_dirty` false ; 0 `.lck`. `.kicad_prl` et `_drc_violations.json` non touchés ; `run_drc` MCP non utilisé.
- **SHA-256 fin** (`fin\sha256_fin.txt`) : pcb **`A30D2DA279220991E3B4FC1A16AFE74D38236617DA7E152CF8B9BD2BC015F0E5`** (1 320 375 o) ; sch `FB56FFD133F758696DE7C2CFC74E9192E66D8194D719F900FA97C82C61075064` ; Relais `C08E7C5C522F01FA08C7237F24F514B9E64AF20D55186F7A4DF85F05FEB16BA9` ; pro `E5DA63878EE2C68D39E019D99311AE47C722E78BF8DE69C9DD2D32703F8E3FEF` ; dru `2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB` ; fp-lib-table `FDB3008F…0BB6` ; sym-lib-table `D8D9DFCC…1355`.

### HYPOTHÈSES
- H1 : `replace_board_outline` écrit un trait de 0 (constaté aussi au 003/004) ; d'où les 8 `update_graphic(width)`.
- H2 : la distance EE1 de l'option (0,50 mm) vient d'une boîte de texte estimée (largeur = nb de caractères × 0,5 × hauteur) ; la valeur réelle est probablement un peu plus grande (NON VÉRIFIÉ au rendu).

### RECOMMANDATIONS
- **Étape FIN** (suivante) : partir du PCB `A30D2DA2…F0E5` ; 10 `silk_overlap` par le MCP, puis Board Setup (`pro_board_setup.py`, 8 clés) **après** la dernière mutation MCP, puis gouttes et remplissage (exception b).
- **Fabrication** : contour 74,0 × 82,0 mm, coins R 5 mm (bas centrés sur les trous M3, haut tangents à 1,0 mm du centre des trous) ; regarder le Gerber Edge.Cuts (4 arcs) ; LISEZMOI à mettre à jour.
- Décision de Nathanaël : option « réduire de 1,0 mm par le haut » (ci-dessus), non appliquée.

## Étape FINITION — sérigraphie (`min_silk_clearance`), Board Setup, gouttes et remplissage, contrôle final (16.12.2026, 21:37–21:45)

Fichiers : `COORD\002\correction_2026-12-16\finition\` (`sim_pro\` = copie d'essai du projet avec le Board Setup, `sim_pro_drc\`, `lot1_diff_pcb.json`, `lot1_drc\`, `lot1b_diff_pcb.json`, `lot1b_drc\`, `board_setup_avant\` = `.kicad_pro` d'avant, `fin\`) et `…\gouttes\` (`copie\`, `drc_save_board.json`, `diff_projet_copie.txt/.json`, `gouttes_compare.txt/.json`, `gouttes_detail.txt/.json`, `netcompare_copie.json`, `drc_copie_projet\`, `drc_copie_jlc\`). Nouveau script, en lecture seule : `scripts\002_fin_gouttes_detail.py` (gouttes par type d'ancrage, vias porteurs, vias libres ; py_compile 0, pyflakes 0, exécuté code 0). Réutilisés tels quels : `pro_board_setup.py` (py_compile 0, pyflakes 0), `004_fin_geo.py`, `004_fin_gouttes.py`, `004_fin_pro_diff.py`, `004_drc_compare.py`, `diff_pcb.py`, `diff_sch.py`, `drc_copie.py`, `netcompare.py`, `pcbcheck.py`, `pcbcheck_derog.py`, `002_sauvegarde_serie.ps1`.

### Reprise et contrôles de départ (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE / 002 ARRONDIS … fin 21:35 » ; aucune sauvegarde `avant_finition`, aucune section FINITION ici ; PCB `A30D2DA2…F0E5` = fin d'ARRONDIS ⇒ étape jamais commencée, rien à reprendre.
- `JETON_MCP.txt` : « 002 / Etape FIN (finition apres ARRONDIS) debut 2026-12-16 21:37 ». `*.lck` : 0 (21:37, avant l'écriture du `.kicad_pro`, avant la copie du `.kicad_pcb`, à la fin) ; aucun processus KiCad.
- Sauvegardes de série : `<projet>\_sauvegarde_2026-12-16_avant_finition\` (**32 fichiers, 2 299 537 o** = source, 0 SHA-256 différent) et `<projet>\_sauvegarde_2026-12-16_avant_gouttes\` (**32 fichiers, 2 299 543 o**, 0 différent).
- `get_backend_state` : aucune carte → `open_project` (seul) → `get_backend_state` (seul) : `boardPath` = vrai `002_Contrôleur_MOTEUR.kicad_pcb`, `dirty false`, `diskChangedExternally false`.

### Recherche d'outils MCP pour les points « à la main » (FAITS, `search_tools` + schémas lus, 21:38)
| Mot-clé | Résultat |
|---|---|
| teardrop, silk, exclude, attribute, fp_line, test point | 0 outil |
| free | 4 outils d'autoroutage (`autoroute`, `export_dsn`, `import_ses`, `check_freerouting`) : rien sur l'attribut « libre » d'un via |
| via | `add_via` (schéma lu : net, position, viaType), `modify_trace` (schéma lu : layer, net, width) : aucun paramètre « free » ni « teardrops » |
| footprint | `edit_footprint_pad` (schéma lu : pastille d'un `.kicad_mod` de bibliothèque : taille, position, perçage, forme ; rien sur les traits), `set_footprint_type` (schéma lu : type, exclude_from_bom/pos, not_in_schematic), `create_footprint` : aucun outil sur les `fp_line` (D-002-03, 002-C01) |
| symbol | `update_symbol_from_library` (essayé au 003 sur copie : « updated », ERC 9 → 9, effets de bord) : `lib_symbol_mismatch` non corrigeable par le MCP |
| text | outils PCB (`add_board_text`, `update_graphic`, `delete_graphic`, `move_footprint_text`) et `add_schematic_text` (ajout seulement) |
| bom, dnp, no_connect, zone, rule | exports ; variantes ; ajout de NC ; zones ; `set_design_rules` (mutation MCP qui réécrit le Board Setup, constaté au 003) ⇒ exception (a) retenue |

⇒ restent À FAIRE À LA MAIN (inchangés) : 002-C01 (9 traits de bibliothèque), D-002-03 (traits 0,10 des entretoises), 6 `lib_symbol_mismatch`, 002-C03 (TX1 : aucune position géométrique, ce n'est pas une limite d'outil), vias libres sans goutte (réduit, voir ci-dessous), option « − 1,0 mm en haut » (décision de Nathanaël).

### Corrections (FAITS)
| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| FIN-1 sérigraphie révélée par `min_silk_clearance` 0,15 | CORRIGÉ (K5 en 2e essai) | essai sur copie avec le Board Setup (`sim_pro_drc\`) : **10 `silk_overlap`** (= liste de S2) → **0** : références D1 (146,5 ; 95,78 → 95,70 ; 0,0952 mm), D2 (y 135,95 → 136,01 ; 0,1198), JP2 (y 93,90 → 93,96 ; 3 × 0,1198–0,1291), U2 (y 91,456 → 91,51 ; 0,1306), Q4 (x 125,70 → 125,77, rot 90 conservée ; 0,1122), K5 (y 121,30 → 121,42 ; 0,1307 contre Q4) ; « ENTRÉE » 90b827f5 et 74ab186a y 138,50 → 138,52 (0,1389 contre K2/K4) | 8 appels en 1 message (6 `move_footprint_text`, 2 `update_graphic`) ; `lot1_diff_pcb.json` : footprint ~6 (`property[Reference]/at`), gr_text ~2 (`at`), rien d'autre, CRLF 34 700 conservées ; DRC `lot1_drc\` : 10 → 1 (K5/Q4 0,1454 : K5 descendu de 0,05 seulement) ; **2e essai K5 y 121,42** : `lot1b_drc\` 9 avertissements, **0 `silk_overlap`**, 0 non connecté. Aucun texte masqué, aucune hauteur changée |
| 002-A02 Board Setup | CORRIGÉ (exception a) | `rules` : min_track_width 0,2 → **0,381** ; min_hole_clearance 0,25 → 0,35 ; min_hole_to_hole 0,25 → 0,5 ; min_text_height 0,8 → 1,0 ; min_text_thickness 0,08 → 0,15 ; min_silk_clearance 0 → 0,15 ; `defaults` : silk_line_width 0,1 → 0,15 ; silk_text_thickness 0,1 → 0,15 ; silk_text_size_h/v déjà 1,0 | Après la dernière mutation MCP : `is_dirty` false → `close_project(save=false)` → `get_backend_state` : aucune carte. `pro_board_setup.py` : essai sur copie (`sim_pro\`, 8 clés) puis projet (0 `.lck`) : 8 clés, 0 CRLF / 788 LF conservées, 19 225 → 19 229 o, SHA `E5DA6387…3FEF` → **`AB1C369D…C82A`** (= copie d'essai) ; 2e passage `--essai` : « rien à changer » (début du contrôle final aussi). `004_fin_pro_diff.py` GÉNÉRALE → projet : ces 8 clés + `classes[0]/track_width` 0,3 → 0,508 (S1), rien d'autre. Aucune mutation MCP ensuite |
| FIN-2 gouttes et remplissage | CORRIGÉ (exception b) | voir ci-dessous | — |
| Vias libres sans goutte | réduit : À FAIRE À LA MAIN (facultatif) | 22 vias libres, 0 goutte → **2 avec goutte** (DIR baea4cca (142,95 ; 90,75), RX1 077b41f9 (142,95 ; 85,25)), 20 sans | aucun outil MCP (tableau ci-dessus). FAIT nouveau : au 002, les vias d'origine n'ont **pas** de bloc `teardrops` (78/78 dans la GÉNÉRALE) et **seuls 2 vias sur 78** portaient une goutte dans la GÉNÉRALE (9921860e PCB_OUT, bd85d82a) : l'absence de goutte sur les vias est l'état d'origine de la carte, pas un défaut créé par le MCP. Seul écart à l'origine : 02590e03 PCB_OUT (123,4 ; 132,6), qui remplace 9921860e |

### Gouttes et remplissage (exception b), en dernier (FAITS)
- Copie du projet (sans sauvegardes ni `.history`, 32 fichiers, PCB `B46CF4CC…F7A8` = projet, pro `AB1C369D`, dru `2386A195`) dans `gouttes\copie\002_Contrôleur_MOTEUR\`.
- Sur la COPIE seulement : `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8) : 9 violations, 0 non connecté, 0 parité, « PCB sauvegardé », code 0 ; copie `8C527973…1C2C`, 1 323 379 o. PCB du projet inchangé pendant ce temps (`B46CF4CC`).
- `diff_pcb.py` projet → copie : **seul type changé `zone_goutte`** 120 → 124 (+23 −19 ~1 contour) ; remplissages (non listés par l'outil) ; CRLF conservées (34 828, 0 LF seule). Le diff GÉNÉRALE → fin donne exactement les mêmes `zone_goutte` (+23 −19 ~1) : le MCP n'avait touché aucune goutte en S1/S2/ARRONDIS ; les 19 retirées étaient celles des pistes et vias recréés en S2.
- `004_fin_gouttes.py` : avant 120 gouttes (101 ancrées avec piste, 0 « via 0,6 », 12 sans ancrage, **7 sans piste**) ; après **124** (107 ancrées avec piste, 2 classées « rayon 0,3 » = les 2 nouvelles gouttes des vias libres DIR/RX1, dessinées par KiCad lui-même, 12 sans ancrage, **3 sans piste**). **Ancrages perdus : 0, gagnés : 0** (83 pastilles/vias ancrés des deux côtés) : chaque via et pastille qui avait une goutte en a une. Les **12 « sans ancrage »** sont des gouttes piste-piste (option `td_ontrackend`, chacune touche une piste, les 12 sur le net VDD : 11 F.Cu + 1 B.Cu, liste dans `gouttes_compare.txt`), régénérées par KiCad et **présentes en même nombre dans la GÉNÉRALE (12)** : ce ne sont pas des gouttes orphelines. Les 3 « sans piste » (R1.1, R2.1, C7.1) sont des gouttes de pastille régénérées par KiCad (mesure de tolérance du script, NON VÉRIFIÉ au rendu). `002_fin_gouttes_detail.py` : gouttes sur via 1 → 3, sur pastille 107 → 109.
- Copie : netcompare 0 (66/66/211/73) ; `drc_copie.py` projet : canari OUI 78/78, 9 avertissements, 0 erreur, 0 non connecté, parité 0, ERC 7 avertissements ; JLC : 9, 0 cuivre/perçage ; `004_drc_compare.py` (`lot1b` ↔ copie) : 0 seulement A, 0 seulement B, 0 description changée.
- Appliqué : sauvegarde `_avant_gouttes` vérifiée, puis `Copy-Item` du seul `.kicad_pcb` de la copie sur celui du projet : SHA `B46CF4CC…F7A8` → **`8C527973E1098567D0AF586B400FEBC9DE12DF24F65B3563F1DE53556C9A1C2C`** (1 323 379 o) = copie. `--save-board` jamais lancé sur le fichier du projet. Aucune mutation MCP après.

### Contrôle final (FAITS, `finition\fin\`, fichiers du projet, 21:42)
- **netcompare** : 0 différence (66 composants, 66 empreintes, 211 pastilles, 73 nets).
- **ERC** kicad-cli : **0 erreur**, 7 avertissements = 6 `lib_symbol_mismatch` (D3, D5, D6, #FLG01, #FLG02, JP2 : à la main, facultatif) + 1 `multiple_net_names` VDD/+5V (voulu).
- **DRC `drc_copie.py`** (`.kicad_dru` du projet + Board Setup complet, canari OUI 78/78, `--refill-zones`, parité) : **0 erreur, 0 non connecté, parité 0, 9 avertissements**, tous justifiés : 9 `silk_over_copper` (002-C01, U08 : traits de bibliothèque F1 ×4, F2 ×4, D2 ×1 à 0,090–0,094 mm ; Q2 acceptés, JLC rogne). 0 `silk_overlap`, 0 `hole_clearance`, 0 `hole_to_hole`, 0 `text_height`, 0 `text_thickness`, 0 `track_width`, 0 `copper_edge_clearance`, 0 `isolated_copper`.
- **DRC `audit_JLC.kicad_dru`** : canari OUI 78/78, mêmes 9 avertissements, **0 violation cuivre/perçage**, 0 non connecté.
- **DRC sans `--refill-zones`** (`fin\sans_refill_drc.json`, sous-copie identique au projet) ↔ avec : 0 seulement A, 0 seulement B, 0 description changée ⇒ remplissage enregistré à jour.
- **pcbcheck** : contour 74,00 × 82,00 mm, fermé, {line 4, arc 4} ; pistes 473 {0,508 : 325 ; 1,27 : 148} ; vias 78 {0,7/0,3 : 78}, R06 7 (min 0,627 mm, dérogations D-002-04/05/06) ; trous 78 + 60 + 10 = **148** ; 16 TP ; **26 violations** ; **pcbcheck_derog : 26 couvertes, 0 non couverte, code 0** (D-002-01 1, 02 1, 03 1, 04 2, 05 3, 06 2, 07 2, 08 16).
- **diff_pcb (série `avant_finition` → fin)** : footprint ~6 (champs Référence D1, D2, JP2, U2, Q4, K5), gr_text ~2 (« ENTRÉE »), zone_goutte 120 → 124 (+23 −19 ~1) ; rien d'autre. 0 objet OSC1/OSC2 touché.
- **diff_pcb (GÉNÉRALE → fin)** (`fin\diff_pcb_generale.txt/.json`) : footprint 50 → 66 (+16 TP ~7 : U3 valeur + 6 champs Référence), gr_arc 0 → 4, gr_line 0 → 4, gr_rect 2 → 1, gr_poly 0 → 5, gr_text 22 → 24 (+4 −2 ~2), segment 459 → 473 (+55 −41), via 78 → 78 (+22 −22), zone_goutte 120 → 124 (+23 −19 ~1) = S1 + S2 + ARRONDIS + FINITION.
- **diff_sch (GÉNÉRALE → fin)** : racine +33 / −0 / ~1 (16 TP, 2 #PWR GND, 14 global_label, lib_symbol TP ; valeur U3) ; `Relais.kicad_sch` 0 / 0 / 0. Schéma non modifié dans cette étape.
- **Board Setup relu à la fin** : `pro_board_setup.py --essai` « rien à changer » (0,381 / 0,35 / 0,5 / 1,0 / 0,15 / 0,15 ; défauts 0,15 / 0,15 / 1,0 / 1,0).
- **SHA-256 fin** (`fin\sha256_fin.txt`, 0 `.lck`, MCP sans carte) : pcb **`8C527973E1098567D0AF586B400FEBC9DE12DF24F65B3563F1DE53556C9A1C2C`** (1 323 379 o) ; pro **`AB1C369D2DE6EC7B3FF7CAD1089663155F638D146825E294B52193E65EB7C82A`** (19 229 o) ; sch `FB56FFD133F758696DE7C2CFC74E9192E66D8194D719F900FA97C82C61075064` ; Relais `C08E7C5C522F01FA08C7237F24F514B9E64AF20D55186F7A4DF85F05FEB16BA9` (= GÉNÉRALE) ; dru `2386A195FE105830792D98681349FACBFA47C900711063F298056EDB7CDB36FB` ; fp-lib-table `FDB3008F…0BB6` ; sym-lib-table `D8D9DFCC…1355` ; `.kicad_prl`, `_drc_violations.json`, `.dsn`, `DRC.rpt`, `ERC.rpt`, `.pdf`, `_2d_view.png` = GÉNÉRALE.

### HYPOTHÈSES
- H1 : KiCad a posé une goutte sur les vias libres baea4cca et 077b41f9 et pas sur les 20 autres, parce que les réglages de goutte s'appliquent selon le rapport largeur de piste / taille du via et la géométrie (cause exacte NON VÉRIFIÉE ; résultat FAIT, produit par kicad-cli).
- H2 : `min_track_width` du Board Setup ne change pas les Gerbers (le `.kicad_dru` impose déjà 0,381 ; 0 piste < 0,508 sur la carte).

### RECOMMANDATIONS
- Vérification indépendante, puis fabrication à partir du PCB `8C527973…1C2C` et du `.kicad_pro` `AB1C369D…C82A` : 148 trous, contour 74,0 × 82,0 mm à coins R 5 (bas concentriques, haut tangents à 1,0 mm du centre des trous), Gerber Edge.Cuts à regarder (4 arcs).
- Après toute retouche par le MCP ou dans KiCad : relancer `pro_board_setup.py --essai` (KiCad et MCP fermés) et régénérer gouttes et remplissage (exception b), puis refaire la fabrication.

## Étape 5 — FABRICATION (agent fabrication, sans MCP, 16.12.2026, 21:55–22:06)

Aucun outil `mcp__kicad__*` ; schéma, PCB et `.kicad_pro` non modifiés. Travail : `COORD\002\fabrication_2026-12-16\`. Options kicad-cli lues dans `--help` (10.0.8) : `pcb export gerbers`, `drill`, `pdf`, `pos`, `sch export bom` ; `pygerber render raster --help` (2.4.3, `venv_gerber` déjà installé) ; `bom_xlsx.py --help`.

### FAITS (avec source)
- **Départ** : PCB SHA-256 `8C527973E1098567D0AF586B400FEBC9DE12DF24F65B3563F1DE53556C9A1C2C` (1 323 379 o, 21:39:50) = dernier contrôle (vérification n° 1) ; 0 `.lck`. **Fin** : 14/14 SHA du dossier projet identiques au départ (`sha256_projet_debut.txt` ↔ `sha256_projet_fin.txt`, 0 différence), 0 `.lck`.
- **Rien à archiver** : `Documents\Gerber_JLC\`, `Documents\Implantation\`, `Documents\BOM\` n'existaient pas (Test-Path False ×3) ; `Documents\Gerber_Eurocircuits\` (10.12) laissé en place, signalé PÉRIMÉ dans le LISEZMOI.
- **Exports** depuis `copie_ascii\002_Controleur_MOTEUR.*` (même SHA, relu après les exports : inchangé). Commandes exactes : `LISEZMOI.txt` § 5.
- **A09 Gerber** : 7 Gerbers X2 (F.Cu 373 TO.N, B.Cu 107 TO.N), 4.6 mm, Protel, masque soustrait ; PTH.drl 138 (78 × 0,30 ; 18 × 0,76 ; 22 × 1,00 ; 20 × 1,30) + NPTH.drl 10 (4 × 3,20 ; 6 × 3,25), Excellon mm décimal absolu, oblongs « alternate » (0 oblong). `004_fab_gerber_controle.py` : 0 échec (contour 74,0 × 82,0 = pcbcheck ; 148 = 78 + 60 + 10 ; dates 21:56:45 > PCB 21:39:50). `004_fab2_contour_arcs.py` : 8 éléments, droites 72 / 64 / 64 / 72 mm, 4 arcs 90° R 5,000 ; centres (105 ; 147) et (169 ; 147) = trous M3 (écart 0,000) ; (105 ; 75) et (169 ; 75) pour des trous en y 76 (écart 1,000) ; trou → bord 3,40 mm. Masques : aucune ouverture Ø 0,7 (78 vias couverts). Cuivre à 0,5005 mm du bord (boîte cuivre 100,5005–173,4995 × 70,5005–151,4995).
- **Zip** `002_Controleur_MOTEUR_Gerber_JLC_2026-12-16.zip` : 9 fichiers ASCII, 251 708 o, SHA-256 `752DBDA9D68C62B8BBEED3CECC8BC91D73F4346B2BA6CD6D1735C7414904548B` ; `004_fab2_zip_controle.py` : 9/9 identiques, testzip OK.
- **PNG** (`Gerber_JLC\2026-12-16\controle\png\`) : 7 rendus pygerber depuis les Gerbers + 1 perçage (`004_fab2_percage_png.py`, lancé avec le Python de KiCad car le Python système n'a pas Pillow : 1er essai code 1 `No module named 'PIL'`, 2e essai code 0, 148 trous dessinés) ; les 8 regardés (descriptions : `LISEZMOI.txt` § 6).
- **Implantation** : `002_Controleur_MOTEUR_Implantation_face_avant.pdf` (4 pages A4 paysage : réf. 2:1, valeurs 2:1, 2 détails 4:1 avec table, 26 + 26 composants ; contour retrouvé dans le PDF : 74,00 × 82,00 mm) ; liste de montage `.xlsx` / `.pdf` (66 réf., 17 polarisées, net de la pastille 1). 6 pages rendues en PNG (`rendus\`) et regardées : lisibles ; sur la page des valeurs (2:1), valeurs de bibliothèque superposées sur les relais (G6S-2F 5VDC / ENTRÉE / SORTIE), FDN337N / 1N4148W / 100k et TSR 2-2450 / 5VB / 12V, et quelques références de TP superposées en page 1 (TP15 / « BUS RS-485 », TP4 / C7, TP10 / « +5V ») → couvertes par les pages 3–4 et la liste. Relecture openpyxl de la liste : 66 réf., seul « en trop » par rapport à la BOM = JP2 (exclu de la BOM par le schéma, présent sur le PCB).
- **Polarités** contrôlées sur le net de la pastille 1 : C6 + = VDD, C8 + = BUS_12V_F, D2 (TVS) K = BUS_12V_F, D3/D5/D6 K = VDD (roue libre), D1 K = GND, U5 broche 1 = BUS_12V_F (Vin), U1 broche 1 = VDD, U2 broche 1 = RX1 (RO), U3 broche 1 = RX1, Q2/Q4/Q5 broche 1 = CMD_* (G), K broche 1 = VDD.
- **A08 BOM** : `bom_xlsx.py` sur le schéma final (`FB56FFD1…5064`) ; `bom_fournisseurs.json` sauvegardé (`fabrication_2026-12-16\bom_fournisseurs_avant_fabrication.json`, `7959B1B1…C202`) puis 2 changements : `etat` BROUILLON → FINALE, remarque JP2 sur la ligne `JP_SOUDURE` (TP1–TP16 et U3 étaient déjà présents : `ajouts_presents` 16/16, `ajouts_absents` 0). 65 réf., 30 lignes + 2 accessoires ; statuts 23 À CHOISIR, 8 NON VÉRIFIÉ (1332113, 1354599, 2076221, 2518832, 2848984, 3515970, 7277733, 9695915), 1 SANS ACHAT (U4) ; 0 stock école ; prix connus 32,88 CHF (K ×3 12,69 + U1 2,14 + U2 6,72 + U5 11,33). Relecture interne (65 = 65) et indépendante (`004_fab2_relecture_xlsx.py` contre une BOM kicad-cli refaite sur une copie au nom d'origine, identique octet pour octet à celle de la copie ASCII) : 65 = 65, 0 manquante, 0 en trop, somme des Qte 65. Aucun essai Farnell.
- Scripts nouveaux (py_compile 0, pyflakes 0, exécutés code 0) : `scripts\002_fab_liste_montage.py` (copie de 003 avec la table de polarité et les remarques du 002), `scripts\002_fab_implantation_pdf.py` (copie de 003, seul le créateur change).
- Empreintes SHA-256 de tous les fichiers produits : `fabrication_2026-12-16\sha256_documents.txt` (LISEZMOI final `3AE9FD0A…CB7E`, écrit après ce relevé).

### HYPOTHÈSES
- H1 : `--check-zones` ne change pas les remplissages (vérification n° 1 : `--refill-zones --save-board` sur copie = fichier identique octet pour octet).
- H2 : petits repères de B.SilkS près de J1, J9, J11, F1, F2 = traits de bibliothèque des empreintes (positions lues sur le PNG ; origine exacte NON VÉRIFIÉE).

### RECOMMANDATIONS
- Commande JLC : zip `752DBDA9…548B`, options du `LISEZMOI.txt` § 7 (Single PCB, 5 pièces, 1,6 mm, 1 oz, HASL sans plomb, vert/blanc, Tented, Remove Mark). 74 × 82 mm ≤ 102 × 102 : tarif spécial petite carte possible [XTRA].
- Codes Farnell : relire à la main les 8 codes NON VÉRIFIÉS et choisir les 23 lignes « À CHOISIR » (dont U3 PIC18F45K22-I/PT et la boucle de TP).
- Si un point « à la main » change le PCB, refaire ce dossier (commandes `LISEZMOI.txt` § 5, scripts ci-dessus).


## Routage V2 (exigences du 16.12 22:55) — exécution (agent d'exécution Sonnet high, 17.12.2026, 12:31–12:43)

Exécution du plan approuvé `COORD\002\routage_v2\PLAN_ROUTAGE_V2.json/.md` (révision 2, 297 appels MCP, `PLAN_ROUTAGE_V2_appels.json`). Pièces : `COORD\002\routage_v2\execution\` (`depart\`, `apres_mcp\`, `final\`, `lots\`, `photos\`, `sauv_pro_apres_mcp\`), `COORD\002\routage_v2\gouttes\` (copie, contrôles, diff). Nouveaux scripts : `scripts\002_rv2e_controles.ps1` (chaîne de contrôles lecture seule), `scripts\002_rv2e_cmpdrc.py` (DRC avec/sans refill ; py_compile 0, pyflakes 0, exécuté).

### Contrôles de départ (FAITS)
- `*.lck` : 0 (avant, après les écritures, avant et après la finition). `JETON_MCP.txt` : « 002 / ROUTAGE V2 EXECUTION - debut 12:31 » (libéré à la fin).
- SHA-256 de départ = ceux du plan : PCB `8C527973E1098567…1C2C` (1 323 379 o), sch `FB56FFD1…5064`, `Relais.kicad_sch` `C08E7C5C…16BA9`, `.kicad_pro` `AB1C369D…C82A`.
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_routage_v2\` (14 fichiers + 4 bibliothèques ; pcb, sch, Relais, pro identiques à la source, vérifiés).
- `get_backend_state` : backend « ipc » au départ (KiCad ouvert sur un autre projet, 006_RS485_BDT, non touché) mais, après `open_project` du vrai `.kicad_pro`, session « swig », `dirty false`, `diskChangedExternally false` (`_backend_note` : « session pinned to swig », le GUI ne tient pas cette carte).
- Mesures de départ (`execution\depart\`) : `angles_pistes` 473 segments, 39 hors 45° (136,8 mm), 3 coudes aigus, 24 coudes hors 45°, 66 < 0,3 mm ; DRC 0 erreur, 0 non connecté, parité 0, 9 avertissements ; netcompare 0 (66 composants, 211 pastilles) ; ERC 7 avertissements.

### Exécution (FAITS, ordre du plan)
| Lot | Appels | Résultat vérifié |
|---|---|---|
| S-1 `delete_schematic_component` TP14, TP15 (+ étiquettes) | 2 | `diff_sch` : −2 symboles, −2 `global_label` (BUS_12V, DIR) ; **fichier identique (taille 241 563 o, 0 différence) à la copie simulée** ; ERC (`run_erc` MCP) 0 erreur, 7 avertissements |
| `sync_schematic_to_board` dryRun | 1 | 0 changement (TP14/TP15 seuls « sans réseau ») ; la synchronisation réelle n'a donc **pas** été lancée (rien à écrire) |
| P-1 `delete_component` TP14, TP15 ; `move_component` TP4, TP7, TP13, TP3, TP16, TP8 | 8 | `diff_pcb` : positions et rotations = simulation |
| P-2.1 à 2.7 `delete_trace` segments | 124 | 473 → 349 segments (contrôle après chaque tranche : 453, 393, 349) |
| P-3 `delete_trace` vias | 14 | vias 78 → 64 |
| P-4 `add_via` | 14 | **taille 0,7 / perçage 0,3 lue dans la réponse des 14 appels** (aucun `modify_trace` nécessaire) ; vias 64 → 78 |
| P-5.1 à 5.5 `route_trace` | 90 | 349 → 439 segments ; **piège** : le MCP tronque mm → nm (130,2 écrit 130,199999 ; 133,95 écrit 133,949999) : 6 segments (VDD ×3, TX1 ×3) supprimés puis recréés avec +1e-7 mm (130,2000001 etc.) pour retrouver les coordonnées exactes (+12 appels, non prévus) |
| P-6 `delete_graphic` (4 titres + 12 libellés) | 16 | gr_text 24 → 8 |
| P-7 `add_board_text` (4 titres 1,2/0,2, « ALIM 5V » et 12 libellés 1,0/0,15) | 17 | gr_text → 25, 0 doublon |
| P-8 `move_footprint_text(reference)` J2 J3 J4 J5 J10 C5 C7 Q4 Q5 U3 F1 | 11 | `diff_pcb` copie simulée : 0 écart de champ ; rendu 2D : toutes les références horizontales (angle de J10 lu : « 8,67 −1,625 0 » relatif à l'empreinte, identique à la simulation) |
| P-9 `refill_zones` | 1 | 126 zones remplies |
Total : 2 + 8 + 124 + 14 + 14 + 90 + 16 + 17 + 11 + 1 = 297 appels du plan + 12 appels de correction de précision. Après P-8 : `diff_pcb` carte → copie simulée = **0 écart** sur footprint, gr_text, segment, via (seuls uuid et gouttes différaient ; les 6 segments arrondis ont été corrigés avant). `is_dirty` = false, puis `close_project(save=false)` (`loadedProject false`).

### Finition (FAITS)
- **`.kicad_pro` réécrit par le MCP** (19 229 → 19 225 o, SHA `E5DA6387…3FEF`) : 8 clés revenues à leurs valeurs par défaut (`min_track_width` 0,2, `min_hole_clearance` 0,25, `min_hole_to_hole` 0,25, `min_silk_clearance` 0, `min_text_height` 0,8, `min_text_thickness` 0,08, `silk_line_width` 0,1, `silk_text_thickness` 0,1). `pro_board_setup.py` (essai puis réel ; sauvegarde du fichier abîmé dans `execution\sauv_pro_apres_mcp\`) : **retour à 0,381 / 0,35 / 0,50 / 1,0 / 0,15 / 0,15 / trait 0,15, `.kicad_pro` `AB1C369D…C82A`** (= sauvegarde de série).
- Gouttes et remplissage (exception b) : copie du projet dans `gouttes\copie\`, `kicad-cli pcb drc --refill-zones --save-board` sur la COPIE (jamais sur le projet : SHA du projet inchangé pendant l'opération), `diff_pcb` projet → copie = **uniquement `zone_goutte`** (124 → 123 gouttes : +56 −57, 16 polygones modifiés) ; contrôles sur la copie = ceux de la simulation ; DRC avec et sans `--refill-zones` identiques (9 `silk_over_copper` dans les deux cas, `002_rv2e_cmpdrc.py`) ; sauvegarde `<projet>\_sauvegarde_2026-12-16_avant_gouttes_v2\` (pcb identique vérifié) ; `Copy-Item` du `.kicad_pcb` vérifié vers le projet.
- Incident de mon fait, corrigé : une variable PowerShell (`$d`/`$D` insensibles à la casse) a créé 4 dossiers parasites `lib_*` dans `Conceptions électroniques\` (copies exactes des bibliothèques du 002, créés à 12:40:05) ; supprimés (les originaux sont dans le projet, tailles égales vérifiées) ; le dossier `Conceptions électroniques\` est revenu à sa liste d'origine.

### Résultat, avant → après (FAITS, fichiers du projet, `execution\final\`)
| Mesure | Avant (16.12) | Après (V2) | Simulation |
|---|---|---|---|
| Segments | 473 | **439** | 439 |
| Hors 45° | 39 (136,8 mm) | **0** | 0 |
| Coudes aigus | 3 | **0** | 0 |
| Coudes hors 45° | 24 | **0** | 0 |
| Segments < 0,3 mm | 66 | **42** | 42 |
| Segments < 0,5 mm | 104 (68 sorties, 33 crochets, 3 alignés) | **69 (63 sorties de pastille/via, 4 alignés, 2 crochets : OSC1 32fd6e8a 0,424 mm quartz non touché ; 881c2b0b B 0,100 mm, routage d'origine)** | 69 |
| DRC projet (dru du projet, canari 78/78) | 0 erreur, 0 non connecté, parité 0, 9 avert. | **0 erreur, 0 non connecté, parité 0, 9 avert. `silk_over_copper` de bibliothèque (F1 ×4, F2 ×4, D2 ×1)**, `silk_overlap` 0 | idem |
| ERC | 0 erreur, 7 avert. | **0 erreur, 7 avert.** | idem |
| audit_JLC | 0 cuivre/perçage | **0** (mêmes 9 avert.) | idem |
| pcbcheck + derog | 26 / ECART D-002-08 16 contre 14 | **24 violations, 24 couvertes, 0 non couverte, code 0 (D-002-08 = 14)** | idem |
| netcompare | 0 (66 comp., 211 pastilles) | **0 (64 composants, 209 pastilles, 73 nets)** | idem |
| Sérigraphie | — | **0 tête de vis, 0 sur pastille, 2 paires < 0,30 mm** (TP13/TP3 0,279 ; JP2/BUS RS-485 0,29, d'avant) | idem |
| Vias | 78 | 78 (14 déplacés), tous 0,7/0,3 ; 22 « libres » sans goutte (état du 16.12) | idem |

### Chaînes reprises (51, liste nominative par net)
CMD_REL_MAN_RC (sortie 127,6/127,4) ; CMD_REL_DIR_MAN_RC (via 128,6 ; 96,0, liaison B.Cu TP11 vers (126,2 ; 99,5), liaison (132,75 ; 81,9) → (128,6 ; 86,05)) ; GND (via 130,58 ; 95,98 ; via 128,5 ; 84,5) ; DB0 (vias 122,5 et 126,1 ; 93,8) ; VDD (via 145,5 ; 87,35 sur l'axe de l'horizontale de U1.1, vias 139,865 ; 91,25 et 134,65 ; 99,4, branches R7/U1, C5/C3, F1/J10, 142,3, 144,7→149,5, 118,0→120,4) ; CTRL_OUT (K4.9) ; PCB_OUT ; PCB_ADC (via 142,405 ; 94,05) ; DIR (via 142,6 ; 90,3) ; TX1 (via 144,3 ; 93,6) ; SPI1_SCK (via 137,5 ; 91,25) ; RX1 (vias 142,9 ; 85,3 et 137,25 ; 87,1, liaison TP16 verticale) ; A ; B ; CTRL_MES (liaison TP8 3,99 mm, B.Cu 138,6) ; CMD_MES (liaison TP7) ; CMD_OUT (B.Cu 125,6) ; LOC_5V (liaison TP9 et 131,6→119,4) ; BUS_5V (TP13) ; BUS_12V ; BUS_12V_F (TP3). Détail segment par segment : `PLAN_ROUTAGE_V2_appels.json` et `execution\lots\diff_apres_P5.json`.

### Points de test
Retirés (schéma + PCB) : **TP14 « 12B »** et **TP15 « DIR »**. Déplacés : TP4 (158,6 ; 97,5) rot 180 ; TP7 « MP » (151,7 ; 133,0) rot 90, liaison 14,69 mm (en 1,27 mm : 45° puis horizontale de 11,65 mm) ; TP8 « MC » (151,5 ; 136,25), liaison 3,99 mm ; TP13 « 5VB » (160,2 ; 111,2) ; TP3 « 12V » (162,4 ; 121,33) ; TP16 « RX » (147,2 ; 80,4) rot 0. TP11 « RE1 » inchangé (15,82 mm en B.Cu sous U3). 14 TP restants : `derogations.json` D-002-08 : 16 → **14**.

### Borniers (libellés en F.SilkS, hors du corps du bornier, 0 sous une tête de vis, 0 sur pastille)
| Bornier | Titre (1,2 / 0,2) | Libellés des bornes (1,0 / 0,15) |
|---|---|---|
| J4 | INV AV/AR | IN (CMD_IN) / OUT (CMD_OUT) |
| J5 | CTRL SENS | IN (CTRL_IN) / OUT (CTRL_OUT) |
| J2 | PÉDALE | GND / MES (CMD_MES) / 5V PÉD. |
| J3 | CTRL ACCÉL. | GND / MES (CTRL_MES) / 5V CTRL |
| J10 | ALIM 5V (1,0 / 0,15, y 106,51) | 0V (borne 1, GND) / +5V (borne 2) |
Les textes BACNAT et V1 ne sont pas touchés. Les coins arrondis concentriques (Edge.Cuts) ne sont pas touchés (aucun objet Edge.Cuts dans le diff).

### SHA-256 final (FAITS)
PCB `C95564273CA7493B8BE9FB49985CD9F702FCBA95476511B68D89F0A7A494315B` (1 289 405 o) ; `.kicad_pro` `AB1C369D2DE6EC7B3FF7CAD1089663155F638D146825E294B52193E65EB7C82A` ; `002_Contrôleur_MOTEUR.kicad_sch` `DC8A93E6DE886B3B050F70EDD5D864ECA33B9803B5A09B72099609DAC547A5AB` ; `Relais.kicad_sch` `C08E7C5C…16BA9` (inchangé) ; `.kicad_dru` `2386A195…36FB` (inchangé). Photos : `execution\photos\002_final_*.png` (2D dessus/dessous, 3D dessus/dessous). `get_backend_state` final : aucune carte chargée.

### HYPOTHÈSES / RECOMMANDATIONS / QUESTIONS pour Nathanaël
1. **TP7 « MP » (14,69 mm) et TP11 « RE1 » (15,82 mm)** : accepter ces longues liaisons, ou retirer TP7 (la tension de la pédale se mesure aussi sur la vis J2.2) ? (D4, non résolu par le plan : 5 940 positions essayées.)
2. **« 5V PÉD. » / « 5V CTRL »** : libellés à confirmer ; « CTRL = contrôleur BAC-0501 » reste NON VÉRIFIÉ ; « INV = inverseur avant/arrière » déduit de la feuille Relais et de l'audit.
3. **TP14 et TP15 retirés** : d'accord ? (décision du plan : liaisons > 5 mm ou détour pour un TP optionnel ; HYPOTHÈSE : les nets DIR et BUS_12V restent mesurables sur d'autres TP et sur les broches.)
4. D6 non corrigé (justifié) : sortie de K4.9 contrainte par R06 (via à 1,07 mm de K5.4).
5. « J10 ALIM 5V » en 1,0/0,15 (plus petit que les 4 autres titres), à 0,305 mm des traits voisins ; ombre du bornier sur le rendu 3D.
6. Hypothèse (non vérifiée par l'outil) : le MCP réécrit `.kicad_pro` à l'ouverture/fermeture du projet (constaté ici : 8 clés du Board Setup perdues) ; relancer `pro_board_setup.py --essai` après toute session MCP. Le MCP tronque aussi les mm en nm (`route_trace`) : ajouter 1e-7 mm aux coordonnées décimales qui doivent tomber exactement.
7. Dossier parasite `COORD\002\routage_v2\simulation\002_ContrÃ´leur_MOTEUR\` (D10) : signalé, non supprimé.


## Reprise routage V2 n°2 (agent de reprise Sonnet high, 17.12.2026, 13:03-13:25)

Écarts de `verification_routage_v2_1.md` traités sous jeton MCP. Pièces : `COORD\002\routage_v2\reprise_2\` (`final\` contrôles, `gouttes_c\` copie et DRC, `photos\002_rv22_*`, `diff_*.json`). Nouveau script : `scripts\002_rv22_info.py` (inventaire lecture seule ; py_compile et pyflakes à refaire par le vérificateur). Sauvegardes de série : `<projet>\_sauvegarde_2026-12-16_avant_reprise_v2_2\` (32 fichiers, 2 265 367 o, 0 SHA différent) et `..._avant_gouttes_v2_2\`.

### FAITS
- Départ : PCB `C9556427…315B`, 0 `.lck`, MCP sans carte. Appels MCP : `open_project`, `delete_schematic_component` (deleteAttachedLabels) TP7, TP11, TP9 (chacun « removed 1 attached label »), `delete_trace` ×5 (CMD_MES F.Cu 6fa0dca0 + bc951a14 = 14,69 mm ; CMD_REL_DIR_MAN_RC B.Cu 668a3356 + 27d7a4e9 = 15,82 mm ; LOC_5V B.Cu 0344dc52 = 5,23 mm), `delete_component` TP7, TP11, TP9, `refill_zones`, `run_erc` (0 erreur, 7 avertissements), `save_board`, `is_dirty` false, `close_project(save=false)`. Le via b4ed7d54 (128,6 ; 96,0) garde ses liaisons : aucune piste isolée (DRC 0 non connecté).
- Règle appliquée (chef de projet) : TP optionnel à liaison > 5 mm → déplacé près du net ou retiré. TP7 : essais précédents sans position (5 940). TP11 : liaison sous U3 en B.Cu. TP9 : un déplacement de 0,5 mm vers K4 (116,1 ; 116,4) a donné 4 erreurs DRC (pastille à 0,165–0,19 mm de pistes VDD, `shorting_items`, `solder_mask_bridge`) ; balayage `002_rv2d_scan_tp.py` (3 300 essais) : aucune position libre à moins de 5 mm du net sans déplacer D5 ; TP9 retiré (essai annulé par `delete_trace`, `delete_component` ; la sauvegarde `avant_reprise_v2_2` reste disponible).
- Erreur de manipulation corrigée : `move_footprint_text(field=reference)` sur TP13 et TP3 (essai de décalage de l'étiquette) déplace le champ Référence (couche F.Fab), pas l'étiquette `${VALUE}` de F.SilkS ; champ remis à sa position d'origine (0 ; −2,4 en local) par deux appels ; `diff_pcb` final contre la sauvegarde : aucun `~` sur TP13/TP3. Les étiquettes « 5VB » / « 12V » ne peuvent pas être déplacées par le MCP (texte utilisateur de l'empreinte) : écart 0,279 mm inchangé.
- `.kicad_pro` : réécrit par le MCP à chaque `open_project/close_project` (3 fois, SHA `E5DA6387…3FEF`) ; remis par `pro_board_setup.py` (8 clés) ; final `AB1C369D…C82A`, 2e passage `--essai` : « Rien à changer ».
- Gouttes et remplissage (exception b) : copie `gouttes_c\copie\`, `kicad-cli pcb drc --refill-zones --save-board` sur la COPIE (code 0, 9 violations, 0 non connecté, parité 0) ; `diff_pcb` projet → copie : seul `zone_goutte` 123 → 122 (+3 −4, 4 gouttes B.Cu des TP retirés/déplacés) ; `Copy-Item` du fichier vérifié ; PCB projet = copie = `9013B824…0754`.
- Dérogation D-002-08 : 14 → **11** étiquettes TP (`002\derogations.json`, `DEROGATIONS_2026-12-16.md` : lignes de D-002-08 seulement) ; TP restants : TP1-TP6, TP8, TP10, TP12, TP13, TP16.

### Résultat (fichiers du projet, `reprise_2\final\`)
| Mesure | Avant reprise | Après |
|---|---|---|
| Segments | 439 | **434** (−5) ; 0 hors 45°, 0 aigu, 0 coude hors 45°, 42 < 0,3 mm, 69 < 0,5 mm (63 sorties, 4 alignés, 2 crochets d'origine : OSC1 0,424 mm non touché, 881c2b0b) |
| Empreintes / pastilles | 64 / 209 | 61 / 206 |
| netcompare | 0 | **0** (61 composants, 206 pastilles, 73 nets) |
| DRC projet (canari 78/78, refill, parité) | 0 erreur, 9 avert. | **0 erreur, 0 non connecté, parité 0, 9 avert.** silk_over_copper de bibliothèque ; `silk_overlap` 0 |
| audit_JLC | 0 | **0** cuivre/perçage |
| ERC | 0 erreur, 7 avert. | **0 erreur, 7 avert.** |
| pcbcheck / derog | 24 couvertes | **21 violations, 21 couvertes, 0 non couverte, code 0** (D-002-08 = 11) |
| Largeurs | 0,508 / 1,27 | 0,508 (299) / 1,27 (135) : aucun net changé |
| Vias | 78 | 78 (0,7/0,3), R06 : 7 couverts D-002-04/05/06 (min 0,627 mm) |
| Sérigraphie | 2 paires < 0,30 mm | inchangé : TP13/TP3 0,279 mm ; JP2/« BUS RS-485 » 0,29 mm ; 0 sous tête de vis, 0 sur pastille |
| diff_pcb vs avant reprise | | footprint −3 (TP7, TP9, TP11), segment −5, zone_goutte +3 −4 ; rien d'autre (Edge.Cuts, BACNAT/V1, OSC1/OSC2, JP1, JP2, borniers : 0 touché) |
| diff_sch vs avant reprise | | −3 symboles (TP7, TP9, TP11), −3 global_label (CMD_MES, LOC_5V, CMD_REL_DIR_MAN_RC) ; Relais.kicad_sch : 0 |
| Photos | | `reprise_2\photos\002_rv22_*` regardées : dessus propre (0/45/90/135), plus de liaison longue vers J2 ni sous U3 ; dessous : plan GND plein, sans île |
SHA-256 final : pcb `9013B824871BA20EF76C66D68BAD831B335057522444B8302DFE8C08F6F20754` (1 268 794 o) ; pro `AB1C369D…C82A` ; sch `02C27FFA21460FA916A1725F88484107312B17287BF97D46BE90F79A618EBB1A` (236 738 o) ; Relais `C08E7C5C…16BA9` ; dru `2386A195…36FB`. 0 `.lck`. Aucune mutation MCP après les gouttes ; MCP sans carte chargée.

### Écarts non corrigés (justifiés)
1. Boucles B.Cu d'origine DIR / PCB_OUT / TX1 (ratio > 1,3) : routage d'origine (0 hors 45° d'origine), non créées par la V2 ; justification : topologie U3/U2 saturée en F.Cu (HYPOTHÈSE, NON VÉRIFIÉ par reroutage).
2. « J10 ALIM 5V » à 0,3 mm de J10 et de F1 : ≥ 0,15 imposé (`min_silk_clearance`), aucune place libre ailleurs (bord de carte, trou M3, pastilles) ; ombre en 3D = rendu.
3. TP13 « 5VB » / TP3 « 12V » à 0,279 mm : aucun outil MCP pour l'étiquette `${VALUE}` ; ≥ 0,15 ; à la main si voulu.
4. « 5V PÉD. » / « 5V CTRL » (même net) et « CTRL = BAC-0501 » : NON VÉRIFIÉ, question pour Nathanaël.
5. `.kicad_sch` en LF (anodin) ; aucun dossier parasite créé cette fois (liste de `Conceptions électroniques\` relue).