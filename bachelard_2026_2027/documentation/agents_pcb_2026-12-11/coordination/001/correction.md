# Correction carte 001 — 001_Controlleur_PWM — 2026-12-16

Fichiers de travail : `COORD\001\correction_2026-12-16\<étape>\`. Sauvegarde générale (jamais modifiée) : `CE\_sauvegardes\2026-12-16_1631_avant_corrections\001_Controlleur_PWM\…`. Plan exécuté : `correction_2026-12-16\preparation\PLAN_MCP.json` / `.md`, corrigé par `001\NOTE_CHEF_DE_PROJET.md` (qui prime).

## Tableau récapitulatif (mis à jour à chaque étape)

État à la fin de la FINITION (16.12.2026 22:38). **PCB SHA-256 `D2C81214…FCF9` (1 100 455 o) ; `.kicad_pro` `C4CEE5C1…17F4` (Board Setup complet, 8 clés)**. Contour 75,0 × 88,0 mm, 4 coins R 5 (bas concentriques aux trous M3, haut tangents, centre à 1,000 mm du trou). netcompare 0 ; ERC 0 erreur (1 avertissement, existant) ; DRC (`001_FINAL` + Board Setup) **17, 0 erreur** (16 `silk_over_copper` = 15 traits d'empreintes 001-C04 + 2e « * » de U2, 1 `lib_footprint_mismatch` U4 : À LA MAIN), 0 non connecté, parité 0, DRC avec = sans remplissage ; JLC 65 (6 D-001-08, 42 D-001-09, 16 + 1 ci-dessus ; 0 erreur de cuivre ou de perçage) ; pcbcheck 24 (contour fermé), pcbcheck_derog **code 0** (24/24 couvertes). Gouttes : aucune sur la carte, ni à l'origine ni après régénération (fichier régénéré identique).

| ID | Statut | Avant → après (mesure) | Étape |
|---|---|---|---|
| 001-A01 / A02 `.kicad_dru` | CORRIGÉ | règles du 02.12 (1 623 o, `F0C09BB8…F407`) → `001_FINAL` (4 520 o, 0 CR, `B4D1774F…AE83`) ; canari OUI 118/118 ; `courtyards_overlap` 6 → 0 (J01, J2–J8) ; `silk_overlap` 51 → 15 (J02) | S1 |
| 001-A02 / C01 (classe Default) | CORRIGÉ (classe) | Default track_width 0,3 → 0,508 (clearance 0,3, via 0,7/0,3 déjà en place) | S1 |
| 001-A02 / C01 Board Setup | CORRIGÉ (exception a, `pro_board_setup.py`) | 8 clés : min_track_width 0,2 → 0,381 ; min_hole_clearance 0,25 → 0,35 ; min_hole_to_hole 0,25 → 0,5 ; min_text_height 0,8 → 1,0 ; min_text_thickness 0,08 → 0,15 ; min_silk_clearance 0 → 0,15 ; silk_line_width 0,1 → 0,15 ; silk_text_thickness 0,1 → 0,15 ; `.kicad_pro` `DB323793` → `C4CEE5C1` ; relu à la fin : « rien à changer » | FINITION |
| 001-A04 / A05 TP6 +48V, TP7 +12V, TP8 VBUS | CORRIGÉ (schéma, sync, placement, raccords) | 5 → 8 TP ; pcbcheck « point de test requis absent » 2 → 0 ; R28 mesurée : 4,629 / 5,075 / 3,450 mm ≥ 2,5 ; raccords S2 : TP6 sur cff5e279 coupé au centre, TP7 B.Cu 1,27, TP8 F.Cu 1,27 ; non connectés 2 → 0 | S1 + S2 |
| Q9 valeur U3 | CORRIGÉ | `PIC18F45K22-IP` → `PIC18F45K22-I/PT` (schéma + PCB), netcompare 0 | S1 |
| 001-A06 (R06, 19 vias) | CORRIGÉ (19 déplacés) ; 2 en dérogation nommée (AUX3 4b56235b D-001-05, STR 1f54d28a D-001-06) | pcbcheck R06 25 → 3 (les 3 couverts par D-001-05/06) ; + via GND d5494267 déplacé pour l'étiquette de TP6 | S2 |
| 001-A03 (largeurs, Q1) | CORRIGÉ (499 segments élargis sur place) ; 9 à 0,381 (D-001-10) ; moitié basse +48V à 1,00 (D-001-04) | histogramme 0,30 : 341 / 0,50 : 133 / 1,00 : 57 → 0,381 : 9 / 0,508 : 465 / 1,00 : 1 / 1,27 : 59 ; pistes < 0,381 : 341 → 0 ; DRC `track_width` 199 (plafond) → 0 ; 0 `clearance` créée | S2 |
| Dérogations D-001-02 / D-001-03 | DÉCIDÉES (note du chef de projet § 4) | `proposee` → `decidee` ; pcbcheck_derog : anomalie D-001-01 résolue (0/1 → 1/1, 451 traits) | S2 |
| 001-A07 (20 textes d'empreintes) | CORRIGÉ (19 champs + 1er « * » de U2) ; 2e « * » de U2 À FAIRE À LA MAIN | `move_footprint_text` ×20 (verif 20/20 OK) ; DRC `silk_overlap` 15 → 0 ; 2e « * » da4bfd37 seul à (149,98 ; 89,22), 0,010 mm de R8.2 : 1 `silk_over_copper` (aucun outil MCP) | S3 |
| 001-A08 (U1, « BUS RS-485 », valeur de J2) | CORRIGÉ | référence U1 → (138,3 ; 114,7) ; « BUS RS-485 » h 0,8 → 1,0/0,15 à 90° (180,05 ; 107,9) ; valeur de J2 (1,0 × 0,5 / 0,125) masquée et remplacée par le texte de carte « BATT/PROG » 1,0/0,15 en (119,75 ; 105,0) ; DRC `text_height` 2 → 0, `text_thickness` 1 → 0 ; pcbcheck_derog non couvertes 3 → 0 | S3 |
| 001-C03 (R18, « ICSP -> ») | CORRIGÉ | référence R18 → (146,6 ; 77,85 ; 0°) ; « ICSP -> » h 0,8 → « ICSP » 1,0/0,15 en (119,5 ; 70,4) | S3 |
| Avertissements de sérigraphie (75 au départ) | CORRIGÉS sauf 16 (À LA MAIN) | DRC : 42 `silk_over_copper` + 15 `silk_overlap` + 2 `text_height` + 1 `text_thickness` → 16 `silk_over_copper` (15 traits d'empreintes 001-C04 + 2e « * » de U2) | S3 |
| 001-A11 easter eggs E1/E2/E3 | CORRIGÉ | E1 « PLEIN GAZ = 2,0 ms » F.SilkS 1,5/0,20 ; E2 « KART A L'ENVERS ? » B.SilkS, 134 polygones déjà en miroir (lu à l'endroit par-dessous, rendu vérifié) ; E3 damier 8 × 3 (12 polygones F.SilkS) ; distance au cuivre 48 V ≥ 7,622 mm ; DRC 17 → 17 (listes identiques), netcompare 0 → 0 | S3 |
| ARR-0 vias GND des coins hauts (U03) | CORRIGÉ | c7ae7877 (116 ; 71) et 173b4241 (187 ; 71) : 0,407 mm du futur bord arrondi → 6ed8f8e4 (116,5 ; 71,5) et 1164cdc7 (186,5 ; 71,5), 0,7/0,3 GND : **1,114 mm** ; 0 piste reliée | ARRONDIS |
| ARR-1 / ARR-2 coins arrondis, trait 0,15 | CORRIGÉ | 1 `gr_rect` 0,20 → 4 `gr_line` + 4 `gr_arc` R 5, trait 0,15 ; 75,0 × 88,0 mm inchangé ; bas : concentriques (écart 0,000) ; haut : tangents, écart arc–trou **1,000 mm** (dx 5, dy 6 : point de rapport) | ARRONDIS |
| ARR-3 remplissage | CORRIGÉ | zones GND −1,309 → 0,5005 mm du bord arrondi | ARRONDIS |
| FIN-1 `silk_overlap` révélés par `min_silk_clearance` 0,15 | CORRIGÉ (MCP) | 2 → 0 : référence D1 (176,2 ; 114,02 → 114,22), référence C3 (157,112 ; 83,612 → 156,962 ; 83,212) ; aucun texte masqué | FINITION |
| FIN-2 / 001-C06 `lib_footprint_mismatch` U4 | NON APPLIQUÉ → À LA MAIN (décision) | `edit_component` essayé : retire les 3 polygones F.Cu du logo (absents de la bibliothèque) ⇒ annulé (fichier d'avant lot + `reload_board`) | FINITION |
| FIN-3 gouttes et remplissage | SANS OBJET (contrôlé, exception b) | 0 goutte à l'origine, 0 après régénération ; `--refill-zones --save-board` sur copie : fichier identique octet pour octet ; DRC avec = sans remplissage | FINITION |
| 001-A07 2e « * » de U2, 001-C04 (15 traits d'empreintes), `lib_symbol_mismatch` #FLG01 | À FAIRE À LA MAIN | aucun outil MCP (recherche refaite en FINITION : teardrop, silk, exclude, attribute, fp_line, free, via, text, footprint, symbol, library, delete, bom, dnp, no_connect, zone) | S3 / FINITION |
| D-001-09 (compte) | MIS À JOUR | 36 → 42 `silk_overlap` J2–J8 au DRC JLC avec le Board Setup (0 au DRC du projet) | FINITION |

## Étape S1 — règles, classe Default, schéma (TP6, TP7, TP8, U3), sync, placement (16.12.2026, 21:46–21:51)

### Contrôles de départ (FAITS)
- `NOTE_CHEF_DE_PROJET.md` lue : rien des nets OSC1/OSC2, des fusibles, du schéma de puissance ni des textes BACNAT / V1 n'est touché en S1 (`diff_pcb` : 0 via, 0 segment, 0 texte de carte changé).
- Reprise : aucune sauvegarde `_sauvegarde_2026-12-16_avant_*` dans le projet, aucun `COORD\001\correction.md`, `ETAT_REPRISE.md` (18:45/20:40) : « 001 tout à faire » → départ propre, rien à reprendre.
- `JETON_MCP.txt` avant : « LIBRE / 002 Etape FIN … fin 21:44, jeton libre » ; réécrit « 001 / Etape S1 … debut 21:46 ».
- `*.lck` dans le projet : 0 (avant la série, avant la sync, à la fin).
- SHA-256 du `.kicad_pcb` = celui de la préparation (`PLAN_MCP.json` `pcb_sha256_attendu_au_depart`) : `47BE458E9A4DCD5EAFFD02594EB6628E97215ED051C7B114DA119EDCC3259CE1` (1 026 097 o) → plan à jour, exécuté sans recalcul. La consigne citait « 51BD6BD2… » comme référence de début de session : ce SHA ne correspond à aucun fichier du 001 (sch `1603F5BF…`, pro `4636B604…`, dru `F0C09BB8…`) ; le plan, lui, attend `47BE458E…`, trouvé (`S1\depart\sha256_depart.txt`).
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_regles_schema\` : **91 fichiers, 16 423 589 octets = source** (sans `001_Controlleur_PWM-backups`, `.mcp-backups`, `snapshots`, `_sauvegarde*`) ; contient l'ancien `001_Controlleur_PWM_drc_violations.json` (57 679 o, 10.12) et l'ancien `.kicad_dru` (1 623 o, 02.12).
- `get_backend_state` : aucune carte chargée → `open_project` → boardPath = vrai `001_Controlleur_PWM.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- Mesures de départ (`S1\depart\`) : DRC règles du projet (02.12) canari OUI 118/118, **82** violations (6 `courtyards_overlap` J2–J8, 51 `silk_overlap`, 24 `silk_over_copper`, 1 `lib_footprint_mismatch`), 0 non connecté, parité 0 ; DRC avec `001_FINAL` (`--dru`) **260** = identique à `preparation\dru_validation\FINAL_actuel_resume.txt` ; ERC 1 avertissement (`lib_symbol_mismatch` #FLG01) ; netcompare 0 (69 composants, 226 pastilles, 71 nets) ; pcbcheck **436** (341 pistes < 0,381, 57 alim < 1,27, 25 vias, 7 textes cuivre, 2 textes sérigraphie hauteur, 1 trait de texte, 1 traits, 2 TP requis absents) ; pcbcheck_derog code 1 (3 anomalies : D-001-01, D-001-07 7/10, D-001-10).

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 001-A01 / A02 (règles) | CORRIGÉ | `.kicad_dru` remplacé par `preparation\001_FINAL.kicad_dru` (copie de fichier, hors MCP, autorisée) | 4 520 o, 0 CR, SHA-256 `B4D1774F…AE83` identique à la source ; `drc_copie.py` sans `--dru` sur le projet (`S1\regles\projet_avec_dru_resume.txt`) : canari OUI 118/118, **260** violations = 199 `track_width` (plafond d'affichage ; 341 segments 0,30 selon pcbcheck) + 42 `silk_over_copper` + 15 `silk_overlap` + 2 `text_height` + 1 `text_thickness` + 1 `lib_footprint_mismatch` ; **0 `courtyards_overlap`** (6 avant) ; 0 non connecté. Exactement l'attendu du plan (S1-01). |
| 001-A02 / C01 (classe) | CORRIGÉ | Default track_width 0,3 → 0,508 | `create_netclass(Default, 0.508, 0.3, 0.7, 0.3)` : `persisted: true` ; diff JSON du `.kicad_pro` (sauvegarde → fin, `scripts\001_diff_pro.py`) : **1 clé** changée (`net_settings/classes[0]/track_width`). Le `.kicad_pro` a été réécrit une 2e fois par la sync (19 752 → 19 744 o, mise en forme) : contenu toujours = 1 clé. `set_design_rules` non appelé. |
| Q9 (U3) | CORRIGÉ | Value `PIC18F45K22-IP` → `PIC18F45K22-I/PT` | `edit_schematic_component` ; `diff_sch` : property[Value] de U3 ; sync : `U3: value 'PIC18F45K22-IP' -> 'PIC18F45K22-I/PT'` ; netcompare 0. |
| 001-A04 / A05 (schéma) | CORRIGÉ | 5 → 8 symboles `TestPoint_EPTM:TP` | `diff_sch` (`S1\schema\diff_sch_schema.json`) : +3 symboles TP6 « 48V » (232,41 ; 148,59), TP7 « 12V » (232,41 ; 152,4), TP8 « BUS » (232,41 ; 156,21), empreinte `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` ; +3 `global_label` +48V / +12V / VBUS, tous `snapped_to_pin` sur la broche 1 ; +3 notes « raccord : … » (x 252,73) ; ~rectangle 148de823 fin (281,94 ; 147,32) → (281,94 ; 158,75) ; aucun lib_symbol ajouté (TP déjà embarqué) ; 0 référence en double ; PWR_FLAG 1 → 1, #PWR 25 → 25 ; schéma passé en LF (17 840 CRLF → 0, F5 attendu). `find_wires_crossing_symbols` : 0 fil sur un symbole, 0 broche au milieu d'un fil. Valeurs à 3 caractères acceptées par la note du chef de projet. |
| ERC | 0 erreur | 1 → 1 avertissement (même : `lib_symbol_mismatch` PWR_FLAG #FLG01) | `run_erc` MCP et `kicad-cli sch erc` (dans le projet, sortie `S1\schema\erc_kicadcli_avant_sync.json`) identiques ; le symbole TP ajouté ne crée aucun avertissement. |
| Sync | CORRIGÉ | netcompare 4 → 0 | Avant sync : 3 `composant_absent_du_pcb` (TP6–TP8) + 1 `valeur_differente` (U3) (`S1\schema\netcompare_avant_sync.json`). `sync_schematic_to_board` dryRun : +3 empreintes, 3 nets de pastilles (TP6/1 +48V, TP7/1 +12V, TP8/1 VBUS), 4 mises à jour (Description des 3 TP, Value U3), 0 suppression ; fichier inchangé (1 026 097 o, `47BE458E…`, date 13:47:03). Réel = dryRun. `diff_pcb` (`S1\diff_pcb_S1-03.json`) : +3 empreintes en (0 ; 0), ~U3 Value, rien d'autre. Les 14 pastilles sans net signalées (M3x1–6, J9 ×2, J1 ×2, D2 ×4 de pâte seule) sont inchangées. |
| 001-A04 / A05 (placement, Q4) | CORRIGÉ | 3 TP en (0 ; 0) → positions du plan | Lot S1-04 (3 `move_component` en 1 message) : TP6 (132,6 ; 130,0) 0°, TP7 (177,5 ; 119,25) 90°, TP8 (171,0 ; 90,0) 90°, F.Cu ; `001_prep_verif_lot.py --lot S1-04` : 3/3 OK, code 0 ; `get_component_pads TP8` : pastille 1 VBUS (171 ; 90), 2,2 mm, perçage 1,0. TP8 à (171,0 ; 90,0) et non (172,5 ; 90,0) : position B01 refusée par la simulation (étiquette et raccord), décalage 1,50 mm (plan § 3). |
| R28 (Q4) | MESURÉ OK | bord du TP → cuivre nu d'un autre net ≥ 2,5 mm | `scripts\001_s1_r28.py` (nouveau ; py_compile et pyflakes 0) sur le fichier réel (`S1\r28_mesure.txt`) : TP6 **4,629 mm** (C14.2 GND_BAT), TP7 **5,075 mm** (D1.2), TP8 **3,450 mm** (U3.12) = valeurs de la préparation. Vias d'un autre net (sous vernis, pour info) : 2,094 / 3,051 / 2,709 mm. TP8 posé, condition R28 remplie. |
| Étiquettes (S1-05) | CORRIGÉ | étiquette F.SilkS « 48V » de TP6 (3,9 ; 0) → (2,4 ; 2,1) relatif, soit (135,0 ; 132,1) ; référence C14 (130,2 ; 130,9) → (130,2 ; 144,1) | `move_footprint_text` : réponse `layer: F.Silkscreen` pour TP6 (la première étiquette `${VALUE}` est bien celle de sérigraphie, pas de repli nécessaire) ; `diff_pcb` : 2 champs déplacés, rien d'autre. |

### Mesures de fin d'étape S1 (FAITS, `S1\fin\`)
- **netcompare** : **0** différence (72 composants, 72 empreintes, 229 pastilles, 71 nets) (`netcompare_fin.json`).
- **ERC** (kicad-cli via `drc_copie.py`, = `run_erc` MCP) : 0 erreur, 1 avertissement (identique au départ).
- **DRC** (`drc_copie.py`, `.kicad_dru` du projet = 001_FINAL, canari OUI 118/118, zones re-remplies, parité) : **263** = les 260 de S1-01 + 3 temporaires prévues par le plan autour de TP6 (`shorting_items` et `hole_clearance` étiquette cuivre « 48V » de TP6 (sans net) / via GND d5494267 (137,2 ; 129,7), `via_dangling` d5494267) ; parité 0 ; **2 non connectés** = TP7 (+12V) et TP8 (VBUS), raccords prévus en S2. Le via d5494267 est déplacé en (137,20 ; 128,15) au lot S2-02 du plan.
- **DRC `audit_JLC.kicad_dru`** (`fin_JLC_resume.txt`) : canari OUI 118/118, 106 violations (6 `courtyards_overlap` J2–J8 : règle JLC sans J01, 51 `silk_overlap`, 42 `silk_over_copper`, 2 `text_height`, 1 `text_thickness`, 1 `lib_footprint_mismatch`, et les 3 temporaires de TP6), 2 non connectés (mêmes).
- **pcbcheck** : 436 → **437** ; « point de test requis absent » 2 → **0** (12V_bus : +12V, VBUS ; +48V : +48V) ; « texte cuivre hauteur < 1,50 mm » 7 → 10 (+3 étiquettes `${VALUE}` des TP) ; le reste inchangé (341 pistes < 0,381, 57 alim < 1,27, 25 vias : S2).
- **pcbcheck_derog** (`derog_fin.json`) : 437 = 14 couvertes + **423 non couvertes = 341 + 57 + 25, toutes du cuivre de S2** ; anomalie D-001-07 résolue (7/10 → 10/10 avec les 3 étiquettes de TP) ; 2 anomalies restantes D-001-01 (0/1, segment +48V à 1,00 non encore isolé : S2) et D-001-10 (0/9) ; code 1 (attendu avant S2).
- **diff_pcb** (sauvegarde S1 → fin, `diff_pcb_fin.json`) : +3 empreintes TP6–TP8, ~U3 (Value), ~C14 (position de la référence), **rien d'autre** (0 via, 0 segment, 0 zone, 0 texte de carte) ; CRLF conservées (29 618 → 29 951, 0 LF seule) ; 1 026 097 → 1 033 555 o.
- **diff_sch** racine (sauvegarde → fin, `diff_sch_fin.json`) : +9 / −0 / ~2 (détail ci-dessus).
- **Fichiers hors MCP** : `001_Controlleur_PWM_drc_violations.json` du projet non touché (57 679 o, SHA `22A949C4…C63A` = sauvegarde) ; `run_drc` MCP et `snapshot_project` non utilisés ; 6 fichiers `.mcp-backups` créés (sync + 3 déplacements + 2 champs).
- Projet MCP fermé : `is_dirty` false puis `close_project(save=false)` ; 0 `.lck`.
- **SHA-256 fin** (`S1\fin\sha256_fin.txt`) : pcb `E25F435EC1FF126E92A367F7C11E5A11A4B5A94DEA46FA0CFF1EDF09066F0168` (1 033 555 o), sch `5F15980C898C83B97DDAB774D037441E7F1A820092FE77ABFF5F7630D24BEB70` (325 669 o), pro `DB32379395A01EDF4E2F69CA36AFE8AD1D90F9E2D7CF671A2295D624108E909F` (19 744 o), dru `B4D1774FB6B3FD82F866A5E9FDC21D48A203EFB16A6935636AE23BD0ADE1AE83` (4 520 o), fp-lib-table `9CB9487E…1D69` et sym-lib-table `78BE89F8…7F1F` (inchangées).

### HYPOTHÈSES
- La 2e réécriture du `.kicad_pro` (21:49:21) vient de `sync_schematic_to_board` (même constat sur le 002) : contenu identique hors mise en forme (cause exacte NON VÉRIFIÉE).
- Le `shorting_items` « <pas de net> / GND » de l'étiquette cuivre de TP6 n'est pas un court-circuit entre deux nets (le texte n'est relié à aucune pastille) ; il disparaît quand le via d5494267 est déplacé (simulation de la préparation, non revérifié ici).

### RECOMMANDATIONS pour S2/S3
- S2 doit partir du PCB `E25F435E…0168` (et non `47BE458E…`) : seules 3 empreintes ont été ajoutées et 2 champs déplacés ; aucun uuid de via ou de segment du plan n'a changé (`diff_pcb` : 0 via, 0 segment) → le plan S2 reste applicable tel quel.
- S2-00 : `set_design_rules(viaDiameter 0.7, viaDrill 0.3)` à refaire à l'ouverture (perdu au rechargement) ; note du chef de projet : vias VDD 0,8/0,4 juste avant leur `add_via`, contrôle de `size`/`drill`.
- `derogations.json` : passer D-001-02 et D-001-03 à « decidee » (note du chef de projet § 4) ; recompter D-001-01 et D-001-10 après S2.

## Étape S2 — cuivre : 19 vias (A06), raccords des TP, largeurs (A03) (16.12.2026, 21:56–22:08)

### Contrôles de départ (FAITS)
- Reprise : `ETAT_REPRISE.md` (20:40) et `JETON_MCP.txt` (« LIBRE / 001 Etape S1 … fin 21:52 ») lus ; fin de `correction.md` = section S1 seule ; aucune sauvegarde `_avant_pcb_cuivre` dans le projet → S2 jamais commencée, départ propre, rien à reprendre ni à dédoublonner.
- SHA-256 du `.kicad_pcb` au départ = fin de S1 : `E25F435E…0168` (1 033 555 o). 0 `.lck`. `JETON_MCP.txt` réécrit « 001 / Etape S2 … debut 21:56 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_pcb_cuivre\` (`scripts\002_sauvegarde_serie.ps1`) : **91 fichiers, 16 421 609 o = source, 0 SHA-256 différent** ; contient `001_Controlleur_PWM_drc_violations.json` (57 679 o).
- Mesures de départ = mesures de fin de S1 (même SHA) : DRC 263, 2 non connectés, pcbcheck 437.
- `get_backend_state` : aucune carte → `open_project` (vrai `.kicad_pro`) → boardPath = vrai `.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- Plan exécuté sans recalcul : `PLAN_MCP.json` S2 (34 lots, 611 appels) ; la note du chef de projet ne modifie pas S2 sauf les vias VDD (appliqué tel quel).

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| S2-00 taille des vias | FAIT | session 0,7/0,3 | `set_design_rules(viaDiameter 0.7, viaDrill 0.3)` puis `get_design_rules` : 0,7 / 0,3 ; `clearance` non passé |
| 001-A06 (Q3) suppression | FAIT | 20 vias + 31 segments + cff5e279 supprimés (lots S2-01-01/02/03 : 20 + 20 + 12 `delete_trace`) | `diff_pcb` par lot : segments 531 → 499, vias 118 → 98, 0 autre changement ; `001_prep_verif_lot.py` 52/52 OK |
| 001-A06 (Q3) nouveaux vias | CORRIGÉ | 18 vias 0,7/0,3 (S2-02-01) + 2 vias VDD 0,8/0,4 (S2-03) aux positions du plan (19 vias R06 + d5494267 pour TP6) | toutes les réponses `add_via` : size/drill attendus (0,7/0,3 ×18 ; **0,8/0,4 ×2** : `viaDrill` de `set_design_rules` est bien appliqué, aucun via à reposer à la main) ; session remise à 0,7/0,3 ; `diff_pcb` : +18 puis +2 vias ; verif 20/20 OK. Nouveaux uuid VDD : a86bd27f (147,708 ; 109,661), 4cbc8d6a (167,075 ; 99,075) |
| 001-A06 pistes re-tendues | CORRIGÉ | 31 segments recréés à 0,508 (même net, même couche, extrémités du plan) | S2-04-01 (20) + S2-04-02 (11) `route_trace` ; `diff_pcb` +20 / +15 segments ; verif 35/35 OK ; un seul arrondi : extrémité (144,9 ; 129,699999) du segment GND recréé pour 68ba2e64 (1 nm, 0 `track_dangling` au DRC) |
| AUX3 4b56235b et STR 1f54d28a (001-C02) | DÉROGATION NOMMÉE (Q3) | non touchés | D-001-05 (0,800 mm) et D-001-06 (0,850 / 0,897 mm) couvrent les 3 R06 restants (pcbcheck_derog OK 1/1 et 2/2) ; le re-routage local 001-C02 n'est pas fait (Q3 = dérogation) |
| 001-A04/A05 raccord TP6 | CORRIGÉ | cff5e279 (1,00 mm, 11,5 mm) coupé au centre de TP6 | 2 `route_trace` +48V F.Cu : (132,6 ; 127,6)–(132,6 ; 130,0) **1,27** et (132,6 ; 139,1)–(132,6 ; 130,0) **1,00** (D-001-04, il manque 0,035 mm contre C14.2 à 1,27) |
| 001-A04/A05 raccords TP7 / TP8 | CORRIGÉ | non connectés 2 → **0** | TP7 +12V B.Cu (177,5 ; 119,25)–(174,4 ; 119,25) 1,27 ; TP8 VBUS F.Cu (171,0 ; 90,0)–(174,8 ; 90,3) 1,27 ; DRC intermédiaire `S2\apres_vias\` : 260 violations (= 260 de S1-01 : les 3 temporaires de TP6 ont disparu), **0 non connecté**, 0 `clearance`, 0 `via_dangling`, 0 `track_dangling` |
| 001-A03 (Q1) largeurs | CORRIGÉ | 499 `modify_trace` en 25 lots (20 × 24 + 19) | `diff_pcb` par lot : « segment : width » = nombre d'appels (20 ou 19), uuid conservés, 0 autre changement ; verif 499/499 OK ; `001_prep_verif_lot.py --etape S2` : **606/606 appels vérifiés OK, 0 ÉCHEC** (les 5 autres appels n'ont pas de vérification : 3 `set_design_rules`, 1 `get_design_rules`, 1 `refill_zones`) |
| Descente des segments trop larges | SANS OBJET | 0 nouvelle violation d'isolation après élargissement | DRC fin : 0 `clearance`, 0 `hole_clearance`, 0 `track_width` → aucun segment à redescendre ; les 56 segments 1,00 → 1,27 restent à 1,27 |
| S2-06 remplissage | FAIT | 2 zones re-remplies | `refill_zones` : « 2 zones » ; `diff_pcb` S2-06 : 0 objet changé (remplissage seul, 1 035 590 → 1 052 661 o) |
| Dérogations D-001-02 / D-001-03 | DÉCIDÉES | `proposee` → `decidee` (texte de décision = note du chef de projet § 4) ; `a_completer` de D-001-01 remplacé par le compte confirmé (451) | `derogations.json` relu en JSON (OK) ; pcbcheck_derog : 0 anomalie |

Histogramme des largeurs (pcbcheck, FAIT) : **avant** 531 segments {0,30 : 341 ; 0,50 : 133 ; 1,00 : 57} → **après** 534 segments {0,381 : 9 ; 0,508 : 465 ; 1,00 : 1 ; 1,27 : 59}. 465 = 332 (0,30 → 0,508) + 133 (0,50 → 0,508) ; 59 = 56 (1,00 → 1,27) + moitié haute de cff5e279 + raccords TP7 et TP8 ; 1,00 : 1 = moitié basse de cff5e279 (D-001-04) ; 0,381 : 9 = D-001-10. Pistes < 0,381 : **341 → 0**.

Quartz (OSC1 / OSC2) : aucun objet déplacé, supprimé ni re-routé (`diff_pcb` : 0 segment OSC retiré ou ajouté, 0 via OSC). Les 16 segments OSC1/OSC2 B.Cu à 0,30 ont été élargis **sur place** à 0,508 par `modify_trace` (tracé et extrémités inchangés), comme prévu par Q1 (341 segments) et par le plan ; sans cela le critère « 0 piste < 0,381 » et la règle U02 auraient échoué sur 16 segments.

### Mesures de fin d'étape S2 (FAITS, `S2\fin\`)
- **netcompare** : **0** différence (72 composants, 72 empreintes, 229 pastilles, 71 nets) (`netcompare_fin.json`).
- **ERC** (kicad-cli, `drc_copie.py`) : 0 erreur, 1 avertissement (`lib_symbol_mismatch` #FLG01, existant).
- **DRC** (`drc_copie.py`, `.kicad_dru` du projet = 001_FINAL, canari OUI 118/118, zones re-remplies, parité) : 263 → **61, 0 erreur** = 42 `silk_over_copper` + 15 `silk_overlap` + 2 `text_height` + 1 `text_thickness` + 1 `lib_footprint_mismatch` (tous des avertissements traités en S3 ou à la main) ; `track_width` 199 → 0 ; **0 non connecté**, parité 0 (`fin_resume.txt`).
- **DRC `audit_JLC.kicad_dru`** : 106 → **103** (6 `courtyards_overlap` J2–J8 hors règles J01 dans ce fichier, D-001-08 ; 51 `silk_overlap` ; 42 `silk_over_copper` ; 2 `text_height` ; 1 `text_thickness` ; 1 `lib_footprint_mismatch`) ; 0 erreur de cuivre ou de perçage ; 0 non connecté (`fin_JLC_resume.txt`).
- **pcbcheck** : 437 → **27** {piste puissance < 1,27 : 1 ; signal < 0,508 hors pied QFP : 9 ; R06 : 3 ; texte sérigraphie trait < 0,150 : 1 ; texte sérigraphie hauteur < 1,00 : 2 ; texte cuivre < 1,50 : 10 ; traits de sérigraphie : 1} ; vias 118 {0,7/0,3 : 106 ; 0,8/0,4 : 10 ; 1/0,5 : 2}.
- **pcbcheck_derog** (`derog_fin.json`) : **24 couvertes, 3 non couvertes** (« BUS RS-485 » h 0,8 et « ICSP -> » h 0,8 : S3-02 ; valeur de J2 trait 0,125 : S3 / note du chef de projet) ; **0 anomalie** (D-001-01 0/1 → 1/1 ; D-001-04 1/1 ; D-001-10 9/9) ; code 1 attendu avant S3.
- **diff_pcb** sauvegarde S2 → fin (`diff_pcb_fin.json`) : segments 531 → 534 (+35 −32 ~499 width), vias 118 → 118 (+20 −20), **rien d'autre** (0 empreinte, 0 zone, 0 texte) ; CRLF conservées (29 951 → 30 152, 0 LF seule) ; 1 033 555 → 1 052 661 o.
- **Fichiers hors MCP** : `001_Controlleur_PWM_drc_violations.json` du projet non touché (`22A949C4…C63A`, 09:54:57 le 10.12) ; `run_drc` et `snapshot_project` non utilisés ; `.kicad_pro` réécrit à 22:07:09 (fermeture ou remplissage) mais SHA identique à la fin de S1 (`DB323793…909F`) ; `.mcp-backups` : 6 → 20 fichiers.
- Projet fermé : `is_dirty` false puis `close_project(save=false)` ; 0 `.lck`.
- **SHA-256 fin** (`S2\fin\sha256_fin.txt`) : pcb `6B4B245805E5DB300E3919936B520C2D6B8DB19E61C0E580E223B215F3F1D838` (1 052 661 o) ; sch `5F15980C…EB70`, pro `DB323793…909F`, dru `B4D1774F…AE83`, fp-lib-table `9CB9487E…1D69`, sym-lib-table `78BE89F8…7F1F` inchangés ; `derogations.json` `03EBB3D7…CC1E`.

### HYPOTHÈSES
- Effet de l'élargissement des pistes du quartz (16 segments OSC1/OSC2, 0,30 → 0,508 mm) : estimation plaque seule sur 1,6 mm de FR-4 (εr ≈ 4,5 ; 0,0249 pF/mm²) et environ 19,6 mm de pistes (13,0 + 6,6 mm, `simulation_routage_v2\README.md`) : +0,208 mm × 19,6 mm ≈ 4,1 mm² ≈ **+0,10 pF**, soit environ +0,7 % de la charge de 13,9 pF (décalage de quelques ppm, contre 20 000 ppm tolérés par l'UART). NON VÉRIFIÉ par simulation ni par mesure.
- La 1re sauvegarde de `derogations.json` n'a pas été faite avant édition ; l'état d'avant est `preparation\derogations_001_propose.json` (même taille 10 360 o, SHA `3A1708B2…B404`) : identité de contenu NON VÉRIFIÉE.
- `.mcp-backups` n'a gagné que 14 fichiers pour environ 600 mutations : le serveur limite probablement le nombre de copies (cause NON VÉRIFIÉE) ; la sauvegarde de série et les copies `S2\<lot>_avant.kicad_pcb` (34 copies) servent de filet.

### RECOMMANDATIONS pour S3 / FINITION
- S3 part du PCB `6B4B2458…D838` ; S3 ne touche que des champs, des textes et des graphismes : le plan S3 reste applicable tel quel (aucun uuid d'empreinte ou de texte n'a changé en S2).
- Les 20 vias posés par le MCP ont `(free yes)` et pas de bloc `teardrops` (MCP_CAPACITES) : la FINITION (exception b, `kicad-cli pcb drc --refill-zones --save-board` sur copie) doit les vérifier.
- Après S3, pcbcheck_derog doit passer à 0 non couvert si « BUS RS-485 », « ICSP » et la valeur de J2 sont traités (sinon la valeur de J2 reste à la main).

## Étape S3 — sérigraphie (A07, A08, C03), easter eggs (A11), contrôle final (16.12.2026, 22:12–22:19)

Fichiers : `COORD\001\correction_2026-12-16\S3\` (`<lot>_avant.kicad_pcb`, `diff_<lot>.json/.txt`, `verif_<lot>.txt`, `batt_candidats.json`, `textes\` DRC t1, `eggs_avant\`, `eggs_apres\` (DRC, netcompare, distances au 48 V, rendus PNG), `fin\`).

### Contrôles de départ (FAITS)
- Reprise : `JETON_MCP.txt` « LIBRE / 001 Etape S2 … fin 22:09 » ; fin de `correction.md` = section S2 ; aucune sauvegarde `_avant_textes_serigraphie` → S3 jamais commencée, départ propre.
- SHA-256 du `.kicad_pcb` au départ = fin de S2 `6B4B2458…D838` (1 052 661 o) ; 0 `.lck` ; `JETON_MCP.txt` réécrit « 001 / Etape S3 … debut 22:12 ».
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_textes_serigraphie\` (`scripts\002_sauvegarde_serie.ps1`) : **91 fichiers, 16 440 715 o = source, 0 SHA-256 différent**.
- `get_backend_state` : aucune carte → `open_project` (vrai `.kicad_pro`) → boardPath = vrai `.kicad_pcb`, `dirty false`, `diskChangedExternally false`.
- Mesures de départ = fin de S2 (même SHA) : DRC 61 (42 `silk_over_copper`, 15 `silk_overlap`, 2 `text_height`, 1 `text_thickness`, 1 `lib_footprint_mismatch`), pcbcheck 27, pcbcheck_derog 3 non couvertes.
- Plan exécuté sans recalcul (`PLAN_MCP.json` S3-01-01, S3-01-02, S3-02, S3-03, S3-04), complété par un lot S3-02b pour la décision du chef de projet sur J2 (absent du plan).

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| 001-A07 (S3-01-01) | CORRIGÉ | 20 champs déplacés : références C1, C12, C4, C5, C7, C8, R11, R12, R13, R14, R16, R17, R19, R3, R4, R8, Y1 (B.SilkS, miroir conservé), J1, J9 (F.SilkS), 1er « * » de U2 (650e2abf) → (146,75 ; 94,3 ; 90°) | 20 `move_footprint_text` dans un même message ; `diff_S3-01-01` : footprint ~20 (19 `property/at` + 1 `fp_text/at`), rien d'autre ; `001_prep_verif_lot.py` **20/20 OK** |
| 001-A07, 2e « * » de U2 | **À FAIRE À LA MAIN** (limite du MCP prouvée) | da4bfd37 (B.SilkS) reste seul à sa position d'origine (149,978 ; 89,219) : 1 `silk_over_copper` à **0,010 mm** de R8.2 [GND] (149,15 ; 88,6) | `component.py::_find_footprint_text` (l. 2615–2642) rend toujours le **premier** texte dont le contenu vaut « * » (650e2abf) ; `delete_graphic` / `update_graphic` ne parcourent que `board.GetDrawings()` (`board\outline.py` l. 289 et 315), pas les objets d'empreinte ; `search_tools` « silk » → 0, « text » et « footprint » → aucun outil d'édition de texte d'empreinte par uuid |
| 001-A08 / C03 (S3-01-02) | CORRIGÉ | référence U1 (138,0 ; 111,95) → (138,3 ; 114,7) ; référence R18 → (146,6 ; 77,85 ; 0°) | `diff_S3-01-02` : footprint ~2, rien d'autre |
| 001-A08 « BUS RS-485 » (S3-02) | CORRIGÉ | 6aced156 h 0,8 (181,5 ; 101,3) → fcf63ca4 « BUS RS-485 » F.SilkS 1,0/0,15 à 90° (180,05 ; 107,9) | `delete_graphic` + `add_board_text` ; `diff_S3-02` : gr_text +2 −2 |
| 001-C03 « ICSP -> » (S3-02) | CORRIGÉ | 00e7ef6f « ICSP -> » h 0,8 → 3459bde8 « ICSP » 1,0/0,15 (119,5 ; 70,4) (sans flèche : place manquante, plan) | idem ; rendu `eggs_apres\dessus_haut.png` : « ICSP » au-dessus de J1 |
| 001-A08 valeur de J2 (S3-02b, note du chef de projet) | CORRIGÉ | champ Value 635af481 « BATT/PROG » (1,0 × 0,5 / trait 0,125, (117,5 ; 103,0)) → masqué (`hide yes`) ; nouveau texte de carte ca67ec71 « BATT/PROG » F.SilkS 1,0/0,15 en (119,75 ; 105,0), 0° | même place impossible : le texte 1,0 × 1,0 fait ≈ 8,25 mm de large contre ≈ 4,2 mm pour le champ 1,0 × 0,5 ; recherche `scripts\001_s3_batt.py` (filtre de `001_prep_textes.py`, rayon 5 mm, pas 0,25) : 60 positions, la plus proche à 3,01 mm (sous la rangée de J2) ; confirmé par DRC t1 : 0 violation sur ca67ec71 ; `move_footprint_text(J2, value, visible=false)` : `diff_S3-02b` = `property[Value]/hide` + 1 gr_text, rien d'autre |
| Avertissements de sérigraphie restants | 16 À LA MAIN | DRC t1 (après S3-02b) : 61 → **17** = 16 `silk_over_copper` + 1 `lib_footprint_mismatch` ; 0 `silk_overlap`, 0 `text_height`, 0 `text_thickness` | `S3\textes\t1_resume.txt` ; 15 `silk_over_copper` = traits internes d'empreintes (F1 ×4, F2 ×4, F3 ×4, D3 ×1, C6/F1.1 ×1, U1/F1.2 ×1, 0,000–0,094 mm, 001-C04) + 2e « * » de U2 ; aucun outil MCP sur les `fp_line` / `fp_text` (voir ci-dessus) |
| 001-A11 easter eggs (S3-03, en dernier) | CORRIGÉ | E1 0851f07d « PLEIN GAZ = 2,0 ms » F.SilkS 1,5/0,20 (164,0 ; 151,6) ; E3 damier 8 × 3 : 12 `gr_poly` F.SilkS (169,325–177,175 ; 80,325–83,175, carrés 0,85 + trait 0,15 = 1,0 mm) ; E2 « KART A L'ENVERS ? » : 134 `gr_poly` B.SilkS déjà en miroir (151,45–176,55 ; 150,8–152,4) | `add_board_text`, `import_svg_logo` ×2 suivis chacun de `reload_board` ; `diff_S3-03` : **+1 gr_text, +146 gr_poly**, rien d'autre ; rendu kicad-cli `--mirror` de B.SilkS (`eggs_apres\E2_dessous_miroir_zoom.png`) : E2 lisible à l'endroit vu de dessous ; `scripts\001_s3_eggs.py` : distance au cuivre des nets « 48V » (36 objets, toutes couches) **7,622 mm** (E1, pad D3.1 +48V), 7,769 mm (E2), 50,743 mm (E3) ≥ 3 mm |
| Contrôle avant / après easter eggs | IDENTIQUE | DRC 17 → 17, 18 lignes de violations (DRC + ERC) comparées : **0 différence** ; netcompare 0 → 0 | `eggs_avant\drc_reference_t1_resume.json` (PCB de t1 = PCB juste avant les eggs, SHA `45C4A99C…0ABD`), `eggs_apres\eggs_apres_resume.txt`, `netcompare.json` ×2 |
| S3-04 fin | FAIT | `refill_zones` (2 zones) ; `save_board` sans argument ; `get_backend_state` : `dirty false`, `diskChangedExternally false` ; `close_project(save=false)` | fichier repassé en CRLF par la mutation SWIG (31 927 CRLF, 0 LF seule) |

### Mesures de fin d'étape S3 (FAITS, `S3\fin\`)
- **netcompare** : **0** différence (72 composants, 72 empreintes, 229 pastilles, 71 nets).
- **ERC** (kicad-cli) : 0 erreur, 1 avertissement (`lib_symbol_mismatch` #FLG01, existant). Schéma non modifié en S3 (`diff_sch` sauvegarde S3 → fin : 0 ; SHA `5F15980C…EB70`).
- **DRC** (`drc_copie.py`, `001_FINAL`, canari OUI 118/118, zones re-remplies, parité) : 61 → **17, 0 erreur** = 16 `silk_over_copper` + 1 `lib_footprint_mismatch` (U4 logo, 001-C06) ; **0 non connecté**, parité 0.
- **DRC `audit_JLC.kicad_dru`** : 103 → **59** = 6 `courtyards_overlap` J2–J8 (D-001-08) + 36 `silk_overlap` J2–J8 (D-001-09) + 16 `silk_over_copper` + 1 `lib_footprint_mismatch` ; 0 erreur de cuivre ou de perçage, 0 non connecté.
- **pcbcheck** : 27 → **24** {piste puissance < 1,27 : 1 (D-001-04) ; signal < 0,508 hors pied QFP : 9 (D-001-10) ; R06 : 3 (D-001-05/06) ; texte cuivre < 1,50 : 10 (D-001-07) ; traits de sérigraphie < 0,15 : 1 agrégée (490 traits = 451 + 3 + 36, D-001-01/02/03)} ; textes sérigraphie : h min **1,0**, trait min **0,15** ; 8 TP ; BACNAT True.
- **pcbcheck_derog** : **24 couvertes, 0 non couverte, code 0**, aucune anomalie (`derog_fin.json`) ; `derogations.json` non modifié en S3.
- **diff_pcb (sauvegarde S3 → fin)** (`diff_pcb_serie.txt/.json`) : footprint ~23 (21 `property/at`, 1 `fp_text/at`, 1 `property/hide`), gr_text 8 → 10 (+4 −2), gr_poly 0 → 146 ; **0 segment, 0 via, 0 zone** changés ; CRLF conservées.
- **diff_pcb (sauvegarde GÉNÉRALE → fin)** (`diff_pcb_generale.txt/.json`) : footprint 69 → 72 (+3 TP, ~25), gr_text 8 → 10 (+4 −2), gr_poly +146, segment 531 → 534 (+35 −32 ~499 largeur), via 118 → 118 (+20 −20) ; aucune zone modifiée ; textes BACNAT / V1, fusibles, nets OSC1/OSC2 : non touchés en S3.
- **Fichiers hors MCP** : `_drc_violations.json` du projet non touché (`22A949C4…C63A`) ; `run_drc` et `snapshot_project` non utilisés ; `.kicad_pro` réécrit à 22:18:19 (fermeture) mais SHA identique (`DB323793…909F`) ; `.mcp-backups` : 20 → 20 fichiers.
- **SHA-256 fin** (`S3\fin\sha256_fin.txt`) : pcb `CF3092976C8DBAD4FA2F1301BD7752443BA01D63B50968EFDCBCFF03B81DF821` (1 090 793 o) ; sch `5F15980C…EB70`, pro `DB323793…909F`, dru `B4D1774F…AE83`, fp-lib-table `9CB9487E…1D69`, sym-lib-table `78BE89F8…7F1F`, `derogations.json` `03EBB3D7…CC1E` inchangés.

### HYPOTHÈSES
- La boîte des textes de `001_lib.text_box` est approchée (par excès) ; la position de « BATT/PROG » a été confirmée par le DRC (0 violation), pas seulement par la recherche géométrique.
- La distance des easter eggs au 48 V est mesurée toutes couches confondues (prudent) ; les zones (GND seulement) ne sont pas comptées.

### RECOMMANDATIONS pour ARRONDIS / FINITION
- ARRONDIS part du PCB `CF309297…F821`. E2 (y ≤ 152,4) et E1 (y ≤ 152,713) sont près du bas de la carte : contrôler leur distance au nouveau contour (≥ 0,5 mm) après les arcs.
- FINITION : Board Setup par `pro_board_setup.py` (exception a, dont `min_track_width` 0,381 et `min_silk_clearance` 0,15 : refaire le DRC, car `min_silk_clearance` peut révéler de nouveaux `silk_overlap`, constat 003/004) ; gouttes par l'exception b ; les 20 vias posés par le MCP sont « libres » et sans `teardrops`.
- À la main (voir `A_FAIRE_A_LA_MAIN.md` § 5) : 2e « * » de U2, 15 traits d'empreintes (001-C04), `lib_footprint_mismatch` U4 et `lib_symbol_mismatch` #FLG01.

## Étape ARRONDIS — coins arrondis alignés sur les trous M3 (16.12.2026, 22:22–22:28)

Demande de Nathanaël (16.12, 19:22) : « que tous mes PCB aient des coins arrondis alignés avec les trous pour les vis ». Règle du chef de projet : ne jamais déplacer un trou, ne pas changer les dimensions extérieures ; dx = dy → arc concentrique ; sinon arc tangent de rayon min(dx, dy), centre au plus près du trou, écart rapporté. Fichiers : `COORD\001\correction_2026-12-16\arrondis\` (`mesures_avant.json/.txt`, `mesures_avant_controle.txt`, `vias_candidats.txt`, `ARR-0_avant.kicad_pcb`, `ARR-1_avant.kicad_pcb`, `diff_ARR-0.json/.txt`, `fin\`). Scripts réutilisés tels quels : `arrondis_coins.py`, `003_arrondis_controle.py`, `002_arrondis_bande_haut.py`, `002_sauvegarde_serie.ps1`, `diff_pcb.py`, `drc_copie.py`, `004_drc_compare.py`, `netcompare.py`, `pcbcheck.py`, `pcbcheck_derog.py`. Nouveau script, en lecture seule : `scripts\001_arrondis_vias.py` (contrôle d'une position de via : bord arrondi, cuivre d'un autre net, hole_clearance, hole_to_hole, R06, zones ; py_compile 0, pyflakes 0, exécuté code 0).

### Contrôles de départ (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE / 001 Etape S3 … fin 22:20 » ; aucune sauvegarde `avant_arrondis`, aucune section ARRONDIS ici ; PCB `CF309297…F821` = fin de S3 ⇒ étape jamais commencée, rien à reprendre.
- `JETON_MCP.txt` : « 001 / Etape ARRONDIS … debut 2026-12-16 22:22 ». `*.lck` : 0 (22:22, avant l'écriture, à la fin) ; aucun processus KiCad.
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_arrondis\` : **91 fichiers, 16 478 847 o** = source, 0 SHA-256 différent.
- `get_backend_state` : aucune carte → `open_project` du vrai `.kicad_pro` → `boardPath` = vrai `001_Controlleur_PWM.kicad_pcb`, `dirty false`, `diskChangedExternally false`. `get_design_rules` : via de session 0,7/0,3 (pas de `set_design_rules` nécessaire).

### Mesures (FAITS : fichier + `list_graphics("Edge.Cuts")` + `get_component_pads`, concordants)
- Contour avant : **1 `gr_rect`** Edge.Cuts 7be2e15e, (114 ; 69)–(189 ; 157), trait 0,20 mm ⇒ **75,0 × 88,0 mm**.
- Trous des coins : 4 × entretoise M3 (M3x3, M3x2, M3x5, M3x6), pastille `npth` ronde 3,2 / perçage 3,2 au centre de l'empreinte (`get_component_pads` : mêmes centres).

| Coin | Trou (centre) | dx (bord latéral) | dy (bord haut/bas) | Rayon | Centre de l'arc | Écart arc – trou | Verdict |
|---|---|---|---|---|---|---|---|
| haut-gauche (114 ; 69) | M3x3 (119,000 ; 75,000) | 5,000 | **6,000** | 5,00 | (119,000 ; 74,000) | **1,000 mm** | tangent, non concentrique (point de rapport) |
| haut-droit (189 ; 69) | M3x2 (184,000 ; 75,000) | 5,000 | **6,000** | 5,00 | (184,000 ; 74,000) | **1,000 mm** | tangent, non concentrique (point de rapport) |
| bas-gauche (114 ; 157) | M3x5 (119,000 ; 152,000) | 5,000 | 5,000 | 5,00 | (119,000 ; 152,000) | 0,000 mm | concentrique exact |
| bas-droit (189 ; 157) | M3x6 (184,000 ; 152,000) | 5,000 | 5,000 | 5,00 | (184,000 ; 152,000) | 0,000 mm | concentrique exact |

- **Défaut trouvé avant écriture (U03)** : 2 vias GND de couture 0,7/0,3, c7ae7877 (116 ; 71) et 173b4241 (187 ; 71), à 2,0 mm des deux bords du coin, auraient été à **0,407 mm** du bord arrondi (< 0,5). Aucune piste n'y est reliée (0 segment dont une extrémité est à ces points) ; ils ne servent qu'à coudre les 2 zones GND.
- Autres objets autour des coins (fenêtre 10 mm, distance au futur bord, demi-trait compris ; `mesures_avant_controle.txt`) : remplissages GND 49eb8460 (F.Cu) et e5c15c0c (B.Cu) 0,5005 → −1,309 mm (re-remplissage) ; sérigraphie : traits B.SilkS des entretoises 2,086 mm (haut, perte 0,064) et 1,725 mm (bas, perte 0,425), J10 F.SilkS 0,64 et U5 F.SilkS 0,537 (perte 0) ; texte « ICSP » (boîte estimée) 0,80 → 0,540 mm ; courtyards : cercle B.CrtYd des entretoises 1,475 (inchangé) ; pastille la plus proche TP3.1 7,15 ; via restant le plus proche 3f5b765e 0,95 (perte 0) ; textes F.Fab (non fabriqués) 1,311. Aucune pastille, piste, courtyard ni texte requis dans les 4 zones retirées.
- Option pour Nathanaël (NON appliquée, règle du chef de projet) : réduire la carte de |dx − dy| = **1,0 mm par le haut** (y 69 → 70, carte 75,0 × 87,0 mm) pour 4 arcs R 5 concentriques. Conséquence mesurée (`fin\option_reduction_haut.txt`, hors remplissages) : 12 objets à < 0,5 mm du nouveau bord, dont les **2 trous NPTH 3,25 de J1 (RJ12 ICSP) à 0,255 mm** et les traits F.SilkS de J1 à 0,26 mm ; « ICSP » sortirait de la carte (−0,20). Option **déconseillée** (J1 et son brochage ne doivent pas bouger). Inscrite dans `A_FAIRE_A_LA_MAIN.md` (carte 001) comme décision à prendre.

### Corrections (FAITS)

| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| ARR-0 vias GND des coins hauts | CORRIGÉ (1er essai) | c7ae7877 (116 ; 71) → 6ed8f8e4 **(116,5 ; 71,5)** ; 173b4241 (187 ; 71) → 1164cdc7 **(186,5 ; 71,5)** ; 0,7/0,3 GND, F.Cu/B.Cu ; distance au bord arrondi 0,407 → **1,114 mm** | `001_arrondis_vias.py` avant écriture (`vias_candidats.txt`) : autre net le plus proche 8,20 mm (TP3.1 VDD) / 15,80 mm (RS485_B) ; hole_clearance 2,351 (trou M3) ; hole_to_hole 2,551 ; R06 8,55 / 18,87 mm ; dans les 2 zones GND. `delete_trace` ×2 + `add_via` ×2 (réponses size 0,7, drill 0,3, net GND) ; `diff_ARR-0` : via +2 −2, rien d'autre. Les 2 vias neufs sont « libres » sans goutte (comme ceux de S2) : à voir en FINITION |
| ARR-1 contour arrondi R 5 | CORRIGÉ (1er essai) | 1 `gr_rect` → 4 `gr_line` 59b084c2 (114 ; 152)–(114 ; 74), 3b4849b9 (119 ; 69)–(184 ; 69), f09cf956 (189 ; 74)–(189 ; 152), 65654f57 (184 ; 157)–(119 ; 157) + 4 `gr_arc` 7d10f09a (114 ; 74)/(115,464466 ; 70,464466)/(119 ; 69), 538b41c0 (184 ; 69)/(187,535534 ; 70,464466)/(189 ; 74), d8545c5f (189 ; 152)/(187,535534 ; 155,535534)/(184 ; 157), 92f8c2e6 (119 ; 157)/(115,464466 ; 155,535534)/(114 ; 152) ; centres (119 ; 74), (184 ; 74), (184 ; 152), (119 ; 152) | `replace_board_outline(shape="rounded_rectangle", x 114, y 69, width 75, height 88, cornerRadius 5, unit mm)` : « removed 1 old item(s) ». Même rayon aux 4 coins ⇒ aucun `update_graphic` de géométrie. Pas d'essai sur copie : même outil, même cas `gr_rect` et même résultat qu'au 002 (essai sur copie fait là-bas) ; sauvegarde de série faite |
| ARR-2 trait du contour | CORRIGÉ | 0 (écrit par `replace_board_outline`) → **0,15 mm** sur les 8 éléments (0,20 avant) | 8 × `update_graphic(uuid, width=0.15)` en un lot : réponses `width 0.15` ; fichier et `diff_pcb` : 8 × `w=0.15` |
| ARR-3 remplissage | CORRIGÉ | zones GND à −1,309 mm du futur bord → **0,5005 mm** du bord arrondi (min sur les 4 coins) | `refill_zones` : 2 zones ; `is_dirty` false |
| ARR-4 `.kicad_pro` | sans objet | SHA `DB323793…909F` avant = après (le Board Setup du 001 n'est pas encore appliqué) | SHA comparé à la sauvegarde de série |

### Contrôle final (FAITS, `arrondis\fin\`, fichiers du projet)
- **diff_pcb (série `avant_arrondis` → fin)** (`fin\diff_pcb_serie.txt/.json`) : gr_arc 0 → 4 (+4), gr_line 0 → 4 (+4), gr_rect 2 → 1 (−1, l'Edge.Cuts ; l'autre `gr_rect` conservé), via 118 → 118 (+2 −2, ARR-0) ; **rien d'autre** (0 empreinte, 0 segment, 0 texte, 0 zone ; remplissages changés, non listés par l'outil, attendu). 0 objet OSC1/OSC2, fusible, texte BACNAT / V1 touché. CRLF conservées (32 076, 0 LF seule). 1 090 793 → 1 100 447 o.
- **Schéma** : SHA `5F15980C…EB70` inchangé (non touché).
- **pcbcheck** : contour `present`, 75,00 × 88,00 mm (xmin 114, ymin 69, xmax 189, ymax 157), primitives {line 4, arc 4}, **extrémités non appariées 0, contour fermé True**, `rectangle_axes` False (attendu) ; 24 violations (= fin de S3 : 1 + 9 + 3 R06 + 10 + 1) ; **pcbcheck_derog : 24 couvertes, 0 non couverte, code 0**. Les 2 vias déplacés n'ajoutent aucune paire R06.
- **netcompare** : 0 différence (72 composants, 72 empreintes, 229 pastilles, 71 nets).
- **DRC `drc_copie.py`** (`001_FINAL`, canari OUI 118/118, `--refill-zones`, parité) : **17 = 16 `silk_over_copper` + 1 `lib_footprint_mismatch`, 0 erreur, 0 non connecté, parité 0** ; **0 `copper_edge_clearance`, 0 `silk_edge_clearance`, 0 `invalid_outline`**. `004_drc_compare.py` fin S3 ↔ ARRONDIS : 0 seulement A, 0 seulement B, 0 description changée.
- **DRC `audit_JLC.kicad_dru`** : canari OUI 118/118, 59 (6 `courtyards_overlap` D-001-08, 36 `silk_overlap` D-001-09, 16 `silk_over_copper`, 1 `lib_footprint_mismatch`), 0 cuivre/perçage, 0 non connecté ; comparaison fin S3 ↔ ARRONDIS : 0 / 0 / 0.
- **ERC** : 0 erreur, 1 avertissement (`lib_symbol_mismatch` #FLG01), inchangé.
- **Gerber Edge.Cuts de contrôle** (kicad-cli `pcb export gerbers --layers Edge.Cuts` sur la sous-copie du DRC, pas un fichier de fabrication : `fin\gerber_edge_controle\001_Controlleur_PWM-Edge_Cuts.gm1`) : ouverture 0,15 mm, 8 tracés D01 dont **4 arcs G02** de rayon 5,000 (I/J = ±5 000 000 nm).
- Contrôle point par point sur le fichier final (`fin\mesures_apres.json`, `fin\mesures_apres_controle.txt`) : distance minimale au bord arrondi en zone de coin : remplissage 0,5005 ; via 0,95 (3f5b765e, perte 0) et 1,114 (vias neufs) ; pastille 7,15 ; sérigraphie 0,537 (U5) / 2,086 (entretoise) ; trou NPTH 3,40 ; **0 cuivre à < 0,5 mm**. Objets < 0,5 mm (8, tous existants, perte 0, sans violation DRC) : courtyard F.CrtYd de J1 (RJ12 qui dépasse volontairement le bord, −5,525) ×2, boîtes estimées des champs `${VALUE}` de TP3 (F.Cu et F.SilkS, −1,10 : boîte calculée sur les 8 caractères « ${VALUE} », pas sur la valeur affichée ; le DRC ne signale aucun `silk_edge_clearance`), courtyards F.CrtYd de J10 (0,475) ×2 et de U5 (0,410) ×2.
- E1 et E2 (recommandation de S3) : hors des zones de coin (x 151,45–176,55, bord bas y 157 à ≥ 4,3 mm) ; perte 0.
- `close_project(save=false)` après `is_dirty` false ; 0 `.lck`. `.kicad_prl` et `_drc_violations.json` non touchés (SHA identiques) ; `run_drc` MCP non utilisé ; `.mcp-backups` : 20 → 20.
- **SHA-256 fin** (`fin\sha256_fin.txt`) : pcb **`B2DF7A7CBD39EC3CD74A034E12A337CD072407994F4C14F67939D04D423135CB`** (1 100 447 o) ; sch `5F15980C898C83B97DDAB774D037441E7F1A820092FE77ABFF5F7630D24BEB70` ; pro `DB32379395A01EDF4E2F69CA36AFE8AD1D90F9E2D7CF671A2295D624108E909F` ; dru `B4D1774FB6B3FD82F866A5E9FDC21D48A203EFB16A6935636AE23BD0ADE1AE83` ; fp-lib-table `9CB9487E…1D69` ; sym-lib-table `78BE89F8…7F1F` ; `_drc_violations.json` `22A949C4…C63A` ; `derogations.json` `03EBB3D7…CC1E` (inchangés).

### HYPOTHÈSES
- H1 : `replace_board_outline` écrit un trait de 0 (constaté aussi au 002, 003 et 004) ; d'où les 8 `update_graphic(width)`.
- H2 : déplacer 2 vias de couture GND de 0,5 mm en diagonale ne change pas la couture des plans de façon mesurable (2 vias sur 118, même net, mêmes zones) ; NON simulé.
- H3 : les distances des textes viennent de boîtes estimées (nb de caractères × 0,5 × hauteur), par excès ; le DRC (0 `silk_edge_clearance`) fait foi.

### RECOMMANDATIONS
- **Étape FIN** (suivante) : partir du PCB `B2DF7A7C…35CB` ; Board Setup (`pro_board_setup.py`, dont `min_track_width` 0,381 et `min_silk_clearance` 0,15) **après** la dernière mutation MCP, puis refaire le DRC ; gouttes et remplissage par l'exception b. 22 vias posés par le MCP sont « libres » sans goutte (20 de S2 + 6ed8f8e4 et 1164cdc7).
- **Implantation** : contour 75,0 × 88,0 mm, coins R 5 mm (bas centrés sur les trous M3, haut tangents à 1,0 mm du centre des trous).
- Décision de Nathanaël : option « réduire de 1,0 mm par le haut », non appliquée et déconseillée (trous de J1 à 0,255 mm du bord).

## Étape FINITION — sérigraphie (`min_silk_clearance`), Board Setup, gouttes et remplissage, contrôle final (16.12.2026, 22:30–22:38)

Fichiers : `COORD\001\correction_2026-12-16\finition\` (`sim_pro\` = copie d'essai du projet avec le Board Setup, `sim_pro_avant\`, `sim_pro_drc\`, `textes_candidats.json`, `FIN-1_avant.kicad_pcb`, `diff_FIN-1.json/.txt`, `lot1_drc\`, `FIN-2_avant.kicad_pcb`, `FIN-2_essai_annule.kicad_pcb`, `diff_FIN-2.json/.txt`, `board_setup_avant\` = `.kicad_pro` d'avant, `derogations_avant_finition.json`, `fin\`) et `…\gouttes\` (`copie\`, `drc_save_board.json`, `diff_projet_copie.txt/.json`, `gouttes_generale_copie.txt/.json`, `gouttes_detail.txt/.json`). Nouveau script, en lecture seule : `scripts\001_fin_textes.py` (positions libres d'un champ Référence, boîte de texte h + trait ; py_compile 0, pyflakes 0, exécuté code 0). Réutilisés tels quels : `pro_board_setup.py` (py_compile 0, pyflakes 0), `002_sauvegarde_serie.ps1`, `004_fin_gouttes.py`, `002_fin_gouttes_detail.py`, `004_fin_pro_diff.py`, `004_drc_compare.py`, `diff_pcb.py`, `diff_sch.py`, `drc_copie.py`, `netcompare.py`, `pcbcheck.py`, `pcbcheck_derog.py`.

### Reprise et contrôles de départ (FAITS)
- Reprise : `JETON_MCP.txt` = « LIBRE / 001 Etape ARRONDIS … fin 22:28 » ; aucune sauvegarde `avant_finition`, aucune section FINITION ici ; PCB `B2DF7A7C…35CB` = fin d'ARRONDIS ⇒ étape jamais commencée, rien à reprendre ni à dédoublonner.
- `JETON_MCP.txt` : « 001 / Etape FIN (finition apres ARRONDIS) debut 2026-12-16 22:30 ». `*.lck` : 0 (22:30, avant l'écriture du `.kicad_pro`, à la fin) ; aucun processus KiCad.
- Sauvegarde de série `<projet>\_sauvegarde_2026-12-16_avant_finition\` : **91 fichiers, 16 488 501 o** = source, 0 SHA-256 différent.
- `get_backend_state` : aucune carte → `open_project` (vrai `.kicad_pro`) → `get_backend_state` : `boardPath` = vrai `001_Controlleur_PWM.kicad_pcb`, `dirty false`, `diskChangedExternally false`.

### Recherche d'outils MCP pour les points « à la main » (FAITS, `search_tools` + schémas lus, 22:32)
| Mot-clé | Résultat |
|---|---|
| teardrop, silk, exclude, attribute, fp_line | 0 outil |
| free | 4 outils d'autoroutage (`autoroute`, `export_dsn`, `import_ses`, `check_freerouting`) : rien sur l'attribut « libre » d'un via |
| via | `add_via` (schéma lu : net, position, viaType) et `modify_trace` (schéma lu : layer, net, width) : aucun paramètre « free » ni « teardrops » |
| text | `add_board_text`, `list_graphics`, `delete_graphic` / `update_graphic` (schémas lus : uuid d'un dessin de la carte), `move_footprint_text` (schéma lu : reference + field, pas d'uuid), `add_schematic_text` : aucun outil n'atteint le 2e « * » de U2 (limite prouvée en S3 dans le code du serveur) |
| footprint, delete | `set_footprint_type`, `edit_footprint_pad` (pastille de bibliothèque), `create_footprint`, `edit_component` (schéma lu : reference, value, footprint, newReference) : aucun outil sur les `fp_line` (001-C04, D-001-03) |
| symbol, library | `update_symbol_from_library` (essayé au 003 sur copie : ERC 9 → 9, effets de bord) : `lib_symbol_mismatch` #FLG01 non traité |
| bom, dnp, no_connect, zone | exports, variantes, ajout de NC, zones : sans objet pour le 001 |

### Corrections (FAITS)
| ID | Statut | Avant → après | Preuve |
|---|---|---|---|
| FIN-1 sérigraphie révélée par `min_silk_clearance` 0,15 | CORRIGÉ (1er essai) | DRC sur la copie d'essai avec le Board Setup (`sim_pro_drc\`) : **19** = 17 + **2 `silk_overlap`** : référence D1 / trait B.SilkS de D1 (0,0048 mm) et référence C3 / trait B.SilkS de C3 (0,1012 mm) → **0** : référence D1 (176,2 ; 114,02) → **(176,2 ; 114,22)** ; référence C3 (157,112 ; 83,612) → **(156,962 ; 83,212)** ; rotation, taille (1,0 / 0,15), calque B.SilkS et miroir conservés | `001_fin_textes.py` (marges du modèle : D1 silk 0,25 / pastille 0,50 ; C3 silk 0,25 / pastille 0,30) ; 2 `move_footprint_text` dans un même message ; `diff_FIN-1` : footprint ~2 (`property[Reference]/at`), rien d'autre, CRLF 32 076 conservées ; DRC `lot1_drc\` (Board Setup appliqué) : **17, 0 `silk_overlap`**, 0 non connecté. Aucun texte masqué |
| FIN-2 `lib_footprint_mismatch` U4 (001-C06) | **NON APPLIQUÉ** (essai annulé), reste À LA MAIN (facultatif) | essai `edit_component(U4, footprint="00_Misc:LOGO_EPTM_15mm_sérigraphie")` : l'empreinte est remplacée (uuid 7e10f155 → 2989aa0e), mais elle perd **3 polygones F.Cu du logo** (2 180 → 1 090 points de polygone ; la bibliothèque n'a que les 3 polygones F.SilkS), ainsi que `sheetname`, `sheetfile` et `ki_fp_filters` ; fichier 1 100 455 → 1 072 547 o | changement de conception non demandé (logo cuivre de la carte) ⇒ fichier remis à l'état d'avant lot (`FIN-2_avant.kicad_pcb`, `D2C81214…FCF9`, copie de fichier) puis `reload_board` ; `get_backend_state` / `is_dirty` : `dirty false` ; l'essai est gardé dans `FIN-2_essai_annule.kicad_pcb`. Le `lib_footprint_mismatch` vient de ce logo cuivre embarqué : à décider par Nathanaël (garder, ou mettre à jour depuis la bibliothèque en acceptant la perte du logo cuivre) |
| 001-A02 / C01 Board Setup | CORRIGÉ (exception a) | `rules` : min_track_width 0,2 → **0,381** ; min_hole_clearance 0,25 → 0,35 ; min_hole_to_hole 0,25 → 0,5 ; min_text_height 0,8 → 1,0 ; min_text_thickness 0,08 → 0,15 ; min_silk_clearance 0 → 0,15 ; `defaults` : silk_line_width 0,1 → 0,15 ; silk_text_thickness 0,1 → 0,15 ; silk_text_size_h/v déjà 1,0 | Après la dernière mutation MCP : `is_dirty` false → `close_project(save=false)` → `get_backend_state` : aucune carte. `pro_board_setup.py` : essai sur copie (`sim_pro\`, 8 clés) puis projet (0 `.lck`) : 8 clés, 807 LF / 0 CRLF conservées, 19 744 → 19 748 o, SHA `DB323793…909F` → **`C4CEE5C1…17F4`** (= copie d'essai) ; 2e passage `--essai` : « rien à changer » (aussi en fin d'étape). `004_fin_pro_diff.py` GÉNÉRALE → projet : ces 8 clés + `classes[0]/track_width` 0,3 → 0,508 (S1), rien d'autre. Aucune mutation MCP ensuite |
| FIN-3 gouttes et remplissage | SANS OBJET (contrôlé, exception b) | voir ci-dessous : 0 goutte avant, 0 après ; fichier régénéré identique au projet | — |
| D-001-09 (compte) | MIS À JOUR | `nombre_attendu` 36 → **42** dans `derogations.json` et `DEROGATIONS_2026-12-16.md` (ligne 001 seule) | DRC `audit_JLC` avec le Board Setup : 42 `silk_overlap`, les 42 entre objets de J2–J8 (classement par référence) ; DRC du projet (règle J02) : 0. `derogations.json` : sauvegarde `derogations_avant_finition.json` (`03EBB3D7…CC1E`), JSON valide, 213 CRLF conservées, SHA `0A80B541…DA7F` |

### Gouttes et remplissage (exception b), en dernier (FAITS)
- Copie du projet (sans sauvegardes, `.mcp-backups`, `-backups`, `.step`, `.stl` : 89 fichiers ; PCB `D2C81214`, pro `C4CEE5C1`, dru `B4D1774F`, sch `5F15980C` = projet) dans `gouttes\copie\001_Controlleur_PWM\`.
- Sur la COPIE seulement : `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8) : 17 violations, 0 non connecté, 0 parité, « PCB sauvegardé », code 0. Le fichier de la copie a été réécrit (22:35:02) **avec un contenu identique octet pour octet** au projet (`D2C81214…FCF9`, 1 100 455 o). PCB du projet inchangé pendant ce temps.
- `diff_pcb.py` projet → copie : **0 ajout, 0 retrait, 0 modifié**.
- `004_fin_gouttes.py` GÉNÉRALE → copie : **0 goutte avant, 0 goutte après** ; 118/118 vias sans bloc `teardrops` dans la GÉNÉRALE comme aujourd'hui ; 0 ancrage perdu, 0 gagné. `002_fin_gouttes_detail.py` : 0 goutte sur via, 0 sur pastille, 0 sans ancrage ; 22 vias libres (S2 : 20 ; ARRONDIS : 2), 0 dans la GÉNÉRALE. **FAIT : le 001 n'a jamais eu de gouttes** ; les vias reposés par le MCP n'en ont pas, comme tous les autres : ce n'est pas un écart à l'origine.
- **Rien appliqué** : la copie est identique au projet, donc ni sauvegarde `_avant_gouttes` ni `Copy-Item` (aucun fichier à remplacer). `--save-board` jamais lancé sur le fichier du projet. Aucune mutation MCP après.

