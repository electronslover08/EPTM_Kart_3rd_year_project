# Vérification indépendante n° 3 — carte 004 (004_Contrôleur_Direction) — 16.12.2026

Vérificateur : agent indépendant, **sans MCP**. Aucun outil `mcp__kicad__*` n'a été appelé. Pour le critère 10, j'ai seulement lu les **descriptions** de 14 outils par ToolSearch. Aucun fichier de projet n'a été écrit. Copies et sorties : `COORD\004\correction_2026-12-16\verif_3\`. Mesures faites de 20:59:17 à 21:03:44.

Chemins abrégés :
- PROJET = `CE\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\`
- GEN = `CE\_sauvegardes\2026-12-16_1631_avant_corrections\004_Contrôleur_Direction\…`
- V3 = `COORD\004\correction_2026-12-16\verif_3\`

`NOTE_CHEF_DE_PROJET.md` du 004 est absente (Test-Path False). Les étapes contrôlées sont toutes celles depuis GEN, en particulier ARRONDIS (20:38–20:45) et FINITION n° 2 (20:53–20:58).

Deux scripts nouveaux, en lecture seule (py_compile 0, pyflakes 0, exécutés avec le code 0) :
- `scripts\004_verif3_blocs.py` : compare deux `.kicad_pcb` bloc par bloc au premier niveau (multiensemble et ordre) ;
- `scripts\004_verif3_textes.py` : lit les champs de TP2 et les textes de la légende de JP1.

## Verdict

**Les critères 1 à 9 sont remplis** (`criteres_ok = true`).

Écarts trouvés :
- 1 écart **MAJEUR**, hors critères de carte : les fichiers de fabrication sont périmés, alors que la documentation les présente comme prêts à commander.
- 3 écarts **MINEURS** : 2 erreurs de texte déjà signalées en vérification 2 et non corrigées, et 1 piste du critère 10 toujours pas évaluée.

| # | Critère | Résultat mesuré | OK |
|---|---|---|---|
| 1 | netcompare 0 ; diff = changements prévus | 0 différence (52 composants / 52 empreintes / 165 pastilles / 58 nets). Le diff GEN → projet est celui de la vérification 2, plus le contour seulement (557 lignes sur 557 identiques hors Edge.Cuts). Diff du schéma identique (0 ligne différente). | oui |
| 2 | ERC : 0 erreur | 0 erreur, 5 avertissements expliqués | oui |
| 3 | DRC du projet | canari OUI 46/46 ; 29 avertissements (9 `silk_over_copper` + 20 `silk_overlap`) ; 0 erreur, 0 non connecté, parité 0 | oui |
| 4 | pcbcheck + dérogations | 15 violations, 15 couvertes, 0 non couverte, code 0, 6/6 comptes exacts | oui |
| 5 | DRC JLC | canari OUI 46/46 ; 29 avertissements de sérigraphie ; 0 cuivre, 0 perçage | oui |
| 6 | Easter eggs | 3 textes en sérigraphie ; DRC 11 → 11 (0/0/0) ; netcompare 0 → 0 ; 0 violation finale | oui |
| 7 | SHA, `.lck`, remplissage, gouttes, Board Setup | 8/8 SHA = `finition_2\fin\sha256_fin.txt` ; 0 `.lck` ; 544/544 blocs identiques après refill (multiensemble) ; 0 goutte padvia sans ancrage ; Board Setup aux cibles | oui |
| 8 | Statuts et mesures indépendantes | toutes les mesures sont conformes, contour compris | oui (écarts de texte V3-02, V3-03) |
| 9 | Rien de supprimé, rien d'interdit | 27/27 fichiers GEN présents (22 identiques, 5 modifiés prévus) ; 0 fichier modifié hors périmètre | oui |
| 10 | Points « à la main » vraiment impossibles | 4 points confirmés sans outil ; la piste `replace_component` (V2-03) n'est toujours pas évaluée | écart V3-04 |

## FAITS (avec source)

### Critère 7 — le fichier contrôlé est le fichier enregistré (contrôlé en premier, puis relu en dernier)

- **Verrous** : `Get-ChildItem -Recurse -Force -Filter *.lck` dans PROJET donne **0** à 20:59:17 et 0 à 21:03:44.
- **SHA-256** des 8 fichiers de PROJET (`V3\sha256_controle.txt`) : **identiques** à `finition_2\fin\sha256_fin.txt` (Compare-Object : 0 différence).
  - pcb `664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7` (949 921 o)
  - pro `F9F60A16735509CD511EC17EBDDC00C1E2C29C9A9464B8231949BE11E563F30B` (16 613 o)
  - sch `4731296EDBDC02E35160384A5938DD041CFABD7D0C0905FB7A2934D5FA6C4ABA` (263 326 o)
  - dru `2386A195…36FB`, prl `CFAE4520…AA81`, `_drc_violations.json` `0470871A…2F6D`, fp-lib-table `8DA330FA…0155`, sym-lib-table `7B128F0A…6D67`
- **Remplissage à jour** :
  - Copie de 26 fichiers dans `V3\refill_save\`, puis `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm --refill-zones --save-board` (options lues dans `--help` 10.0.8). Résultat : 29 violations, 0 non connecté, 0 parité, « PCB sauvegardé ».
  - SHA de la copie après sauvegarde : `FB548E6A…6533`, même taille (949 921 o). C'est le même SHA que la copie de FIN2.
  - `004_verif3_blocs.py` projet ↔ copie : 544 blocs de chaque côté, **multiensemble identique (0 bloc seulement d'un côté)**, ordre différent sur 157 rangs. Les 158 `zone`, 243 `segment`, 46 `via` et 52 `footprint` sont identiques. `diff_pcb.py` projet → copie : 0 / 0 / 0.
  - Le SHA change donc seulement à cause de l'ordre d'écriture des zones. Le contenu est celui que KiCad recalcule.
- **DRC avec et sans `--refill-zones`** : copie `V3\sans_refill\`, DRC sans refill = 29 violations. `004_drc_compare.py` projet (avec refill) ↔ sans refill donne 0 seulement A, 0 seulement B, 0 description changée. Même résultat (0/0/0) contre le DRC de `refill_save`.
- **Gouttes** (`004_fin_gouttes.py --avant GEN --apres PROJET`, puis `004_verif2_gouttes_types.py`) :
  - 156 gouttes = **141 `padvia` + 15 `track_end`**.
  - 140 gouttes ancrées avec piste. 1 goutte ancrée sur la pastille Y1.1 (OSC1) sans piste, même cas dans GEN.
  - **0 goutte pour un via Ø 0,6**.
  - Les 15 gouttes « sans ancrage » sont exactement les 15 `track_end` (piste → piste) : 12 VDD F.Cu (déjà 12 dans GEN), 2 DB0 B.Cu (111,46 ; 78,84) et (112,36 ; 79,64), 1 B B.Cu (166,84 ; 71,56).
  - Ancrages perdus depuis GEN : les 14 vias déplacés en A08. Ancrages nouveaux : 0.
- **15 vias `(free yes)` sans bloc `teardrops`** : 15 (`004_verif1_mesures.py`). C'est un point à la main (V1-05), voir le critère 10.
- **Board Setup** (lu dans le JSON du `.kicad_pro`) :
  - `min_hole_clearance` **0,35** ; `min_hole_to_hole` **0,5** ; `min_text_height` **1,0** ; `min_text_thickness` **0,15** ; `min_silk_clearance` **0,15** ; `min_track_width` **0,381**
  - par défaut : `silk_line_width` **0,15**, `silk_text_thickness` **0,15**, taille de texte 1,0 × 1,0
  - Diff GEN → PROJET : 8 clés du Board Setup + 3 clés de la classe Default (clearance 0,2 → 0,3 ; piste 0,2 → 0,508 ; via 0,6 → 0,7). **Rien d'autre.**

### Critère 1 — netcompare et diff nominatif

- `netcompare.py --pcb … --sch … --kicad-cli … --json V3\netcompare.json` : **DIFFERENCES : 0** (52 / 52 / 165 / 58).
- `diff_pcb.py --avant GEN --apres PROJET` (`V3\diff_pcb_generale.txt/.json`) :

| Type | GEN → projet | Ajouts / retraits / modifiés |
|---|---|---|
| footprint | 46 → 52 | +6 −0 ~13 |
| gr_arc | 0 → 4 | +4 |
| gr_line | 4 → 4 | +4 −4 |
| gr_text | 27 → 29 | +8 −6 ~7 |
| segment | 234 → 243 | +46 −37 ~5 |
| via | 45 → 46 | +15 −14 ~31 |
| zone_goutte | 176 → 156 | +108 −128 ~23 |

  - Fins de ligne : CRLF 27 140, 0 LF seule.
  - Comparaison ligne à ligne avec `verif_2\diff_pcb_generale.txt`, lignes Edge.Cuts exclues : **557 = 557, 0 ligne différente**. Le seul changement depuis la vérification 2 est donc le contour.
- `diff_pcb.py` sauvegarde `avant_arrondis` → PROJET (`V3\diff_pcb_arrondis.txt`) : **seulement** gr_arc +4 et gr_line +4 −4. Les 4 lignes supprimées sont fd91d1ee, f81ad7c2, 85d29561 et 33ddf5b7 (trait 0,1). Les 4 lignes et 4 arcs ajoutés ont un trait de 0,15. Rien d'autre (les remplissages ne sont pas listés par l'outil ; ils sont contrôlés par le refill, critère 7).
- `diff_sch.py` GEN → PROJET : +20 / −2 / ~2, **identique à la vérification 2** (0 ligne différente) :
  - ajouts : 3 lib_symbols, #FLG01, #FLG02, JP2, TP1–TP5, 2 labels TERM_B, 4 global_labels, jonction be377b23 ;
  - retraits : fil, jonction c5ad2b03 ;
  - modifiés : R5 (champs) ; U3 Value `PIC18F45K22-IP` → `PIC18F45K22-I/PT`.
  - Schéma en LF (14 485).
- **Changements prévus absents** :
  - 004-A02 : NC f563926a toujours en (105,41 ; 113,03) ;
  - JP2 `in_bom yes` / `exclude_from_sim no` ;
  - 3 `lib_symbol_mismatch` ;
  - gouttes des 15 vias libres ;
  - A15 : Gerbers à refaire après ARRONDIS (voir V3-01).
  - Les quatre premiers sont « à la main », avec un statut dans `correction.md`.
- **Changements non prévus** : aucun nouveau depuis la vérification 2. Ceux déjà justifiés restent : 9 champs Référence, ALARM, légende JP1 découpée en EXT / BUS.

### Critère 2 — ERC kicad-cli (`drc_copie.py`, `V3\drc_projet\projet_erc.json`)

0 erreur, 5 avertissements :
- 3 `lib_symbol_mismatch` : #FLG01 (24,13 ; 152,4), #FLG02 (39,37 ; 187,96), JP2 (182,88 ; 93,98). Ce sont les copies de symboles embarquées écrites par le MCP. Point à la main.
- 1 `multiple_net_names` : label global VDD (133,35 ; 30,48) / #PWR07 (38,1 ; 90,17). Voulu (VDD = 5 V logique), existait avant correction.
- 1 `no_connect_connected` : R12.1 (266,7 ; 74,93) / NC (105,41 ; 113,03). C'est 004-A02, à la main.

### Critère 3 — DRC du projet (`drc_copie.py --projet PROJET --pcb … --sch … --sortie V3\drc_projet --nom projet`)

- Contrôles de l'outil : « DRU chargé (canari) : OUI {vias 46, assertion_canari 46} » ; « SHA-256 du projet d'origine inchangé : True ; PCB de la sous-copie inchangé : True » ; code 0.
- **29 violations, toutes `warning` ; 0 erreur, 0 non connecté, parité 0.**
- 9 `silk_over_copper` (règle U08 0,15) :
  - F1 (124,7 ; 103,5), (124,7 ; 109,5), (128,6 ; 103,5), (128,6 ; 109,5) ;
  - F2 (154,7 ; 86,5), (158,6 ; 86,5), (154,7 ; 92,5), (158,6 ; 92,5) ;
  - D2 (170,95 ; 95,85).
  - Valeurs réelles 0,090 à 0,094 mm. Traits de bibliothèque (004-C02), présents dans GEN ; JLC rogne la sérigraphie sur le cuivre nu.
- 20 `silk_overlap` : contours de bibliothèque de LED voisines D1/D7, D7/D6, D6/D5, D5/D4, D4/D3 (x 139,9 et 143,96 ; y 69,7–81,7). Ils sont révélés par `min_silk_clearance` 0,15 et n'ont aucun effet de fabrication.
- `004_drc_compare.py` FIN2 (`finition_2\fin\drc_projet\projet_drc.json`) ↔ V3 : 0 / 0 / 0.
- Aucune violation `copper_edge_clearance`, `silk_edge_clearance` ni `invalid_outline`.

### Critère 4 — pcbcheck (`V3\pcbcheck.json`, `V3\pcbcheck_derog.json`)

- `pcbcheck.py --rules regles_unifiees.json --card 004` : 15 violations = 4 bornier < 1,27 + 5 signal 0,40 + 5 textes cuivre h 1,4 < 1,5 + 1 traits < 0,15.
- `pcbcheck_derog.py` : **15 couvertes, 0 non couverte, code 0** ; D-004-01 1/1 (219 traits), D-004-02 1/1 (3), D-004-03 1/1 (24), D-004-04 5/5, D-004-05 4/4, D-004-06 5/5.

### Critère 5 — DRC JLC (`drc_copie.py … --dru scripts\audit_JLC.kicad_dru --sans-erc`)

- Canari OUI 46/46 ; 29 violations : les mêmes 9 `silk_over_copper` (règle « JLC sérigraphie 0,15 ») + 20 `silk_overlap`.
- `004_drc_compare.py` projet ↔ JLC : 0 seulement A, 0 seulement B ; 9 descriptions changées, seulement par le nom de la règle.
- **0 violation de cuivre ou de perçage** ; 0 non connecté ; parité 0.

### Critère 6 — Easter eggs

- Preuves relancées :
  - `004_drc_compare.py --a S3\eggs_avant\t1_drc.json --b S3\eggs_apres\e1_drc.json` : 11 → 11, 0 seulement avant, 0 seulement après, 0 description changée ;
  - `S3\eggs_avant\netcompare.json` et `S3\eggs_apres\netcompare.json` : 0 différence (52/52/165/58).
- DRC finaux (projet et JLC) : **0** occurrence des uuid c4bc1f4f, 86bfed0d et c35bd8ec.
- Les 3 textes, mesurés par `004_verif1_mesures.py` (boîtes estimées) :

| Texte | Couche | h / trait | Courtyard le plus proche | Pastille la plus proche | Via |
|---|---|---|---|---|---|
| E1 « 1 pas = 0,36° » | B.SilkS miroir | 1,5 / 0,30 | 2,00 mm (U3) | 2,29 mm (U3.23) | 6,86 mm |
| E2 « JP2 = fin de bus » | B.SilkS miroir | 1,5 / 0,30 | 1,12 mm (Y1) | 1,38 mm (Y1.1) | 5,16 mm |
| E3 « Tout droit ! » | F.SilkS | 1,2 / 0,20 | 6,89 mm (J10) | 9,62 mm (Y1.1) | 13,17 mm |

  - Texte requis le plus proche : 3,92 mm.
  - Nets 48 V : 0.
  - Les 3 eggs respectent : ≤ 3 textes, h ≥ 1,0, trait ≥ 0,15.

### Critère 8 — statuts et mesures indépendantes

- `correction.md`, tableau récapitulatif : les 20 ID (004-A01 à A16, C01 à C04) ont un statut, avec les lignes V1-01 à V1-06, ARR et FIN2-1/2.
- **Vias** : 46, couples {0,7/0,3 : 46}, anneau minimal 0,20 mm.
- **R06** : minimum **1,0456 mm**, 0 via à moins de 1,00 mm (pcbcheck : 1,046).
- **Trou–cuivre** (pistes + vias + pastilles + remplissages, 101 trous) : minimum **0,3505 mm** (NPTH J11 (174,5 ; 63,88) ↔ zone GND F.Cu), 0 trou < 0,35. GEN : 0,2505, 6 trous < 0,35.
- **JP2** (164,3 ; 78,9 ; 90°) : JP2.1 /TERM_B, JP2.2 B. **R5** (167,8 ; 80,2) : R5.1 /TERM_B, R5.2 A. JP2 est donc en série avec R5.
- **Points de test** : TP1 GND (171,0 ; 83,6) ; TP2 VDD (148,2 ; 104,0) ; TP3 BUS_12V_F (176,5 ; 87,0) ; TP4 A (171,3 ; 80,2) ; TP5 B (167,6 ; 77,6). Aucun TP sur OSC1 ni OSC2.
- **Segments et vias du plan** : les 23 segments A07/A10/A11 sont retrouvés (uuid, net, couche, largeur). Les vias cdd10c88 (B) et f89f6c28 (TX1) sont en 0,7/0,3.
- **A09** : 5/5 segments à **0,40 mm** (abff9094, b95213d6 B ; 9809010e, 20dc8720, f6ba2df5 DB0 ; B.Cu). Histogramme des largeurs : {0,4 : 5 ; 0,508 : 190 ; 1,27 : 48}.
- **A12** : e434a957 B.Cu + c85b35d0 B.SilkS « 004_Contrôleur_Direction V1 » ; bf13c115 B.Cu + 9fe9b869 B.SilkS « BACNAT - 16.12.2026 ». 1,5 / 0,30, **miroir**, jumeaux à 0,0 mm. Textes interdits : 0.
- **A13** : ALARM, PEND, PWR, CCW, PUL, CW en h **1,0**, trait 0,15. Sérigraphie de carte : h minimale 1,0, trait minimal 0,15.
- **U3** : `PIC18F45K22-I/PT` au schéma et au PCB.
- **Légende JP1 / étiquette TP2** (`004_verif3_textes.py`) :
  - étiquette `${VALUE}` de TP2 en local (3,9 ; 0), donc (152,1 ; 104,0), h 1,4, F.SilkS + F.Cu ;
  - « EXT » e5ca5ab0 (144,45 ; 107,0) et « BUS » 296429d4 (151,08 ; 106,336), 1,0 / 0,2 ;
  - DRC projet et JLC (`min_silk_clearance` 0,15, U08) : **0** violation sur e5ca5ab0, 296429d4, TP2 e7663c5e et JP1 0b0acf82.
  - JP1 est absent du diff (0 ligne).
- **CONTOUR** (`arrondis_coins.py`, `pcbcheck.py`) :
  - Un seul contour Edge.Cuts de 8 éléments (4 `gr_line` + 4 `gr_arc`), **fermé** (pcbcheck `ferme=True`).
  - Boîte 100,0000 × 54,0000 mm (100–200 ; 60–114), inchangée par rapport à GEN.
  - Les 4 coins ont dx = dy = 5,0000 mm, donc un rayon de 5,0000 mm. Arcs centrés sur M3x1 (105 ; 65), M3x2 (195 ; 65), M3x3 (105 ; 109) et M3x4 (195 ; 109) : **écart 0,0000 mm** aux 4 coins.
  - Trait **0,15 mm** sur les 8 éléments.
  - **Cuivre (remplissage GND F.Cu / B.Cu) à 0,5005 mm du bord** au plus près, dans chaque fenêtre de coin. La piste la plus proche est à 6,565 mm. Pas de `copper_edge_clearance` au DRC.

### Critère 9 — rien de supprimé, rien d'interdit

- GEN (dossier de carte) : 27 fichiers, 3 079 096 o. **27 présents** dans `CE\004_Contrôleur_Direction\`. 22 ont un SHA identique ; 5 sont modifiés comme prévu (pcb, pro, sch, fp-lib-table, sym-lib-table). 0 fichier de GEN modifié après 16:32.
- `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb`, `doc\Devis` et `doc\compte_google_commandes` : **0 fichier modifié après 16:31**.
- **JP1** : 0 ligne de diff.
- **Quartz** : 0 segment OSC1/OSC2 modifié. Seules les 4 vias de quartz ont été agrandies sur place (A08, prévu) et leurs gouttes régénérées.
- **RJ12** : J9/J11 = 1/6 BUS_12V, 2/5 GND, 3 A, 4 B ; J1 inchangé. Pour J9/J11, seuls les champs Référence ont bougé.
- Pas de capteur d'angle, d'ENA ni de fin de course (diff_sch).

### Critère 10 — points laissés « à la main »

Descriptions lues par ToolSearch, sans appel : `edit_schematic_component`, `batch_edit_schematic_components`, `set_schematic_component_property`, `remove_schematic_component_property`, `delete_schematic_wire`, `set_footprint_type`, `replace_component`, `edit_component`, `add_via`, `delete_trace`, `route_trace`, `route_pad_to_pad`, `update_symbol_from_library`, `set_component_variant`. J'ai aussi lu `MCP_CAPACITES_2026-12-16.md` (l. 42, 65, 75, 81).

| Point | Outil possible ? | Conclusion |
|---|---|---|
| NC f563926a (A02) | `delete_schematic_wire` supprime un segment de fil par coordonnées. Les autres `delete_*` visent des symboles et des labels. MCP_CAPACITES l. 42 : NON. | à la main, confirmé |
| JP2 `in_bom` / `exclude_from_sim` | `edit_schematic_component` et `set_schematic_component_property` ne règlent que des champs (property), pas les attributs. `set_component_variant` règle le DNP par variante. `set_footprint_type(exclude_from_bom)` agit côté PCB et crée 1 `footprint_symbol_mismatch` (essai de FIN). | à la main, confirmé |
| 3 `lib_symbol_mismatch` | `update_symbol_from_library` existe et a été essayé (sonde du 16.12) : l'avertissement reste (MCP_CAPACITES l. 81). | à la main, confirmé (`libraryName` exact de l'essai NON VÉRIFIÉ) |
| 15 vias `(free yes)` sans goutte | `add_via` n'accepte que net, position et viaType. `route_pad_to_pad` insère un via au milieu, ce qui ne garde pas les positions A08 (R06). Aucun paramètre free ni teardrop. | à la main, confirmé |
| 9 `silk_over_copper` (C02) + 20 `silk_overlap` LED | `replace_component` / `edit_component(footprint)` permutent l'empreinte posée, et `register_footprint_library` a déjà servi (C04). La piste V2-03 (bibliothèque projet corrigée) n'a **toujours pas été évaluée** : la recherche de FIN2 ne cite pas `replace_component`. | écart V3-04 (NON VÉRIFIÉ, sans effet de fabrication) |

### Fabrication (constat hors critères 1 à 9)

- `CE\004_Contrôleur_Direction\Documents\Gerber_JLC\2026-12-16\` : tous les fichiers datent de 18:40–18:52. Ils viennent du PCB `831FB3DC…`, qui précède ARRONDIS (20:42).
- `gerber\004_Controleur_Direction-Edge_Cuts.gm1` contient **4 tracés D01 et 0 arc (G02/G03)** : c'est le contour rectangulaire.
- L'implantation et la liste de montage (18:50) viennent du même PCB.
- Pourtant :
  - `correction.md`, ligne 004-A15 du tableau, dit « CORRIGÉ » (seule la ligne ARR dit « Gerbers du 18:40 périmés ») ;
  - `A_FAIRE_A_LA_MAIN.md` § 2, puce « Fabrication 004 », dit de téléverser `004_Controleur_Direction_Gerber_JLC_2026-12-16.zip` « fait depuis le PCB SHA `831FB3DC…` » et ne signale pas que ces fichiers sont périmés.

## HYPOTHÈSES

- H1 : le SHA différent de la copie re-remplie (`FB548E6A`) ne vient que de l'ordre d'écriture des zones par kicad-cli. Le multiensemble des 544 blocs est identique, donc les Gerbers seraient identiques. Je n'ai pas fait d'export Gerber comparatif.
- H2 : les 3 gouttes `track_end` nouvelles en B.Cu viennent du passage 0,40 → 0,508 aux bouts des segments A09 abff9094, 9809010e et f6ba2df5 (positions concordantes).
- H3 : l'avertissement ERC `multiple_net_names` cite un autre exemple (#PWR07) que celui de la vérification 2 (#PWR04), alors que le schéma a le même SHA. Cela vient de l'ordre de parcours de kicad-cli.

## ÉCARTS

| ID | Gravité | Constat | Correction demandée | Faisable par MCP / exception |
|---|---|---|---|---|
| V3-01 | MAJEUR | Fabrication périmée : Gerbers, zip, perçage, implantation et liste de montage du 16.12 18:40–18:52 viennent du PCB `831FB3DC`, d'avant ARRONDIS (Edge_Cuts.gm1 : 4 D01, 0 arc). `correction.md` (ligne A15 « CORRIGÉ ») et `A_FAIRE_A_LA_MAIN.md` § 2 (« téléverser … zip ») invitent à commander ces fichiers. | Refaire l'étape fabrication (kicad-cli, sans MCP) depuis le PCB `664503B6…E3D7` : Gerbers, perçage, zip, LISEZMOI (« coins R 5 centrés sur M3, trait 0,15 »), implantation. Contrôler l'Edge.Cuts (4 arcs R 5). Puis mettre à jour la ligne A15 et la puce « Fabrication 004 ». | oui (kicad-cli, étape fabrication) |
| V3-02 | MINEUR | V2-01 non appliqué : `correction.md` l. 31, « 004-A11 … CORRIGÉ (sauf l'étiquette de TP2 : recouvrement NON CORRIGÉ, voir S3) », alors que la mesure donne 0 violation (corrigé en FIN, V1-02). | Remplacer par « CORRIGÉ (étiquette de TP2 : corrigée en FIN, V1-02) ». Texte seulement. | oui (texte) |
| V3-03 | MINEUR | V2-02 non appliqué : `correction.md` l. 14 (« bruit de méthode ») et l. 383, ainsi que `A_FAIRE_A_LA_MAIN.md` l. 30 (« bruit de mesure »). Mesure : les 15 gouttes sans ancrage sont les 15 gouttes `track_end` (piste → piste ; 12 VDD F.Cu, 2 DB0 et 1 B B.Cu), et les 141 `padvia` sont ancrées. | Corriger l'explication et citer `scripts\004_verif2_gouttes_types.py`. Texte seulement. | oui (texte) |
| V3-04 | MINEUR | Critère 10, V2-03 toujours ouvert : les 29 avertissements de sérigraphie de bibliothèque sont laissés « à la main » sans avoir évalué `replace_component` / `edit_component(footprint)` avec une copie projet corrigée des empreintes LED 1206, Fuseholder 5×20 et D_SMB (`register_footprint_library`, comme pour `lib_TestPoint`). | Sonde sur une COPIE (D1 d'abord) : netcompare, parité, diff. Si les nets ou la parité cassent, noter « NON faisable » avec la mesure. Sinon, ou en parallèle, faire accepter ces 29 avertissements par écrit par Nathanaël (aucun effet de fabrication). | oui (piste NON VÉRIFIÉE) |

## RECOMMANDATIONS

1. **Avant toute commande JLCPCB**, refaire la fabrication (V3-01) depuis le PCB `664503B6…E3D7` et retirer la consigne « téléverser le zip du 18:40 ».
2. Corriger les textes V3-02 et V3-03. Aucune modification de la carte n'est nécessaire.
3. Décider V3-04 : essai sur copie, ou acceptation écrite.
4. Liste à la main inchangée, à faire en une session KiCad : NC f563926a ; JP2 exclu de la BOM et de la simulation, puis « Mettre à jour le PCB » ; mise à jour des 3 symboles ; 15 vias libres + gouttes. Ensuite : `drc_copie.py` (projet + JLC), netcompare, `pcbcheck_derog.py`, `pro_board_setup.py` (doit répondre « rien à changer »), puis **refaire la fabrication** (le SHA change).
5. `JETON_MCP.txt` indique en ce moment « 003 / Etape FIN 20:59 ». Le MCP sert une seule carte à la fois. Si un agent touche le 004 par le MCP plus tard, relire le `.kicad_pro` (le MCP réécrit l'ancien Board Setup ; FAIT 3 fois).

## Commandes exécutées (PowerShell 5.1, Python système)

- `scripts\drc_copie.py --projet PROJET --pcb 004_Contrôleur_Direction.kicad_pcb --sch 004_Contrôleur_Direction.kicad_sch --sortie V3\drc_projet --nom projet --kicad-cli …` → code 0.
- `scripts\drc_copie.py … --sortie V3\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc --kicad-cli …` → code 0.
- `scripts\netcompare.py --pcb … --sch … --kicad-cli … --json V3\netcompare.json` → 0 différence.
- `scripts\pcbcheck.py --pcb … --rules scripts\regles_unifiees.json --card 004 --json V3\pcbcheck.json` ; `scripts\pcbcheck_derog.py --pcbcheck V3\pcbcheck.json --derog 004\derogations.json --pcb … --json V3\pcbcheck_derog.json` → code 0.
- `scripts\diff_pcb.py --avant GEN\… --apres PROJET\…` (`V3\diff_pcb_generale.*`) ; idem depuis `_sauvegarde_2026-12-16_avant_arrondis` (`V3\diff_pcb_arrondis.*`) ; idem projet → `V3\refill_save` (`V3\diff_projet_refillsave.txt`) ; `scripts\diff_sch.py --avant GEN\… --apres PROJET\…` (`V3\diff_sch_generale.*`).
- `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm -o V3\sans_refill_drc.json V3\sans_refill\…kicad_pcb` ; idem avec `--refill-zones --save-board -o V3\refill_save_drc.json V3\refill_save\…kicad_pcb` (copies seulement).
- `scripts\004_verif3_blocs.py --a PROJET\…kicad_pcb --b V3\refill_save\…kicad_pcb` (`V3\blocs_projet_refillsave.txt`).
- `scripts\004_drc_compare.py` : projet ↔ sans refill, projet ↔ refill_save, FIN2 ↔ V3, projet ↔ JLC, `S3\eggs_avant\t1_drc.json` ↔ `S3\eggs_apres\e1_drc.json`.
- `scripts\004_fin_gouttes.py --avant GEN\… --apres PROJET\…` ; `scripts\004_verif2_gouttes_types.py --pcb GEN\… --pcb PROJET\…`.
- `scripts\004_verif1_mesures.py --pcb PROJET\… --avant GEN\… --refill V3\refill_save\… --sch … --pro … --pro-avant GEN\….kicad_pro --json V3\mesures.json`.
- `scripts\arrondis_coins.py --pcb PROJET\… --json V3\arrondis_coins.json` ; `scripts\004_verif3_textes.py --pcb PROJET\…`.
- `Get-ChildItem` / `Get-FileHash` : `.lck`, SHA-256, fichiers GEN, dossiers hors périmètre, dates et contenu des fichiers `Documents\Gerber_JLC`.
