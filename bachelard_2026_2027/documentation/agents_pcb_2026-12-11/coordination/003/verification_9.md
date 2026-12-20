# Vérification indépendante n° 9 — carte 003 (003_Contrôleur_Phares_Aileron_Urgence), après RENOMMAGE — 16.12.2026

Vérificateur : agent indépendant, **sans MCP**. Aucun outil `mcp__kicad__*` n'a été appelé. Pour le critère 10, j'ai seulement lu par ToolSearch les descriptions de 10 outils (`save_project`, `save_as`, `annotate_schematic`, `set_sheet_property`, `edit_schematic_component`, `add_schematic_text`, `list_schematic_texts`, `sync_schematic_to_board`, `edit_component`, `replace_instance_lib_ids`). Aucun fichier de projet n'a été écrit. Copies et sorties : `COORD\003\correction_2026-12-16\verif_9\` (V9). Mesures faites de 21:31 à 21:35 sur les fichiers **enregistrés**, après la fin du RENOMMAGE (21:30).

Chemins abrégés :
- PROJET = `CE\003_Contrôleur_Phares_Aileron_Urgence\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron_Urgence\` ;
- GEN = `CE\_sauvegardes\2026-12-16_1631_avant_corrections\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` ;
- ARCH = `CE\_archives\2026-12-16\003_Contrôleur_Phares_Aileron\` ;
- `py` = Python système ; scripts = `COORD\scripts\` (aucun script nouveau : seulement des scripts existants, et PowerShell pour les comptes) ;
- N = `003_Contrôleur_Phares_Aileron_Urgence`.

## Verdict

**Les critères 1 à 9 sont tous remplis.** Le renommage ne change pas la carte : netcompare 0, 0 « ? », DRC et ERC identiques à V2 (mêmes types, mêmes nombres, mêmes objets). Les fichiers contrôlés sont les fichiers enregistrés (11/11 SHA-256 = `renommage\fin\sha256_fin.txt`), sans aucun `.lck`.

**Le critère 10 ne relève aucun écart** : aucun point laissé à la main n'est faisable par le MCP ou par les exceptions (a) et (b).

Restent 3 points MINEURS, tous à la main. Le plus important est le **renommage inachevé dans les fichiers** : 129 instances `(project …)`, 39 `sheetfile`, 7 `sheetname` et 2 clés `.kicad_pro`/`.kicad_prl` portent encore l'ancien nom. Ces clés sont sans effet sur la netlist, le DRC et les Gerbers.

| # | Critère | Résultat mesuré | OK |
|---|---|---|---|
| 1 | netcompare 0 ; diff = changements prévus | 0 différence (73 / 73 / 252 / 86) ; diff GEN → PROJET identique à V2 ligne pour ligne (683 lignes, seul le chemin du JSON change) ; diff_sch racine +15/−0/~1, Relais 0/0/0 | oui |
| 2 | ERC 0 erreur | 0 erreur, 11 avertissements (9 `lib_symbol_mismatch`, 1 `missing_unit`, 1 `multiple_net_names`), = V2 | oui |
| 3 | DRC projet | canari OUI 68/68 ; 12 avertissements ; 0 erreur ; 0 non connecté ; parité 0 ; 0/0/0 contre V2 | oui |
| 4 | pcbcheck + dérogations | 20 violations, 20 couvertes, 0 non couverte, code 0 ; 6/6 dérogations au compte exact | oui |
| 5 | DRC JLC | canari OUI ; 0 cuivre/perçage ; 12 avertissements = V2 (0/0/0) | oui |
| 6 | Easter eggs | 3, sérigraphie seule (133 `gr_poly` B.SilkS + 1 texte F.SilkS) ; texte 1,5/0,2, trait 0,15 ; preuves S3 avant/après 12 = 12, netcompare 0 = 0 | oui |
| 7 | Fichier contrôlé | 11/11 SHA ; 0 `.lck` ; DRC sans/avec refill 0/0/0 ; régénération = `87E45AB6…718B`, diff 0/0/0, gouttes 210 → 210 ; Board Setup aux cibles | oui |
| 8 | Statuts + mesures indépendantes | `mesures.txt` identique à V2 (0 ligne différente) ; contour conforme ; tous les ID ont un statut dans `correction.md` | oui |
| 9 | Rien de supprimé, rien d'interdit | 354/354 fichiers GEN de la carte présents (348 identiques, 6 modifiés prévus) ; 0 fichier hors périmètre modifié ; sauvegarde générale intacte | oui |
| 10 | Points à la main | 6 points, tous impossibles par le MCP ou les exceptions | aucun écart |

## FAITS (avec source)

### Critère 7 — fichier contrôlé (fait en premier, 21:31, refait à 21:35)
- `Get-ChildItem -Recurse -Force -Filter *.lck`, sur PROJET et sur la carte entière : **0** au début et **0** à la fin. Aucun processus kicad/eeschema/pcbnew. `JETON_MCP.txt` à 21:35 : « 002 / Etape ARRONDIS » : il est pris par une autre carte, pas par la 003.
- `Get-FileHash` des 11 fichiers de PROJET = `renommage\fin\sha256_fin.txt` : **11/11 égaux**, au début et à la fin.
  - pcb `B8BC585E54CB4272EA6EB0D31F68F1AE78E0FCC64E8D19AA9243405F81A366EA` (1 581 537 o) ;
  - pro `5E83037889CF168651C0AE4A10896C8883F69B62F5511E34227E6DED9040181C` (19 999 o) ;
  - sch `60836D4E…4997`, Relais `2E72575F…8D8B`, dru `2386A195…36FB`, prl `F1DBC532…3B99`, fp-lib-table `E40572EE…6C78`, sym-lib-table `193D2396…6215`, plus `.dsn`, `_drc_violations.json` et `ERC.rpt`.
- `drc_copie.py` : « SHA-256 du projet d'origine inchangé : True (5 fichiers) ; PCB de la sous-copie inchangé : True ».
- **Remplissage à jour.** J'ai fait une copie complète `V9\sans_refill\` (robocopy sans `*-backups`, `.mcp-backups`, `_sauvegarde*`, `.history` : 29 fichiers). Sur cette copie, `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm`, **sans** `--refill-zones` (options lues dans `--help`), donne 12 violations, 0 non connecté, parité 0. `004_drc_compare.py` contre le DRC avec refill : seulement A 0, seulement B 0, description changée 0.
- **Gouttes régénérées.** Même commande avec `--refill-zones --save-board`, sur la copie `V9\refill_save\` seulement : « PCB sauvegardé », SHA **`87E45AB6…718B`**, 1 581 537 o. C'est le même SHA que la copie régénérée de FINITION n° 2 et de V2.
  - `diff_pcb.py` PROJET → copie : **+0 −0 ~0** ;
  - `004_verif3_blocs.py` : 977 = 977 blocs, **multiensemble identique** (0 / 0) ; seul l'ordre diffère (210 rangs, blocs `zone`) ;
  - `004_fin_gouttes.py` PROJET → copie : 210 → 210, ancrages perdus 0, gagnés 0 ;
  - DRC de la copie contre le projet : 0/0/0.
- **Gouttes sans ancrage via/pastille** (`004_fin_gouttes.py`, `003_verif2_gouttes_piste.py`, `V9\gouttes_piste.txt`) : 14 gouttes, plus 1 sans piste (R12.1, déjà dans GEN).
  - Les 14 ont chacune une piste voisine **plus large**, du même net et de la même couche, avec un sommet sur son bord :
    - 10 jonctions 0,381 → 0,508 : DAC_CS ×5, SPI1_SCK ×2, VDD 1b51e484, B 80777541, OSC1 c1a7a6c5 ;
    - 4 jonctions 0,508 → 1,27 : VDD 3190b0a8 ×2 et 03deb315 ×2.
  - KiCad les recrée à l'identique : ce sont des gouttes piste-piste, **0 goutte périmée**. Constat = V2.
- **Board Setup** (`003_verif2_lit_pro.py PROJET\N.kicad_pro`) :
  - rules : `min_track_width` **0,381**, `min_hole_clearance` **0,35**, `min_hole_to_hole` **0,5**, `min_text_height` **1,0**, `min_text_thickness` **0,15**, `min_silk_clearance` **0,15** ;
  - defaults : `silk_line_width` **0,15**, `silk_text_thickness` **0,15**, taille 1,0 / 1,0.
  - `pro_board_setup.py --pro V9\sans_refill\N.kicad_pro --sauvegarde V9\pro_essai_sauvegarde --essai` : « Rien a changer », code 0.

### Critère 1 — netcompare et diff nominatif
- `py scripts\netcompare.py --pcb PROJET\N.kicad_pcb --sch PROJET\N.kicad_sch --kicad-cli … --json V9\netcompare.json` : **DIFFERENCES : 0**. 73 composants, 73 empreintes, 252 pastilles, 86 nets.
- `py scripts\diff_pcb.py --avant GEN\003_contrôleur_phares_aileron.kicad_pcb --apres PROJET\N.kicad_pcb --json V9\diff_pcb_generale.json` (`V9\diff_pcb_generale.txt`). CRLF 41 607 → 43 723, 0 LF seule.
  - Résultat par type :
    - footprint 66 → 73 (+7 ~9) ;
    - gr_arc 0 → 4 ;
    - gr_line +4 −4 ;
    - gr_poly 0 → 133 ;
    - gr_text +4 −3 ~7 ;
    - segment +33 −25 ~60 ;
    - via +14 −14 ;
    - zone_goutte 234 → 210.
  - `Compare-Object` avec `verif_2\diff_pcb_generale.txt` : **683 = 683 lignes, une seule ligne différente, le chemin du JSON**. Le renommage n'a donc rien changé au contenu du PCB.
  - Le tableau nominatif de V2 s'applique sans changement : TP1–TP7 (A04), U3 (A07), références U1/C6 (C02) et 6 `silk_overlap` (FINITION), contour (ARR-1/2), EE1/EE3 (A11), textes A05/A06/A10/EE2, segments A02/A03/A04, 14 vias A02, gouttes C01.
- `diff_sch.py` racine GEN → PROJET\N.kicad_sch (`V9\diff_sch_racine.txt`) : **+15 / −0 / ~1**.
  - Ajouts : lib_symbol TestPoint_EPTM:TP, TP1–TP7, #PWR016/#PWR017, 5 global_labels (B, A, BUS_12V_F, VDD, PCB_ADC).
  - Modification : valeur de U3 PIC18F45K22-IP → PIC18F45K22-I/PT.
  - 0 référence en double. Instances : un seul nom de projet, l'**ancien** (60).
- `diff_sch.py` Relais : **0/0/0**, SHA = GEN.
- **Changements non prévus** : aucun nouveau depuis V2. Ceux de V2 restent justifiés : 6 références et « ENTRÉE » déplacés pour `silk_overlap`, « <- ICSP » centré, U1 décalée de 0,2 mm, 14 vias libres, extrémités à 1 nm.
- **Changements prévus encore absents** :
  - renommage interne des instances (à la main, voir critère 10) ;
  - note « F1 : 250 mA » (à la main) ;
  - M9 (facultatif) ;
  - A08 BOM et A09 Gerber (fabrication, après A10).
  - Tous ont un statut dans `correction.md`.

### Contrôles propres au renommage
- **Nouveau projet** : netcompare 0 ; netlist `kicad-cli sch export netlist --format kicadsexpr` (sur la copie `V9\sans_refill\`) : **73 composants, 0 « ? », 0 doublon**, Sheetfile 39 × `N.kicad_sch` + 34 × `Relais.kicad_sch`.
- **ERC et DRC identiques à V2** :
  - DRC : `004_drc_compare.py verif_2\drc_projet\projet_drc.json ↔ V9` donne 0/0/0, et JLC 0/0/0.
  - ERC : 11 = 11, mêmes types, mêmes feuilles. Une seule nuance : l'objet cité par `multiple_net_names` (label global VDD + un symbole `power:+5V`) change d'un passage à l'autre, alors que le schéma est identique octet pour octet. On voit #PWR01 en V2 et avant l'enregistrement, #PWR04 après la sync et #PWR012 ici ; les trois sont des `power:+5V`. C'est le même avertissement : KiCad cite un symbole parmi plusieurs.
- **Casse unifiée** : `N.kicad_pcb` (GEN : `003_contrôleur_phares_aileron.kicad_pcb`).
- **Fichiers renommés** : `.kicad_pro`, `.kicad_sch`, `.kicad_pcb`, `.kicad_prl` et `.kicad_dru` sont tous en `N.*`.
- **Cohérence des noms** (comptes PowerShell, regex sur le texte) :
  - `.kicad_pro` : 3 × le nouveau nom (`meta.filename`, `top_level_sheets[0].filename` et `.name`) et 2 × l'ancien (`specctra_dsn` l. 665, `sheets[0][1]` l. 795).
  - `004_fin_pro_diff.py GEN → PROJET` : **exactement 14 clés**, soit 8 Board Setup, 3 `track_width` de classe et ces 3 clés de nom. Rien d'autre.
  - `.kicad_prl` : `meta.filename` = « 003_Contrôleur_Phares_Aileron.kicad_prl » (l. 66), toujours l'ancien nom.
  - `.kicad_dru`, tables : 0 nom de projet.
- **Inchangés** (SHA ARCH → PROJET) : `Relais.kicad_sch`, `fp-lib-table`, `sym-lib-table`, et les 18 fichiers des 4 `lib_*`. Soit 21 fichiers comparés, 0 différent.
- **Tables** : 4 bibliothèques en `${KIPRJMOD}` dans chacune, dont TestPoint_EPTM.
- **Archive** : ARCH existe. Elle contient 2 527 fichiers / 131 143 748 o (= les comptes déclarés) et 0 `.lck`. L'ancien chemin `CE\003_Contrôleur_Phares_Aileron\` n'existe plus. Le déplacement est justifié, puisque tous les contrôles du nouveau projet sont bons.
- **ARCHITECTURE.md** (`COORD\ARCHITECTURE.md` l. 39–42) : 4 lignes du renommage, avec les comptes et l'état « FAIT » ; le reste à la main y est cité.
- **Instances `(project …)`** :
  - racine : **61 à l'ancien nom** (60 symboles + 1 feuille) et **0 au nouveau** ;
  - Relais : **68 à l'ancien nom** et **0 au nouveau** ;
  - total 129 / 0 (= `correction.md`). À mettre à jour à la main dans Eeschema.
- **PCB** :
  - 39 `(sheetfile "003_Contrôleur_Phares_Aileron.kicad_sch")` et 0 au nouveau nom ;
  - 7 `(sheetname "003_Contrôleur_Phares_Aileron")`, exactement TP1–TP7 (posés par la sync S1 ; GEN : 0 tel `sheetname`) ;
  - les autres `sheetname` (32 « / », 28 « /Relais/ », 6 « Relais ») sont comme dans GEN ;
  - 2 textes au nouveau nom (F.Cu + F.SilkS).
- `.mcp-backups\` dans PROJET : 1 fichier (`N.kicad_pcb.20261216-212651-413`), écrit par la sync MCP réelle du renommage. C'est le comportement connu (MCP_CAPACITES F1), pas un défaut.

### Critère 2 — ERC (`V9\drc_projet\projet_erc.json`)
0 erreur et 11 avertissements :
- 9 `lib_symbol_mismatch` : JP2, #FLG01, #FLG02, D3, D5, D6, D7, D8, D9. Ce sont des copies embarquées, facultatives ; l'essai `update_symbol_from_library` de FINITION a laissé 9 → 9.
- 1 `missing_unit` : K7 unité C (proposition B01, non appliquée).
- 1 `multiple_net_names` : VDD / +5V, voulu (B02, non appliqué).

### Critère 3 — DRC projet
- Commande : `py scripts\drc_copie.py --projet PROJET --pcb N.kicad_pcb --sch N.kicad_sch --sortie V9\drc_projet --nom projet --kicad-cli …`, code 0.
- **Canari OUI {vias 68, assertion_canari 68}**.
- 12 violations, toutes `warning`. **0 erreur, 0 non connecté, parité 0**.
- 11 `silk_over_copper` (règle U08) sur des graphismes de bibliothèque : F1 ×4, F2 ×4, D2 ×1, logo U4 ×2. Acceptés par Q2.
- 1 `lib_footprint_mismatch` C7 (arrondi de 2 µm).
- 0 `copper_edge_clearance`, 0 `silk_edge_clearance`.

### Critère 4 — pcbcheck
- `py scripts\pcbcheck.py --pcb PROJET\N.kicad_pcb --rules scripts\regles_unifiees.json --card 003 --json V9\pcbcheck.json` : **20 violations**. Ce sont 6 pistes < 0,508 hors du pied du QFP, 4 vias ≠ 0,7/0,3, 9 textes cuivre < 1,5 mm et 1 ligne de traits de sérigraphie < 0,15.
- `pcbcheck_derog.py … --derog COORD\003\derogations.json` (SHA `ED7E79F4…A6C4`, inchangé depuis V2) : **20 couvertes, 0 non couverte, code 0**.
- Comptes par dérogation : D-003-01 1/1 (406 traits), D-003-02 1/1, D-003-03 1/1, D-003-04 6/6, D-003-05 4/4, D-003-06 9/9.

### Critère 5 — DRC JLC
- `drc_copie.py … --sortie V9\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc`, code 0 ; canari OUI 68/68.
- 12 avertissements (11 `silk_over_copper` « JLC sérigraphie », C7).
- **0 cuivre/perçage**, 0 non connecté, parité 0 ; 0/0/0 contre V2.

### Critère 6 — Easter eggs (`V9\mesures.json`)
- **EE1** : 121 `gr_poly` B.SilkS pleins, trait 0,15, hauteur 1,75 mm.
  - Pastille de face B la plus proche : TP5.1 à 2,525 mm ; courtyard TP5 à 2,025 mm, 0 recouvert.
  - Texte requis à 2,065 mm ; cuivre 48 V à 64,8 mm.
- **EE2** : « GO KART GO », F.SilkS, 1,5 / 0,2.
  - Courtyard J9 à 3,285 mm ; texte requis à 1,965 mm (boîte estimée) ; 48 V à 68,7 mm.
- **EE3** : 12 `gr_poly` B.SilkS, trait 0,15.
  - TP3.1 à 3,9 mm ; courtyard à 5,0 mm ; 48 V à 42,4 mm.
- Preuves avant/après de S3 (déjà contrôlées en V2) : DRC 12 = 12, netcompare 0 = 0. Le DRC final ne cite aucun objet des easter eggs.

### Critère 8 — statuts et mesures indépendantes
- `py scripts\003_verif1_mesures.py --pcb PROJET\N.kicad_pcb --avant GEN\… --pro … --sch … --json V9\mesures.json` : code 0. **`mesures.txt` identique à celui de V2 (0 ligne différente)**.
- **14 vias A02** : 14/14 retirés et recréés en 0,7/0,3 aux positions du plan. R06 : GEN 14 vias < 1,0 mm (min 0,6915) ; actuel **0** (min 1,0041).
- **Pistes** : 444, {0,381 : 10 ; 0,508 : 265 ; 1,27 : 169}, **0 < 0,381**.
  - Les 10 à 0,381 : les 8 uuid prévus (1127e678, 1d1edbb8, 54351211, 6944d93f, 80777541, c1a7a6c5, d958b674, dc4c3212) et les 2 VDD recréés par le plan (1b51e484, 57b65fb0).
  - D-003-04 : 6/6.
- **Quartz** : OSC1 6 et OSC2 4 segments ; 0 retiré, 0 ajouté, 0 géométrie changée, largeur seulement ; **0 TP sur OSC**.
- **7 TP conformes** au plan :
  - TP1 B (175,004 ; 85 ; 90°) ;
  - TP2 A (181,007 ; 90,2 ; 270°) ;
  - TP3 BUS_12V_F « 12V » (170,967 ; 97 ; 90°) ;
  - TP4 VDD (159 ; 88,3) ;
  - TP5 GND `_GND` (169 ; 76) ;
  - TP6 GND `_GND` (103 ; 130 ; 90°) ;
  - TP7 PCB_ADC « DAC » (144 ; 106).
  - Tous en pastille ronde 2,2, perçage 1,0.
- **Textes** :
  - A05 : 3 × 1,0 / 0,15 ; sérigraphie : h min 1,0, trait min 0,15 ;
  - A06 : DRC 0 `silk_overlap` ;
  - A10 : « 003_Contrôleur_Phares_Aileron_Urgence V1 » et « BACNAT - 16.12.2026 », 1 × F.Cu + 1 × F.SilkS chacun, écart 0,0, h 1,4 ; 0 « 03.12.2026 ».
- **U3** : PIC18F45K22-I/PT au schéma et au PCB. **4 vias 1,0/0,5 gardés** (21659f85, 2c6baaf3, af02c704, 82071a30) ; les 11 vias 1,0/0,5 sont identiques à GEN.
- `.kicad_dru` = `preparation\003_FINAL.kicad_dru` (SHA égal).
- **Classes** : Default 0,508 (via 0,7/0,3), GND 0,508, Alim_5V 0,508 ; Alim_1A et Charge_LED 1,0 inchangées ; 14 motifs.
- **CONTOUR** (`arrondis_coins.py` puis `003_arrondis_controle.py`, sortie identique à V2 ; pcbcheck) :
  - un seul contour fermé {line 4, arc 4} ;
  - 104,30 × 82,00 mm (= GEN) ;
  - trait **0,15** sur les 8 éléments (4 arc + 4 line, regex sur le fichier).
  - Arcs R 5 :
    - centrés sur M3x3 et M3x4 (écart 0) ;
    - en haut, centres (105 ; 75) et (199,3 ; 75) pour des trous en y 76 : dx 5, dy 6, rayon = min = 5, **écart 1,0 mm rapporté**.
  - Remplissage à **0,5005 mm** du bord dans les 4 coins.
  - Seuls objets à < 0,5 mm : 2 traits F.CrtYd de J4 (0,475), déjà dans GEN, hors arc.
- **Statuts** dans `correction.md` (tableau récapitulatif, l. 9–44) :
  - A01–A07, A10 (textes, fichiers, `.kicad_pro`), A11, C01, C02, C04 : CORRIGÉ ;
  - A10 (instances et `sheetfile`) : À FAIRE À LA MAIN ;
  - A08, A09 : À FAIRE ;
  - C03 : AU BANC ;
  - M9 : NON FAIT.
  - Chaque ligne a sa mesure avant → après.

### Critère 9 — rien de supprimé, rien d'interdit
- GEN du dossier de la carte : 354 fichiers (récursif, `-Force`), chemins convertis au nouveau nom. **354 présents** dans la nouvelle carte, 0 seulement dans l'archive, **0 absent**.
  - 348 identiques (SHA) ;
  - 6 modifiés, tous prévus : `.kicad_dru`, `.kicad_pcb`, `.kicad_pro`, `.kicad_sch` racine, `fp-lib-table`, `sym-lib-table`. Le `.kicad_prl` est identique.
- Sauvegarde générale (toutes cartes) : 0 fichier modifié après 17:01.
- Fichiers modifiés après 16.12 16:31 : **0** dans `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb`, `doc\Devis`, `doc\compte_google_commandes`.
- RJ12 inchangés :
  - J9/J11 : 1/6 BUS_12V, 2/5 GND, 3 A, 4 B ;
  - J1 : RESET, VDD, GND, DB0, DB1, NC.
- Quartz non re-routé. Aucun chemin d'arrêt d'urgence ajouté. B01–B05 non appliquées.

### Critère 10 — points laissés à la main
Sources : `MCP_CAPACITES_2026-12-16.md` (l. 28, 29, 34, 43, 56, 65, 66, 75), `A_FAIRE_A_LA_MAIN.md` § 3 (l. 41–54), `correction.md` § RENOMMAGE (l. 340 : `search_tools` « rename », « instance », « project », « sheet », « save »), et les 10 descriptions d'outils lues.

| Point | Verdict |
|---|---|
| 129 instances `(project …)` sur l'ancien nom | **Impossible.** `save_project` enregistre la carte (`path`, `force`, `overwrite`) ; `annotate_schematic` n'attribue que les références « ? » ; `edit_schematic_component` ne touche que valeur, empreinte, référence et propriétés ; `replace_instance_lib_ids` ne change que des lib_id ; `set_sheet_property` refuse les propriétés intégrées. La sonde MCP_CAPACITES l. 66 montre qu'une écriture MCP laisse les instances sur l'ancien nom et donne le nouveau nom au seul symbole ajouté, ce qui mélangerait deux noms. L'édition texte du `.kicad_sch` est interdite. |
| 39 `sheetfile` et 7 `sheetname` (TP1–TP7) du PCB | **Impossible.** `sync_schematic_to_board` (= F8) a été passé en dryRun puis en réel : « 0 footprints updated » (`correction.md` l. 342–344) ; ses options (`replaceFootprints`, `deleteUnusedFootprints`) ne visent pas ces champs. `edit_component` : seulement référence, valeur, empreinte. |
| `.kicad_prl` `meta.filename`, `.kicad_pro` `sheets[0][1]` et `specctra_dsn` | **Impossible**, et sans effet. Aucun outil n'écrit le `.kicad_prl`. L'exception (a) se limite au Board Setup par `pro_board_setup.py`. `specctra_dsn` désigne un `.dsn` obsolète. |
| Note « F1 : 150 mA » → 250 mA (texte 713392ea, relu inchangé ; « QUAND TU CONTINUE LIS LE IDEE.MD » présent) | **Impossible.** `add_schematic_text` ajoute seulement ; `list_schematic_texts` est en lecture ; aucun outil ne supprime ou ne modifie un `text` (MCP_CAPACITES l. 43). |
| 14 vias `(free yes)` sans goutte | **Impossible.** Il n'existe aucun outil « teardrop » (l. 65) ; `add_via` et `modify_trace` n'ont pas de paramètre « free ». L'exception (b), refaite en V9, donne toujours 0 goutte sur ces vias. |
| 9 `lib_symbol_mismatch`, C7, traits 0,10 des entretoises, M9 | Facultatifs ou bibliothèque partagée. Les essais de FINITION sur copie n'ont rien apporté ou ont dégradé le fichier ; il n'y a pas d'outil `fp_line` ni `title_block`. Justifié. |

## HYPOTHÈSES
- H1 : un enregistrement dans Eeschema réécrit les 129 instances, `sheets[0][1]` du `.kicad_pro` et `meta.filename` du `.kicad_prl` au nouveau nom, sans annotation. F8 dans Pcbnew ne change ensuite que les 39 `sheetfile` et les 7 `sheetname`. NON VÉRIFIÉ (kicad-cli n'écrit pas ces fichiers). La sync MCP ne trouve aucun autre changement.
- H2 : le symbole cité par `multiple_net_names` est choisi arbitrairement par KiCad parmi les `power:+5V` du même net. C'est déduit de 4 rapports différents sur un schéma au même SHA ; la cause interne est NON VÉRIFIÉE.
- H3 : les marges de EE2 et des textes requis (1,97 à 2,07 mm) sont des boîtes estimées (police non rendue), à ± 0,5 mm près. Le DRC ne signale rien.

## ÉCARTS
Aucun écart BLOQUANT ni MAJEUR. Trois points de rapport MINEURS, tous à la main et impossibles par le MCP ou les exceptions :

| ID | Gravité | Constat | Correction demandée | Faisable MCP/exception |
|---|---|---|---|---|
| V9-01 | MINEUR | Renommage inachevé dans les fichiers. 129 instances `(project "003_Contrôleur_Phares_Aileron")` (61 + 68) et 0 au nouveau nom ; 39 `sheetfile` et 7 `sheetname` (TP1–TP7) dans le PCB ; `.kicad_prl` `meta.filename` et `.kicad_pro` `sheets[0][1]` sur l'ancien nom. Sans effet mesuré : netcompare 0, DRC/ERC = V2. | Eeschema : ouvrir `N.kicad_pro`, ne pas annoter, Enregistrer. Puis Pcbnew : F8 et Enregistrer. Ensuite, refaire les contrôles de ce rapport. | non |
| V9-02 | MINEUR | Note du schéma « F1 : 150 mA » toujours fausse (texte 713392ea). | Dans la même session Eeschema que V9-01. | non |
| V9-03 | MINEUR | 14 vias A02 `(free yes)` sans bloc `teardrops` : 0 goutte, sans effet électrique. | Pcbnew, si voulu (positions dans `A_FAIRE_A_LA_MAIN.md` § 3), puis exception (b) et contrôles. | non |

## RECOMMANDATIONS
1. Faire V9-01 et V9-02 dans **une seule session KiCad** (Eeschema puis Pcbnew), KiCad fermé avant et après. Relancer ensuite :
   - `diff_sch.py`, attendu : 1 seul nom de projet, 60 + 68 instances au nouveau nom ;
   - netcompare 0 ;
   - `drc_copie.py` projet et JLC : 12 avertissements / 0 erreur / 0 cuivre-perçage ;
   - `pcbcheck_derog.py` code 0 ;
   - `pro_board_setup.py --essai` « Rien a changer » (KiCad peut réécrire le `.kicad_pro`) ;
   - 139 trous.
2. Fabrication (A08 BOM, A09 Gerber) à partir du SHA obtenu **après** l'étape 1. Si elle se fait avant, la faire depuis le PCB `B8BC585E…66EA`, et la refaire si le PCB change.
3. Gerber Edge.Cuts : vérifier les 4 arcs R 5 (bas concentriques, haut à 1,0 mm des trous) et le contour de 104,3 × 82,0 mm.

## Commandes exécutées (PowerShell 5.1, Python système)
- `Get-ChildItem -Recurse -Force -Filter *.lck` → 0 (21:31 et 21:35) ; `Get-FileHash` des 11 fichiers → 11/11 = `renommage\fin\sha256_fin.txt` (deux fois).
- `scripts\drc_copie.py … --sortie V9\drc_projet --nom projet` et `… --sortie V9\drc_jlc --nom jlc --dru scripts\audit_JLC.kicad_dru --sans-erc` → code 0, canari OUI.
- `scripts\netcompare.py` → 0 ; `kicad-cli sch export netlist --format kicadsexpr` (copie) → 73 composants, 0 « ? ».
- `scripts\diff_pcb.py` (GEN → PROJET ; PROJET → copie régénérée) ; `scripts\diff_sch.py` (racine ; Relais).
- `scripts\pcbcheck.py --card 003` ; `scripts\pcbcheck_derog.py` → code 0.
- `scripts\003_verif1_mesures.py` → code 0 ; `scripts\arrondis_coins.py` + `scripts\003_arrondis_controle.py` ; `scripts\004_fin_gouttes.py` ; `scripts\003_verif2_gouttes_piste.py`.
- `kicad-cli pcb drc --format json --severity-all --all-track-errors --schematic-parity --units mm` sur `V9\sans_refill\`, puis avec `--refill-zones --save-board` sur `V9\refill_save\` (copies seulement).
- `scripts\004_drc_compare.py` : V2 ↔ V9 (projet et JLC), projet ↔ sans refill, projet ↔ régénéré → 0/0/0.
- `scripts\004_verif3_blocs.py` ; `scripts\004_fin_pro_diff.py GEN → PROJET` ; `scripts\003_verif2_lit_pro.py` ; `scripts\pro_board_setup.py --essai` (copie).
- Comptes de noms (regex sur `.kicad_pro`, `.kicad_prl`, `.kicad_pcb`, les 2 `.kicad_sch`, `.kicad_dru`, tables) ; SHA ARCH → PROJET (Relais, tables, `lib_*`) ; présence GEN → nouvelle carte (354) ; dossiers hors périmètre modifiés après 16:31 → 0.