### Contrôle final (FAITS, `finition\fin\`, fichiers du projet, 22:36–22:37)
- **netcompare** : 0 différence (72 composants, 72 empreintes, 229 pastilles, 71 nets).
- **ERC** kicad-cli : **0 erreur**, 1 avertissement (`lib_symbol_mismatch` #FLG01, existant au départ).
- **DRC `drc_copie.py`** (`.kicad_dru` du projet `001_FINAL` + Board Setup complet, canari OUI 118/118, `--refill-zones`, parité) : **0 erreur, 0 non connecté, parité 0, 17 avertissements**, tous justifiés : 15 `silk_over_copper` de traits internes d'empreintes (001-C04 : F1 ×4, F2 ×4, F3 ×4 à 0,090–0,094 mm ; D3.1 0,090 ; C6/F1.1 et U1/F1.2 0,000), 1 `silk_over_copper` du 2e « * » de U2 (0,010 mm de R8.2, À LA MAIN, limite du MCP), 1 `lib_footprint_mismatch` U4 (logo cuivre embarqué, FIN-2). 0 `silk_overlap`, 0 `text_height`, 0 `text_thickness`, 0 `track_width`, 0 `clearance`, 0 `hole_clearance`, 0 `copper_edge_clearance`.
- **DRC `audit_JLC.kicad_dru`** : canari OUI 118/118, 65 = 6 `courtyards_overlap` J2–J8 (D-001-08) + 42 `silk_overlap` J2–J8 (D-001-09) + 16 `silk_over_copper` + 1 `lib_footprint_mismatch` ; **0 violation cuivre/perçage**, 0 non connecté.
- **DRC sans `--refill-zones`** (`fin\sans_refill_drc.json`, sous-copie identique au projet) ↔ avec (`drc_projet\projet_drc.json`) : 0 seulement A, 0 seulement B, 0 description changée ⇒ remplissage enregistré à jour (confirmé par `--save-board` : fichier identique).
- **pcbcheck** : contour 75,00 × 88,00 mm, fermé, {line 4, arc 4} ; pistes 534 {0,381 : 9 ; 0,508 : 465 ; 1,00 : 1 ; 1,27 : 59} ; vias 118 {0,7/0,3 : 106 ; 0,8/0,4 : 10 ; 1/0,5 : 2} ; trous 118 + 66 + 10 = **194** ; textes de sérigraphie h min 1,0, trait min 0,15 ; 8 TP (GND ×2, VDD, RS485_A, RS485_B, +48V, +12V, VBUS) ; BACNAT présent ; **24 violations** ; **pcbcheck_derog : 24 couvertes, 0 non couverte, code 0** (D-001-01 1, 02 1, 03 1, 04 1, 05 1, 06 2, 07 10, 10 9 ; 08 et 09 hors pcbcheck, vérifiés par le DRC ci-dessus).
- **diff_pcb (série `avant_finition` → fin)** (`fin\diff_pcb_serie.txt/.json`) : footprint ~2 (référence de D1 et de C3) ; rien d'autre. 0 objet OSC1/OSC2, fusible, texte BACNAT / V1 touché dans cette étape.
- **diff_pcb (GÉNÉRALE → fin)** (`fin\diff_pcb_generale.txt/.json`) : footprint 69 → 72 (+3 TP6/TP7/TP8, ~27 : valeur U3, 24 positions de champs, 1er « * » de U2, valeur de J2 masquée), gr_arc 0 → 4, gr_line 0 → 4, gr_rect 2 → 1, gr_poly 0 → 146 (E2 134 + E3 12), gr_text 8 → 10 (+4 −2 : « BUS RS-485 », « ICSP », « BATT/PROG », E1), segment 531 → 534 (+35 −32 ~499 largeur), via 118 → 118 (+22 −22) ; aucune zone modifiée = S1 + S2 + S3 + ARRONDIS + FINITION.
- **diff_sch (GÉNÉRALE → fin)** : +3 symboles TP6/TP7/TP8, +3 `global_label`, +3 textes, ~U3 (valeur), ~rectangle 148de823 ; 0 référence en double. Schéma non modifié dans cette étape (SHA = série).
- **Board Setup relu à la fin** : `pro_board_setup.py --essai` « rien à changer » (0,381 / 0,35 / 0,5 / 1,0 / 0,15 / 0,15 ; défauts 0,15 / 0,15 / 1,0 / 1,0).
- `_drc_violations.json`, `.kicad_prl`, `DRC.rpt`, `ERC.rpt`, `.step`, `.stl` = GÉNÉRALE ; `run_drc` MCP non utilisé ; `.mcp-backups` : 20 → 20 ; projet fermé dans le MCP, 0 `.lck`.
- **SHA-256 fin** (`fin\sha256_fin.txt`) : pcb **`D2C812142DA7F126500142D80343C793311270B5C8B83DC24CA64B05DFD8FCF9`** (1 100 455 o) ; pro **`C4CEE5C13B655CF96C8DB097FFB3D25ACFF65FB0B4CC3417B35995B1780E17F4`** (19 748 o) ; sch `5F15980C898C83B97DDAB774D037441E7F1A820092FE77ABFF5F7630D24BEB70` ; dru `B4D1774FB6B3FD82F866A5E9FDC21D48A203EFB16A6935636AE23BD0ADE1AE83` ; fp-lib-table `9CB9487E…1D69` ; sym-lib-table `78BE89F8…7F1F` ; `derogations.json` `0A80B541614995C6A904DE5519C1FD5C2AE5212F6B93F31D6713CFFD5851DA7F`.

### HYPOTHÈSES
- H1 : la boîte de texte de `001_fin_textes.py` (h + trait) est approchée ; elle était optimiste de 0,045 mm pour D1 et pessimiste pour C3 (le modèle ne connaît pas la rotation affichée exacte) ; le DRC (0 `silk_overlap`) fait foi.
- H2 : `min_track_width` du Board Setup ne change pas la fabrication (le `.kicad_dru` impose déjà 0,381 ; 0 piste < 0,381).
- H3 : l'attribut « libre » des 22 vias reposés par le MCP n'a aucun effet électrique ni de fabrication (même net, DRC 0 erreur, netcompare 0) ; il empêche seulement KiCad de réattribuer leur net automatiquement.

### RECOMMANDATIONS
- Vérification indépendante, puis implantation (pas de Gerber ni de BOM pour le 001, décision du 21:55) à partir du PCB `D2C81214…FCF9` et du `.kicad_pro` `C4CEE5C1…17F4`.
- Après toute retouche à la main (2e « * » de U2, U4, bibliothèques) : remplir les zones, relancer `drc_copie.py` (projet + JLC), netcompare, `pcbcheck_derog.py`, `pro_board_setup.py --essai` (KiCad et MCP fermés), puis refaire l'implantation si le SHA du PCB change.


## Routage V2 (exigences du 16.12 22:55) — exécution MCP du 17.12.2026 (12:03–12:20, jeton 001 « ROUTAGE V2 »)

Plan exécuté : `COORD\001\routage_v2\PLAN_ROUTAGE_V2.json/.md` (révision 1, approuvé), plus les défauts de `DEFAUTS_RELECTURE_FINALE.md`. Agent d'exécution : Sonnet (effort high), sans autre outil d'écriture que le MCP KiCad. Session MCP : backend `swig` (KiCad de Nathanaël ouvert sur 006_RS485_BDT, non touché : `open_project` a épinglé la session sur SWIG car cette carte n'y était pas ouverte). Sauvegarde de série vérifiée : `_sauvegarde_2026-12-16_avant_routage_v2\` (8 fichiers, SHA identiques). Aucun `*.lck`.

### Avant -> après (angles_pistes.py, chiffres)
| Mesure | Avant (D2C81214…) | Après (2B0F38B4…) |
|---|---|---|
| segments | 534 | 422 |
| segments hors 45° | 187 (240,8 mm) | **0** |
| coudes aigus | 16 | **0** |
| coudes hors 45° | 170 | **0** |
| segments < 0,3 mm | 14 | 13 (tous justifiés dans le plan) |
| longueur de cuivre | 1368,2 mm | 1339,0 mm |
| vias | 118 | 117 (1 supprimé : GND b40b6429 ; 6 déplacés : AUX4 7d5c12fd, GND 830205f0, J7 13a40136, RS485_B dbaf4cb2, GND 5d0e6ac6, GND 573c7f70 ; 0 ajouté net) |
| DRC (règles du projet) | 0 erreur, 17 avertissements, 0 non connecté, parité 0 | identique : 0 erreur, 17 avertissements (16 `silk_over_copper` + 1 `lib_footprint_mismatch`), 0 non connecté, parité 0 |
| DRC audit_JLC | 6 `courtyards_overlap` + 59 avert. (65) | identique (65) : 0 violation cuivre / perçage |
| DRC avec / sans `--refill-zones` | identiques | identiques (17 / 17) |
| ERC | 0 erreur, 1 avertissement | identique |
| netcompare | 0 | 0 (72 composants, 229 pastilles, 71 nets) |
| pcbcheck + `pcbcheck_derog.py` | 24 couvertes | code 0, 0 non couverte |

Résultat conforme à la simulation `simulation\rev1_final` : 422 segments, 117 vias, mêmes lots de sorties (`biais tolere 54, courte 9, DECALE 6, DEBORDE 2, COURTE 1, HORS_AXE 5`). Seuls écarts : arrondis de coordonnées de 1e-6 mm faits par le MCP (ex. 132,699999) et uuid nouveaux.

### Chaînes reprises (liste nominative, par lot du plan)
M1 à M7 (fourche GND U1.8-U1.10, THR R17.2, J6 R12.1, RS485_A cran 0,1 mm, VDD TP3 / J1.2, boucles J7 / J8, quartz OSC1 sur Y1.1) ; vias AUX4 et GND déplacés sur l'axe de leurs pistes ; C01 à C26 : +12V, +12V_LOC, +48V, +48V_F, +48V_IN, AUX1, AUX2, AUX3, AUX4, DB1, DIR, GND (B.Cu et F.Cu), GND_BAT, Net-(D1-A), Net-(J3-Pin_1), Net-(J4-Pin_1), Net-(J5-Pin_1), Net-(J7-Pin_1), Net-(J8-Pin_1), Net-(U1-Y0 à Y5), OSC1, OSC2, RESET, /MCLR, RS485_A, RS485_B, RX1, STR, TX1, THR, VBUS, VDD (B.Cu et F.Cu) ; relecture D1 à D13 (arrivées dans l'axe de J8.1, U1.6, U1.2, R4.2 / J9.4, puissance C14-U5-D3 sans débordement, +48V_F F3.2-D2, sorties dans le grand axe de U6, U1 (13 à 20, 1 à 5, 8 à 10, 1), U2 (2, 4, 6, 7), RX1 sur U3.1, VBUS / VDD / DB1 sur F2.2, J9.6, J1.2, J1.5, crans R17.2, R7.1, R4.1, C11.1, bas de boucle J7). 11 segments en double exact supprimés (GND près de R14, VDD près de C3). 396 segments retirés, 284 posés (138 gardés avec leur uuid). Largeurs inchangées (0,508 / 1,27 ; dérogations D-001-10 0,381 et D-001-04 1,00 non touchées).
Coudes à 90° gardés (justifiés dans le plan, chiffres) : DIR (157,6 ; 87,044) et VDD (144,175 ; 110,315).

### Points de test
Aucun TP retiré (schéma inchangé, SHA `5F15980C…`). TP3 (VDD) déplacé en (122,25 ; 79,5) ; TP8 (VBUS) déplacé en (171,0 ; 90,3) (sur l'axe de sa piste).

### Bornier J10 et sérigraphie
J10 : `BATTERIE 48 V` (1,5 / 0,25) en (145,3 ; 151,2) et `[ 0V | +48V ]` (1,5 / 0,25) en (145,3 ; 153,5), à droite du bornier (pastille 1 carrée = GND_BAT, pastille 2 = +48V_IN), hors corps. « ICSP » en (121,8 ; 70,4) ; « PLEIN GAZ = 2,0 ms » en (167,5 ; 149,9) (écarté de la tête M3). Textes BACNAT / V1, coins arrondis M3, fusibles, schéma de puissance, zones : inchangés. Autres borniers : étiquetage du 16.12 conservé (le plan V2 ne modifie que J10).
**NON CORRIGÉ : D-R9-1 (TP6 « 48V »).** `move_footprint_text` ne traite que le 1er `${VALUE}` (le texte cuivre F.Cu, déjà en (136,5 ; 130,0)), `update_graphic` ne voit pas le fp_text F.SilkS (uuid ef22e47b, déplacement relatif (2,4 ; 2,1), donc visible en (135,0 ; 132,1)). Essai sur copie : amener le texte cuivre en (135,0 ; 132,1) donne 2 erreurs d'isolation 48 V (0,058 mm avec la piste +48V, 0,377 mm avec la pastille TP6 ; 0,60 exigé). Ajouter un 3e texte silk aurait créé une 3e étiquette. Laissé tel que le 16.12 (cuivre + silk « 48V » visibles mais décalés) et mis dans `A_FAIRE_A_LA_MAIN.md`.

### Finition
`close_project(save=false)` après `save_board` (dirty false). Le MCP a réécrit le `.kicad_pro` (Board Setup remis à 0,2 / 0,25 / 0,25 / 0,8 / 0,08 / trait 0,1) : restauré par `pro_board_setup.py` (8 clés, SHA `C4CEE5C1…17F4`, identique à avant ; sauvegarde `_sauvegarde_2026-12-16_avant_board_setup_v2\`). `refill_zones` du MCP volontairement non appelé (risque SWIG) : remplissage fait par `kicad-cli pcb drc --refill-zones --save-board` sur la COPIE `COORD\001\routage_v2\gouttes\copie\` ; `diff_pcb` projet -> copie : 0 changement de piste / via / texte (seul le remplissage change, 1 084 059 -> 1 066 627 octets) ; la carte n'a toujours aucune goutte (0 zone teardrop, comme à l'origine) ; sauvegarde `_sauvegarde_2026-12-16_avant_gouttes_v2\` puis `Copy-Item` du fichier vérifié (jamais `--save-board` sur le projet).

### SHA-256 de fin
- PCB `001_Controlleur_PWM.kicad_pcb` : `2B0F38B414CDD2D4BD130B5ECBF88F9CF98BB3679E156FAC614FA7CA74D33992` (avant : `D2C812142DA7F126500142D80343C793311270B5C8B83DC24CA64B05DFD8FCF9`)
- `.kicad_pro` : `C4CEE5C13B655CF96C8DB097FFB3D25ACFF65FB0B4CC3417B35995B1780E17F4` (inchangé)
- `.kicad_sch` : `5F15980C898C83B97DDAB774D037441E7F1A820092FE77ABFF5F7630D24BEB70` (inchangé)
Contrôles : `COORD\001\routage_v2\execution\final\` (angles.json, drc_projet, drc_jlc, netcompare.json, pcbcheck_derog.json, sorties.json) ; lots : `execution\lots\` (diff par lot). derogations.json : aucune dérogation modifiée.
Incident corrigé : une copie d'essai a créé par erreur 5 dossiers `lib_*` à la racine de `Conceptions électroniques` ; ils ont été supprimés (copies exactes, créées à 12:17).


## Reprise du routage V2 n° 2 (17.12.2026, 12:56-13:35, jeton 001 « REPRISE ROUTAGE V2 ») : étiquetage des borniers et connecteurs

Agent : Sonnet (effort high), sous le jeton, seul outil d'écriture = MCP KiCad (backend swig). Sauvegarde de série : `_sauvegarde_2026-12-16_avant_reprise_v2_2\` (9 fichiers, PCB `2B0F38B4…3992`). Ecarts traités : critères 5 et 6 de `verification_routage_v2_1.md`. Le routage (critères 1, 2, 3, 4, 7, 8) n'a pas été touché : 422 segments, 117 vias.

### Mesures avant -> après (FAITS)
| Mesure | Avant (2B0F38B4…) | Après (908B4A83B8C3…) |
|---|---|---|
| segments / vias | 422 / 117 | 422 / 117 (diff_pcb : seulement des textes de carte) |
| angles_pistes | 0 hors 45, 0 aigu, 0 coude hors 45 | identique |
| diff_pcb | | +18 gr_text, -1 gr_text (« [ 0V \| +48V ] »), 0 autre changement |
| DRC projet | 0 erreur, 17 avertissements (16 silk_over_copper + 1 lib_footprint_mismatch), 0 non connecté, parité 0 | identique (17, 0, 0) ; aucun texte de carte dans silk_over_copper / silk_overlap |
| DRC audit_JLC | 65 (6 courtyards D-001-08, 42 silk_overlap, 16 silk_over_copper, 1 lib) | identique (65) |
| ERC | 0 erreur, 1 avertissement | identique |
| netcompare | 0 | 0 (72 composants, 229 pastilles, 71 nets) |
| pcbcheck + pcbcheck_derog | 24 couvertes | 24 couvertes, code 0 |
| remplissage | | `kicad-cli pcb drc --refill-zones --save-board` sur copie (`routage_v2\reprise2\copie\`) : fichier identique octet pour octet : rien à recopier |
| `.kicad_pro` | `C4CEE5C1…17F4` | `C4CEE5C1…17F4` (le MCP l'avait réécrit 4 fois ; restauré par `pro_board_setup.py` à chaque fois, sauvegardes `_sauvegarde_2026-12-16_avant_board_setup_v2_2` à `_v2_5`) |
| `.kicad_sch` | `5F15980C…EB70` | `5F15980C…EB70` (inchangé) |
| gouttes | 0 | 0 (carte sans goutte, comme l'origine) |

### Corrections posées par le MCP (FAITS, tous F.SilkS, centrés, vérifiés dans le fichier)
- **J10 (bornier 48 V)** : « BATTERIE 48 V » conservé (1,5/0,25) ; « [ 0V | +48V ] » supprimé et remplacé par « VIS GAUCHE : 0V (-) » (148,2 ; 153,1) et « VIS DROITE : +48V (+) » (149,3 ; 155,3), 1,2/0,2. Pastille 1 (carrée, gauche) = GND_BAT ; pastille 2 (droite) = +48V_IN (PCB et schéma).
- **J2-J8 (embases du récepteur, 7 rangées x 3)** : « GND » (121,2 ; 85,3), « 5V » (124,2 ; 85,3), « SIG » (127,0 ; 85,3) au-dessus des colonnes (pastille carrée = SIG = signal du net AUXn / STR / THR ; milieu = VDD ; gauche = GND ; J2 : broche 1 non connectée) ; légende « RECEPTEUR J2-J8 », « STR:VOLANT », « THR:ACCEL. », « AUX1:PHARES », « AUX2:AV/AR », « AUX3:AILERON », « AUX4:URGENCE », « BATT/PROG:5V » en 1,0/0,15 (x 132-157, y 100-106). Fonctions = note du schéma (`BATT/PROG : alim 5V, STR : CCP1 : signal pour le volant, THR : CCP2 : accel, AUX1 : INT2 : phares, AUX2 : INT1 : avant / arrière, AUX3 : CCP4 : aileron, AUX4 : INT0 : arrêt d'urgence`).
- **J1 (RJ12 ICSP)** : « ICSP:1=RESET 2=5V 3=GND » / « 4=PGD 5=PGC » (x 139-155, y 80-81,5) ; DB0 = J1.4 = U3.17 = RB7/PGD et DB1 = J1.5 = U3.16 = RB6/PGC (netlist du schéma) ; broche 6 non connectée (non écrite).
- **J9 (RJ12 bus)** : « J9 1,6=12V » / « 2,5=GND » / « 3=A 4=B » (x 166-175, y 92,8-95,6), à gauche du corps, hors corps (VBUS = 12 V ; brochage identique sur les 4 cartes, audit § Brochages).
- Positions choisies par essais sur copie (rendu 2D + DRC `silk_overlap` / `silk_over_copper`) : deux premières implantations de J9 (sous le corps) ont donné 3 `silk_overlap` / 1 `silk_over_copper` (TP5) ; déplacées jusqu'à 0 avertissement nouveau. Rendus finaux 2D/3D : `routage_v2\reprise2\photos\001_reprise2_*.png` (regardés, dont zoom 3D sur J9).

### NON CORRIGE (FAITS)
- **TP6 « 48V » double (D-R9-1)** : toujours 2 textes (cuivre en 136,5 ; 130,0 et sérigraphie en 135,0 ; 132,1, qui mord le disque de C14). `replace_component(TP6, TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm)` -> « Library not found : TestPoint_EPTM » (rien écrit) ; `move_footprint_text(field='user')` -> « Could not find field » ; `move_footprint_text(field='${VALUE}')` n'agit que sur le texte cuivre (déjà en 136,5 ; 130,0, sans effet). Reste à la main (voir `A_FAIRE_A_LA_MAIN.md`, 001-V2-TP6).
- Le « 1 » de « V1 » dans le disque M3 haut-droit : non déplacé (consigne). Textes « VDD » (TP3) et « BUS RS-485 » : marges de 0,3 mm aux disques M3, non modifiées (positives).
- Boucles J7/J8 (topologie d'origine) : inchangées.

### HYPOTHESES
- Largeur de texte estimée (0,95 x hauteur par caractère, vérifiée sur les rendus) ; le DRC (boîtes englobantes du serveur) et les rendus font foi.
- « 5V » = net VDD : la note du schéma dit « alim 5V » pour BATT/PROG et « 5 V (VDD local) » pour U6 ; tension non mesurée.
- Les fonctions J2-J8 sont celles de la note du schéma ; à confirmer par Nathanaël (question du plan § 12).

### SHA-256 de fin
- PCB `001_Controlleur_PWM.kicad_pcb` : `908B4A83B8C326D7D06F79A4FC91D986242D2ED25EF64EE397A90B79A9037A6C` (avant : `2B0F38B414CDD2D4BD130B5ECBF88F9CF98BB3679E156FAC614FA7CA74D33992`)
- `.kicad_pro` : `C4CEE5C13B655CF96C8DB097FFB3D25ACFF65FB0B4CC3417B35995B1780E17F4` ; `.kicad_sch` : `5F15980C898C83B97DDAB774D037441E7F1A820092FE77ABFF5F7630D24BEB70` (inchangés). Aucun `*.lck`. Contrôles : `COORD\001\routage_v2\reprise2\` (drc_projet5, drc_jlc5, pcbcheck.json, pcbcheck_derog.json, diff_pcb_vs_avant.json, photos).


## Reprise du routage V2 n° 3 (17.12.2026, jeton 001 « REPRISE ROUTAGE V2 n3 ») : sérigraphie (TP6, légendes sur pistes)

Agent : Sonnet (effort high), seul outil d'écriture sur le projet = MCP KiCad (backend swig). Sauvegarde de série : `_sauvegarde_2026-12-16_avant_reprise_v2_3\` (PCB `908B4A83…7A6C`, pro `C4CEE5C1…17F4`, sch `5F15980C…EB70`, dru, fp-lib-table, sym-lib-table). Écarts traités : critère 6 de `verification_routage_v2_2.md`. Le routage n'a pas été touché (422 segments, 117 vias).

### Mesures avant -> après (FAITS)
| Mesure | Avant (908B4A83…) | Après (8A752588…) |
|---|---|---|
| segments / vias | 422 / 117 | 422 / 117 |
| angles_pistes | 0 hors 45, 0 aigu, 0 coude hors 45, 13 < 0,3 mm | identique |
| diff_pcb (sauvegarde -> final) | | gr_text +2 -1 ~16, TP6 : 3 champs de texte (fp_text) ; 0 piste / via / zone / pastille modifiée |
| DRC projet (`drc_copie.py`, canari 117/117, parité) | 0 erreur, 17 avertissements (16 silk_over_copper + 1 lib), 0 non connecté | identique : 17, 0, 0 ; 0 silk_overlap |
| DRC audit_JLC | 65 (6 courtyards D-001-08, 42 silk_overlap J2-J8 D-001-09, 16, 1), 0 cuivre / perçage | identique (65) |
| ERC | 0 erreur, 1 avertissement | identique |
| netcompare | 0 (72 / 229 / 71) | 0 (72 / 229 / 71) |
| pcbcheck + pcbcheck_derog | 24 couvertes | 23 couvertes, code 0 (D-001-07 : 10 -> 9 textes cuivre à 1,4 mm, voir TP6) |
| `.kicad_pro` | `C4CEE5C1…17F4` | `C4CEE5C1…17F4` (réécrit par le MCP, restauré par `pro_board_setup.py`, sauvegarde `_sauvegarde_2026-12-16_avant_board_setup_v2_6`) |
| remplissage | | `kicad-cli pcb drc --refill-zones --save-board` sur COPIE (`routage_v2\reprise3\refill\`) puis `Copy-Item` ; diff_pcb projet -> copie : 0 changement (seul le remplissage change, 1 070 060 -> 1 070 110 octets) ; sauvegarde `_sauvegarde_2026-12-16_avant_gouttes_v3` ; 0 goutte (comme l'origine) |

### TP6 « 48V » double : CORRIGÉ par le MCP (la reprise 2 le disait impossible)
- Cause (FAIT) : l'empreinte `TP_Boucle_D2.2mm_Drill1.0mm` porte 2 `fp_text user "${VALUE}"` : un en F.Cu (d13b19b0) et un en F.SilkS (ef22e47b, décalé à (2,4 ; 2,1) le 16.12). `move_footprint_text` agit sur le 1er `${VALUE}` dans l'ORDRE DU FICHIER ENREGISTRÉ, qui est trié par couche (F.Cu, F.SilkS, F.Fab) puis par x croissant, et la couche destinée est prise en compte. Il faut donc `save_board` + `reload_board` entre deux appels pour changer de cible.
- Séquence appliquée (testée sur copie `reprise3\copie\`, puis sur le projet) : (1) 1er = texte cuivre : `move_footprint_text(TP6, ${VALUE}, layer F.Fab, 128,7 ; 130,0)` ; save + reload (le texte silk devient le 1er, vérifié dans le fichier) ; (2) `move_footprint_text(TP6, ${VALUE}, layer F.SilkS, 128,7 ; 130,0)`. Résultat : un seul « 48V » visible, en sérigraphie, à gauche de la pastille (relatif -3,9 ; 0), HORS du contour de U5 (à l'ancienne position relative +3,9 ; 0 le texte mordait le trait de U5 : 0,115 mm au DRC) ; l'étiquette cuivre reste en F.Fab (non fabriquée). Aucune erreur d'isolation 48 V (DRC 0 erreur).
- Piège : `visible=false` n'écrit pas `hide yes` pour un `fp_text user` ; passer en F.Fab est la façon de retirer un texte de la fabrication.
- Conséquence : `derogations.json` (carte 001) D-001-07 : `nombre_attendu` 10 -> 9 (sauvegarde `derogations_avant_reprise3.json`, 213 CRLF conservées) ; `DEROGATIONS_2026-12-16.md` : cellule de D-001-07 annotée.

### Légendes déplacées dans du cuivre plein (FAITS ; tous F.SilkS 1,0/0,15 sauf J10 inchangé, vérifiés au DRC et aux rendus 2D/3D)
Méthode : rendu 2D sans les légendes, carte d'occupation (`scripts\001_r3_sans_legendes.py`, `001_r3_libre.py`, `001_r3_carte_ascii.py`), puis contrôle des pistes et vias F.Cu sous chaque texte (aucun segment F.Cu, aucun via de la zone de chaque texte). Écart minimal entre textes 0,15 mm exigé par `min_silk_clearance` : pas de 1,35 mm entre lignes de 1,0 mm (1,5 mm autour de « AV/AR », dont la barre oblique descend).
- **ICSP (J1)** : « ICSP:1=RESET » / « 2=5V 3=GND » / « 4=PGD 5=PGC » sous J1, entre (128,9 ; 85,2) et (139,5 ; 88,9) (avant : x 139,8-154,2 ; y 79,5-82,0, sur 5 segments et 3 vias). Brochage inchangé (1 RESET, 2 VDD, 3 GND, 4 DB0 = PGD, 5 DB1 = PGC).
- **J9 (RJ12 bus)** : « J9 RJ12 » / « 1,6=12V » / « 2,5=GND » / « 3=A 4=B » au-dessus du corps de J9, x 181,3-187,5 ; y 80,5-85,6 (avant : sur 6 segments, 1 via et une diagonale). Brochage inchangé.
- **Table des fonctions J2-J8** : 6 lignes dans l'ordre des rangées de l'embase (AUX4:URGENCE, AUX3:AILERON, AUX2:AV/AR, AUX1:PHARES, THR:ACCEL., STR:VOLANT) en x 133-143,5 ; y 98,7-106,8 (colonne droite supprimée : elle était traversée par la piste VDD verticale et un via GND) ; « BATT/PROG » devient « BATT/PROG:5V » (121,0 ; 105,0) ; le titre « RECEPTEUR J2-J8 » devient « RECEPTEUR », légende du cadre, sous son bord (140,1 ; 108,4). Texte en double « BATT/PROG:5V » (e1887a94) supprimé.
- **J10 (bornier 48 V)** : « BATTERIE 48 V » (145,8 ; 151,2) puis, sur UNE ligne, « VIS GAUCHE : 0V (-) » (147,1 ; 153,0) et « VIS DROITE : +48V (+) » (169,0 ; 153,0), hors du corps du bornier, hors des vias GND de la rangée y = 155 (avant : « VIS DROITE » sur 3 vias et à 1,1 mm du bord). Pastille 1 carrée gauche = GND_BAT = 0V ; pastille 2 droite = +48V_IN (inchangé).

### NON CORRIGÉ / à décider (FAITS)
- Boucles J7 (62,5 mm) / J8 (48,0 mm) : topologie d'origine de Nathanaël conservée ; un chemin F.Cu de 26,6 / 28,7 mm existe selon l'A* du vérificateur : décision de Nathanaël (question).
- « 1 » de « V1 » dans le disque M3 haut-droit (signalé, texte non déplacé), marges 0,3 mm de « VDD » (TP3) et « BUS RS-485 » aux disques M3 (non modifiées).
- Lecture « gauche / droite » du bornier J10 : suppose la carte vue comme sur le dessin (rien ne l'indique sur la carte).

### HYPOTHESES
- Largeur de texte de 0,86 x hauteur par caractère (mesurée sur les rendus) ; le DRC de kicad-cli (formes réelles des textes) fait foi.
- « 5V » = net VDD (note du schéma : « alim 5V ») ; tension non mesurée.

### SHA-256 de fin
- PCB `001_Controlleur_PWM.kicad_pcb` : `8A7525881F04F7CAC5EF8C9ECEB64BA6B3E508896B92615F8E052A5B1A9C44CA` (avant : `908B4A83B8C326D7D06F79A4FC91D986242D2ED25EF64EE397A90B79A9037A6C`) ; identique au fichier contrôlé (copie remplie `reprise3\refill\`).
- `.kicad_pro` `C4CEE5C1…17F4`, `.kicad_sch` `5F15980C…EB70`, `.kicad_dru` `B4D1774F…AE83`, fp-lib-table, sym-lib-table : inchangés. Aucun `*.lck`. Contrôles et rendus : `COORD\001\routage_v2\reprise3\` (drc_final, drc_final_jlc, pcbcheck.json, pcbcheck_derog.json, netcompare.json, diff_avant_vs_apres.json, photos_avant, photos_finales). Incident mineur : le dossier de sortie temporaire `reprise3\drc_copie1` (DRC d'essai sur copie) a été supprimé par erreur de manipulation ; les essais suivants (`drc_copie2` à `drc_copie4`) sont conservés.
