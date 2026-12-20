# Audit de la carte 001_Controlleur_PWM — 2026-12-16 (phase AUDIT, lecture seule)

## 0. En-tête

| Élément | Valeur |
|---|---|
| Carte | 001_Controlleur_PWM (maître RS-485, réception RC 6 voies, alimentation 48 V → 12 V → 5 V) |
| Date | 2026-12-16 (audit commencé par un premier agent interrompu ; reprise et rédaction 15:30–16:00) |
| Modèle de l'agent | Claude Opus 5.5 (reprise) ; le premier agent a produit les fichiers de `audit_travail\` (10:52–11:28) |
| MCP KiCad | ABSENT : aucune correction appliquée ; ce document est un plan de corrections pour une session future |
| Dossier de travail | `COORD\001\audit_travail\` (fichiers de travail), `COORD\001\copie_2026-12-16\` (copie du projet, jamais modifiée) |

**Fichiers lus (chemin, taille en octets, date de modification)**

| Fichier | Taille | Date |
|---|---|---|
| `PACK\PROMPT_PRINCIPAL_v2_2026-12-15.md` | 30 254 | 16.12.2026 10:33 |
| `COORD\REGLES_UNIFIEES.md` / `ARCHITECTURE.md` / `CHOIX_MODELES.md` | 19 738 / 4 119 / 5 447 | 16.12.2026 10:31–10:50 |
| `CE\001…\Projet KICAD 10.0\001_Controlleur_PWM\001_Controlleur_PWM.kicad_sch` | 338 006 | 03.12.2026 11:44 |
| `…\001_Controlleur_PWM.kicad_pcb` (copie du 11.12, MD5 C007872A…) | 1 026 237 | 11.12.2026 15:17 |
| `…\001_Controlleur_PWM.kicad_pcb` **original, ré-enregistré aujourd'hui** (MD5 51BD6BD2…, copié dans `audit_travail\pcb_1347\`) | 1 026 097 | **16.12.2026 13:47** |
| `…\001_Controlleur_PWM.kicad_dru` / `.kicad_pro` | 1 623 / 19 742 | 02.12 / 11.12.2026 |
| `…\points_de_test.md` | 4 734 | 03.12.2026 |
| `CE\001…\idées\idees.docx` | 12 501 | 26.11.2026 |
| `CE\001…\Documents\Rapport_001_Controlleur_PWM.pdf` (texte extrait : `audit_travail\rapport_ancien_texte.txt`) | 1 903 980 | 03.12.2026 |
| `CE\001…\Documents\Liste_Composants.xlsx` | 14 953 | 03.12.2026 |
| `CE\001…\Documents\Gerber_Eurocircuits\_brut_kicad\*` (12 fichiers) + `LISEZ_MOI.txt` | 985 (LISEZ_MOI) | 10.12.2026 09:55 |
| `RACINE\bon_commande.xlsx` (lecture seule, openpyxl read_only) | 1 983 603 | 16.12.2026 13:45 |
| `RACINE\liste_composants_v2.xlsx` | 37 092 | 27.11.2026 |
| `RACINE\doc\datasheets\2340365.pdf` (Omron G6S), `tsr2_datasheet.pdf` (Traco TSR 2) | 1 906 832 / 826 142 | 27.11 / 02.12.2026 |
| `COORD\00{2,3,4}\base_2026-12-16\netlist.net` (cohérence RJ12 et fusibles des esclaves) | — | 16.12.2026 |
| Fichiers du premier agent : `audit_travail\*.json`, `drc\*`, `dru\*`, `images\*` (inventaire complet au §9) | — | 16.12.2026 10:52–11:28 |

**Commandes exécutées par la reprise** (Python système = `C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe`, kicad-cli 10.0.8 ; `--help` lu avant chaque commande kicad-cli : `pcb drc --help`, `sch export netlist --help`)

1. `python scripts\netcompare.py --pcb copie\001_Controlleur_PWM.kicad_pcb --sch copie\001_Controlleur_PWM.kicad_sch --kicad-cli kicad-cli.exe --json audit_travail\netcompare_reprise.json` → **0 différence** (69 composants, 69 empreintes, 226 pastilles, 71 nets).
2. `python scripts\netcompare.py --pcb audit_travail\pcb_1347\pcb_2026-12-16_1347.kicad_pcb --net base\netlist.net` → **0 différence**.
3. `python scripts\pcbcheck.py --pcb copie\…kicad_pcb --rules scripts\regles_unifiees.json --card 001 --json audit_travail\pcbcheck_reprise.json` → 436 violations, **JSON identique** à `base\pcbcheck.json`.
4. Script nouveau `scripts\001_diff_structure.py` (py_compile + pyflakes OK ; test de mutation : contre `_placement.kicad_pcb` il trouve 674 ajouts / 51 modifications) : copie 11.12 contre PCB du 16.12 13:47 → **0 ajout, 0 retrait, 0 modification hors remplissage de zones**.
5. `python scripts\001_diff_texte.py` (script du premier agent) : Gerber B_Cu du 10.12 contre export du PCB actuel → 26 lignes = déplacement de 5 segments `+48V_F` dans le fichier, dates.
6. `python scripts\001_drc_sous_copie.py A8_temoin_055 audit_travail\dru\A8_temoin_055.kicad_dru` (kicad-cli `pcb drc --format json|report --severity-all --all-track-errors --refill-zones --units mm --schematic-parity`, jamais `--save-board`, SHA-256 du PCB contrôlé avant/après) → 6 `hole_clearance`, minimum réel 0,5485 mm.
7. `python scripts\001_drc_resume.py` sur 13 rapports DRC (base et sous-copies) ; `python scripts\001_compte_sondes.py` sur les 3 sondes A3.
8. Script nouveau `scripts\001_trous_m3.py` (py_compile + pyflakes OK, exécuté) → R30.
9. Script nouveau `scripts\001_pdf_cherche.py` (Python de KiCad, pymupdf ; py_compile + pyflakes OK) + extraction de la page 2 de `2340365.pdf` et `tsr2_datasheet.pdf`.
10. `python scripts\001_zones_libres.py … etiquette F|B x y "texte" h` (script du premier agent) pour les étiquettes de TP6, TP7, TP8, R18, U1, « ICSP -> », « BUS RS-485 ».
11. `python scripts\001_lire_xlsx_docx.py` sur `Liste_Composants.xlsx`, `idees.docx`, `bon_commande.xlsx`, `liste_composants_v2.xlsx` (lecture seule).
12. Web : `ch.farnell.com/2763057` → **HTTP 403** ; `ch.farnell.com/search?st=2793057` → délai dépassé (60 s) ; page produit 2763057 → délai dépassé. **Arrêt après 3 essais** (consigne). 3 recherches web (indications secondaires, pas des preuves Farnell CH).

## 1. Verdict

**22 corrections : 1 BLOQUANT · 4 MAJEUR · 10 MINEUR · 7 INFO** (plus 2 fiches « décision à reconsidérer », toutes deux INFO).
**La carte ne peut pas être commandée en l'état** : les règles DRC du projet sont plus fines que les minimums JLC (BLOQUANT au niveau des règles, R §2), les points de test +12 V/+48 V et le nettoyage de la sérigraphie demandés le 11.12 ne sont pas faits (75 avertissements identiques au 10.12), et il n'existe aucun Gerber JLC. Le cuivre lui-même est fabricable : 0 violation de cuivre ou de perçage aux minimums JLC, 0 différence schéma ↔ PCB, 0 pastille non connectée.

## 2. FAITS vérifiés et mesures clés

### 2.1 État des fichiers

| Fait | Mesure | Source |
|---|---|---|
| PCB du 03.12 13:01 (source des Gerbers du 10.12) | MD5 7F4FAB42… | `audit_travail\pcb_anciens\pcb_2026-12-03_1301.kicad_pcb` = `pcb_2026-12-10_zip` |
| PCB du 11.12 15:17 (« modifié à cause du DRC ») | MD5 C007872A… ; diff texte = **5 segments `+48V_F` déplacés dans le fichier** (même uuid, mêmes coordonnées) ; aucune géométrie changée | `audit_travail\diff_pcb_0312_vs_courant.txt` |
| PCB original ré-enregistré **aujourd'hui 13:47** (KiCad ouvert, processus `kicad` PID 28784 depuis 14:21, pas de `.lck` à 15:34) | 0 objet ajouté/retiré/modifié ; seuls les remplissages de zones ont été recalculés ; netcompare 0 différence | `audit_travail\pcb_1347\diff_structure_1112_vs_1347.txt` |
| Schéma | inchangé depuis le 03.12 11:44 ; ERC : 0 erreur, 1 avertissement `lib_symbol_mismatch` (#FLG01 PWR_FLAG) | `base\erc.rpt` |
| Contour | rectangle 114–189 × 69–157 mm = 75 × 88 mm, fermé | pcbcheck |
| Empreintes | 69 (F 28, B 41 ; 42 CMS dont 41 au BOTTOM, 27 THT) ; 226 pastilles ; 1,045 empreinte/cm² | pcbcheck, `base\stats.json` |
| Pistes | 531 segments : 341 × 0,30 mm (877,4 mm), 133 × 0,50 (272,0 mm), 57 × 1,00 (212,0 mm) | pcbcheck, `largeurs.json` |
| Vias | 118 : 106 × 0,7/0,3 ; 10 × 0,8/0,4 ; 2 × 1,0/0,5 ; anneau min 0,20 ; tentés F et B (`tenting front/back yes`) | pcbcheck ; `.kicad_pcb` l. 39–42 |
| Trous | 191 = 118 vias + 63 PTH + 10 NPTH ; PTH.drl du 10.12 = 181 trous (118 + 63) ; NPTH.drl = 10 | pcbcheck ; `gerber_compare_1012_vs_A.json` |
| Isolations mesurées | piste–piste min 0,3485 mm ; 48 V min 0,70 mm (+48V ↔ C14.2 GND_BAT) ; Alim_1A min 0,583 ; trou–cuivre min **0,5485 mm** ; cuivre–bord min 1,5 mm | `stats.json`, `largeurs.json`, DRC témoin A8 |
| DRC règles du projet | **82** = 6 `courtyards_overlap` (erreur, J2–J8) + 51 `silk_overlap` + 24 `silk_over_copper` + 1 `lib_footprint_mismatch` (U4 logo) ; 0 non connecté ; 0 parité | `base\drc.json` |
| DRC minimums JLC | 103 = 82 + 18 `silk_over_copper` (à 0,15 mm) + 2 `text_height` + 1 `text_thickness` | `base\drc_JLC.json` |
| DRC règles unifiées | 302 = 103 + ≥ 199 `track_width` (plafond KiCad) | `base\drc_UNIFIE.json` |

### 2.2 Gerbers : PCB actuel contre Gerbers du 10.12 (§5 « PCB modifié après les Gerbers »)

Exports kicad-cli du PCB actuel rangés dans `audit_travail\gerbers_pcb_actuel_PAS_FABRICATION\` (**ce ne sont PAS des Gerbers de fabrication** : règles non corrigées, aucun réglage JLC) : `A_tel_quel` (zones telles qu'enregistrées) et `B_zones_reremplies`.

| Couche | A tel quel contre 10.12 | B zones re-remplies contre 10.12 |
|---|---|---|
| F_Cu | identique (hors dates) ; 683 objets, 10 régions | 683 objets identiques ; différence de remplissage 0,078 mm² sur 5 218 mm² |
| B_Cu | 771 objets / 16 régions identiques ; 26 lignes = ordre de 5 segments `+48V_F` | 771 objets identiques ; différence de remplissage 0,113 mm² sur 4 408 mm² |
| F/B_Mask, F/B_Paste, F/B_Silkscreen, Edge_Cuts, job | identiques hors dates | identiques |
| PTH.drl / NPTH.drl | identiques (181 / 10 trous) | (non exportés en B) |

**Conclusion (FAIT)** : entre les Gerbers du 10.12 et le PCB du 11.12 15:17 (et celui du 16.12 13:47), **rien n'a changé géométriquement**. Le « changement à cause du DRC » n'a modifié que l'ordre de 5 segments. De nouveaux Gerbers restent nécessaires, mais après les corrections de ce plan et au format JLC (A10). Source : `gerber_compare_1012_vs_A.json`, `gerber_compare_1012_vs_B.json`.

### 2.3 Sérigraphie (75 avertissements + 1 bibliothèque)

FAIT : multi-ensemble des 82 violations identique à `001_Controlleur_PWM_drc_violations.json` du 10.12 (0 seulement actuel, 0 seulement 10.12) → **Nathanaël n'a pas encore repris la sérigraphie** (`silk.json`, clé `comparaison_1012`).
Classement : 36 « G » (traits voisins des embases J2–J8, 6 par paire J2-J3 … J7-J8), 15 « T » chevauchement avec un texte, 22 « T » texte sur cuivre, 2 « P » trait d'empreinte sur pastille.

| Réf. | Texte (couche) | Cause | Geste (position avant → après, mm) |
|---|---|---|---|
| C1 | « C1 » B.SilkS | chevauche un trait de Y1 | (171,00 ; 104,83 ; 0°) → (171,20 ; 101,35 ; 0°) |
| C4 | « C4 » B.SilkS | trait Y1 + texte Y1 | (162,60 ; 104,68) → (159,75 ; 103,10) |
| Y1 | « Y1 » B.SilkS | texte C4 + pastille C4.2 | (164,00 ; 104,05) → (163,95 ; 107,55) |
| C5 | « C5 » B.SilkS 90° | sur pastille U2.8 | (143,78 ; 90,60) → (140,30 ; 90,45 ; 90°) |
| C7 | « C7 » B.SilkS | texte R16, trait R16, pastille R16.1 | (146,60 ; 109,12) → (146,55 ; 112,60) |
| C8 | « C8 » B.SilkS 90° | pastille R8.2 | (149,52 ; 87,20) → (149,40 ; 86,45 ; 90°) |
| C12 | « C12 » B.SilkS 90° | pastille Y1.2 | (154,28 ; 108,60) → (150,80 ; 108,75 ; 90°) |
| R3 | « R3 » B.SilkS 90° | pastille R5.1 | (178,25 ; 104,80) → (174,70 ; 103,55 ; 90°) |
| R4 | « R4 » B.SilkS 90° | pastille TP5.1 | (184,45 ; 104,80) → (184,75 ; 106,25 ; 90°) |
| R8 | « R8 » B.SilkS | trait U2 (et pastille U2.1 à 0,03 mm < 0,15 JLC) | (148,15 ; 90,25) → (145,20 ; 88,90 ; 0°) |
| R11 | « R11 » B.SilkS 90° | trait R10, pastilles R10.1/R10.2 | (137,05 ; 94,40 ; 90°) → (135,55 ; 91,80 ; 0°) |
| R12 | « R12 » B.SilkS 90° | trait R11, pastilles R11.1/R11.2 | (135,05 ; 94,40 ; 90°) → (134,35 ; 97,05 ; 0°) |
| R13 | « R13 » B.SilkS 90° | trait R12, pastilles R12.1/R12.2 | (133,05 ; 94,40) → (129,55 ; 94,55 ; 90°) |
| R14 | « R14 » B.SilkS 90° | pastilles U1.8/U1.9 | (132,05 ; 101,00) → (128,55 ; 101,15 ; 90°) |
| R16 | « R16 » B.SilkS | trait/texte C7, pastille C7.1 | (147,40 ; 109,65 ; 0°) → (144,70 ; 107,85 ; 90°) |
| R17 | « R17 » B.SilkS | trait R16, pastilles R16.1/R16.2 | (147,40 ; 107,45) → (150,35 ; 102,80 ; 0°) |
| R19 | « R19 » B.SilkS | trait R21, pastilles R21.1/R21.2 | (146,60 ; 84,25 ; 0°) → (143,90 ; 82,45 ; 90°) |
| U2 | « * » fp_text uuid 650e2abf… | doublon superposé + pastille R8.2 | (149,98 ; 89,22) → (146,75 ; 94,30 ; 90°) — ou supprimer l'un des deux « * » (doublon) |
| U2 | « * » fp_text uuid da4bfd37… | idem | (149,98 ; 89,22) → (147,10 ; 91,25 ; 90°) |
| J1 | « J1 » F.SilkS | cadre de sérigraphie 115,2–157,5 × 82,9–107,1 | (135,84 ; 82,93) → (135,10 ; 79,00 ; 0°) |
| J9 | « J9 » F.SilkS 90° | trait de F2 | (174,77 ; 97,84) → (178,70 ; 97,10 ; 90°) |
| C6 (trait) | ligne B.SilkS de C6 | sur pastille F1.1 [+12V] | trait d'empreinte : édition locale de l'empreinte (C04) ou rognage automatique JLC |
| U1 (trait) | ligne B.SilkS de U1 | sur pastille F1.2 [+12V_LOC] | idem (C04) |
| J2–J8 (36 G) | traits voisins à 0,12 mm | embases empilées au pas de 2,54 | règle J02 du `.kicad_dru` (A02) |

Les uuid de chaque texte sont dans `audit_travail\silk.json` (clé `textes_a_deplacer`). Positions « après » : calculées par `001_silk.py` (boîte du texte ≥ 0,25 mm des ouvertures de vernis, ≥ 0,20 mm des autres traits, hors courtyards) ; **à confirmer par le DRC après application** (HYPOTHÈSE de boîte de texte).

Aux minimums JLC (0,15 mm), 18 avertissements de plus : 12 traits des porte-fusibles F1/F2/F3 à 0,090–0,094 mm de leurs pastilles, 1 trait de D3 à 0,090 mm, et les références R8 (0,031 mm de U2.1), R16 (0,103 mm de C7.2), R18 (0,120 / 0,140 mm de R19), U1 (0,013 mm de F1.2).

### 2.4 Embases J2 à J8 (6 erreurs `courtyards_overlap`)

FAIT : J2…J8 = `PinSocket_1x03_P2.54mm_Vertical` à x = 126,64 et y = 102,62 / 100,08 / 97,54 / 95,00 / 92,46 / 89,92 / 87,38, soit **un pas de 2,54 mm exact** ; courtyard de 3,54 mm (local −1,77…+1,77) → **chevauchement 1,00 mm** pour chacune des 6 paires voisines. Ancien rapport p. 5 et `idees.docx` : « le récepteur viendrait directement sur le PCB via des barrettes » ; `LISEZ_MOI.txt` du 10.12 : « connecteurs empilés volontairement ». BOM : 7 × Farnell 3755799 « Support CI, 3 contacts, SIP femelle, 2,54 mm, D01 ».
Essai sur sous-copie (`dru\J2J8_essai.kicad_dru`) : règles `courtyard_clearance (min −1.1mm)` et `silk_clearance (min −1.0mm)` restreintes aux paires J2–J8 → **6 → 0 erreur et 51 → 15 `silk_overlap`**, rien d'autre ne change (`drc\J2J8_essai.json`).
HYPOTHÈSE (NON VÉRIFIÉ, fiche Harwin D01 non lue) : un corps de barrette femelle 1 rangée ≤ 2,54 mm de large permet la juxtaposition.
**Conclusion** : chevauchement voulu, sans risque de montage si le corps fait ≤ 2,54 mm ; à déclarer dans le `.kicad_dru` (A02) pour obtenir 0 erreur DRC.

### 2.5 Arbitrage A1 — largeurs (élargissement sur place)

Méthode : `001_largeurs.py` (géométrie exacte, isolations U01 0,30 / U10 0,40 / U11 0,60 / U13 0,24 / trou 0,30 / bord 0,5) + contre-essai DRC KiCad avec isolations augmentées du demi-élargissement (`dru\E_*.kicad_dru`).

| Élargissement | Segments OK sur place | Longueur | Bloqués | Contre-essai DRC |
|---|---|---|---|---|
| 0,30 → 0,381 | **341 / 341** | 877,4 mm | 0 | `E_030_vers_0381` : 0 violation nouvelle |
| 0,30 → 0,508 | **331 / 341** | 847,6 mm | 10 (il manque 0,004 à 0,056 mm) | `E_030_vers_0508` : 12 `clearance` |
| 0,50 → 0,508 | 133 / 133 | 272,0 mm | 0 | (écart 0,004 mm par côté) |
| 1,00 → 1,27 | **56 / 57** | 200,5 mm | 1 : `+48V` F.Cu cff5e279 (132,6 ; 127,6)–(132,6 ; 139,1), il manque 0,035 mm contre C14.2 GND_BAT | `E_100_vers_127` : 1 `clearance` |
| Scénario complet 0,381 / 0,508 / 1,27 | 530 / 531 | — | 1 (le +48V ci-dessus) | — |

Les 10 segments 0,30 bloqués à 0,508 : 201a4e4f GND (159,2 ; 102,8)–(160,7 ; 104,3) ; e51783ac, 573c28ab, 5d6287f6 RS485_A ; b482fd5c, d1c7547f RESET ; 23e38237, d4964c4f Net-(J3-Pin_1) ; b18f7ce4 AUX3 ; 5cf3e57d TX1 (obstacles : vias voisins, détail dans `largeurs.json`, clé `scenario_complet`).

Courant (légende : I = courant, R = résistance, ρ = 0,01724 Ω·mm²/m, L = longueur, w = largeur, t = 0,035 mm) :
1. I_admissible(0,30 mm, ΔT 10 °C) ≈ 1,0 A (IPC-2221 par sources secondaires, REGLES §4).
2. R = ρ · L / (w · t).

| Famille de segments 0,30 mm | Nombre | Longueur | Courant estimé | Taux de charge | Source |
|---|---|---|---|---|---|
| VDD | 23 | 51,0 mm | max **162,4 mA** (9 segments entre U6 et le reste de la carte ; 12 segments maillés ou à 0–2,2 mA) | 16 % de 1,0 A | `courants.json` ; charges : PIC 4,5 mA, MAX485 60 mA (majorant émission), récepteur 100 mA (HYPOTHÈSE de l'ancien rapport), polarisation RS-485 6,0 mA, LED 6,4 mA |
| GND | 8 | 13,3 mm | chacun dessert une pastille (C3.2, C4.2, U3.6, U3.29) : ≤ 2,25 mA (Vss du PIC) | < 1 % | `courants.json`, clé `gnd_030` (plans GND sur les 2 faces) |
| Net-(J3…J8-Pin_1) | 71 | 201,7 mm | entrée signal du récepteur → pull-down R9–R14 10 kΩ + entrée 74HCT541 : I = 5 V / 10 kΩ = **0,5 mA** max (0,33 mA à 3,3 V) | 0,05 % | netlist (J3.1–R9.1–U1.2, etc.) ; ancien rapport p. 5 |

Chute de tension sur le chemin VDD à 0,30 mm parcouru par 162 mA (≈ 33,5 mm) : R = 0,01724 × 0,0335 / (0,30 × 0,035) = 0,055 Ω → **8,9 mV** (0,18 % de 5 V).
**Conclusion** : aucun élargissement n'est nécessaire au plan thermique ou électrique ; l'élargissement est une question d'uniformité (règle école 20 mil). Il est faisable sur place à 0,381 mm pour 100 % des 0,30 et à 0,508 mm pour 97 % (331/341).

### 2.6 Hypothèse A3 (`intersectsCourtyard` et face B sous U3)

Sondes DRC (`dru\A3_sonde*.kicad_dru`, assertions qui listent les objets retenus) :

| Condition KiCad 10.0.8 | Objets retenus | Source |
|---|---|---|
| `A.intersectsCourtyard('U3')` | 44 pastilles (toutes de U3) + **34 pistes B.Cu + 3 pistes F.Cu** (STR 0,71 mm à (153,2 ; 99,8), VDD 15,13 mm à (160,6 ; 83,1), RS485_A 17,6 mm à (152,5 ; 94,3)) + **1 via** (STR, (153,2 ; 99,8)) | `drc\A3_sonde.json` |
| `A.memberOfFootprint('U3')` | 44 pastilles exactement | `drc\A3_sonde_membre.json` |
| `A.intersectsFrontCourtyard('U3')` (U3 est sur B.Cu) | 37 pistes (34 B.Cu + 3 F.Cu) | `drc\A3_sonde_membre.json` |
| `A.intersectsBackCourtyard('U3')` | **0 objet** | `drc\A3_sonde_arriere.json` |

**Conclusion : hypothèse A3 confirmée** — `intersectsCourtyard` ne filtre pas la face : 3 pistes F.Cu et 1 via au-dessus de U3 recevraient l'isolation réduite 0,25 mm de U12. Le `.kicad_dru` actuel du projet n'est pas touché en pratique (sa condition exige `A.Type == 'Pad'` et seules les 44 pastilles de U3 sont retenues). Correction : U12 avec `A.Layer == 'B.Cu'`, U13 avec `memberOfFootprint('U3')` (essayé : `drc\001_PROPOSE.json`, aucune violation de cuivre). Les variantes `Front/BackCourtyard` donnent un résultat inattendu pour une empreinte retournée (documentation KiCad sur ce point : NON VÉRIFIÉ) : ne pas les utiliser.

### 2.7 Arbitrage A8 (trou–cuivre 0,35 mm)

| Règle trou–cuivre | Violations | Source |
|---|---|---|
| 0,35 mm (sous-copie) | **0** | `drc\A8_trou_035.json` (82 = mêmes violations que la base) |
| 0,55 mm (témoin, prouve que la règle est évaluée) | 6, minimum réel **0,5485 mm** (vias 0,7/0,3 contre pistes 0,30 : AUX3/RS485_A, TX1/AUX3, J3/J8, RESET/RS485_A) | `drc\A8_temoin_055.json` |

Après un élargissement 0,30 → 0,508 le minimum deviendrait 0,5485 − 0,104 = 0,4445 mm ≥ 0,35 (calcul). **Le 001 permet R11 = 0,35 mm.**

### 2.8 Vias près des pastilles (R06, arbitrage A7)

21 vias (25 paires), minimum 0,758 mm (via DIR 20447bfb à (152,6 ; 87,5) contre C8.2 GND). Recherche du plus petit déplacement respectant 1,0 mm, isolations, segments re-tendus, trou–trou 0,5 (`vias_R06.json`, validé contre pcbcheck : 25/25 paires, écart 0,000 mm).

| uuid (8) | Via (mm) | Net | Pastille la plus proche | Centre–bord | Déplacement | Nouvelle position |
|---|---|---|---|---|---|---|
| 20447bfb | (152,60 ; 87,50) | DIR | C8.2 GND | 0,758 | 0,25 | (152,805 ; 87,357) |
| 0c4274bd | (160,40 ; 84,80) | AUX4 | C3.1 VDD | 0,766 | 0,25 | (160,635 ; 84,886) |
| 2bd598ce | (146,60 ; 109,50) | GND | R16.1 / C7.1 | 0,800 | 1,70 | (144,958 ; 109,060) |
| **4b56235b** | (147,20 ; 98,50) | AUX3 | R7.2 RX1 | 0,800 | **aucune position** (rayon 2,5 mm) | re-routage (C02) |
| 47ae4d47 | (144,20 ; 80,10) | RS485_B | R18.1 | 0,801 | 0,20 | (144,001 ; 80,117) |
| 064368ff | (129,40 ; 111,10) | GND | R9.1 | 0,811 | 0,20 | (129,315 ; 111,281) |
| 5b88b4a0 | (147,90 ; 109,50) | VDD 0,8/0,4 | R16.2 STR | 0,811 | 0,25 | (147,708 ; 109,661) |
| c1b2e9f4 | (144,30 ; 108,50) | GND | U1.18 | 0,815 | 0,20 | (144,493 ; 108,552) |
| f12687a6 | (149,00 ; 89,80) | GND | U2.1 RX1 | 0,828 | 0,30 | (148,740 ; 89,650) |
| e4fb2a72 | (143,40 ; 89,80) | GND | U2.8 VDD | 0,841 | 0,20 | (143,247 ; 89,671) |
| 29d496bf | (152,70 ; 91,60) | AUX3 | U3.42 / U3.41 | 0,850 | 0,20 | (152,547 ; 91,729) |
| **1f54d28a** | (152,70 ; 95,90) | STR | U3.37 / C9.2 | 0,850 | **aucune position** | re-routage (C02) |
| de5a8ebd | (131,50 ; 106,10) | GND | U1.4 | 0,858 | 0,15 | (131,351 ; 106,113) |
| f3cf9e6f | (145,30 ; 87,00) | RS485_B | R21.1 | 0,900 | 0,10 | (145,300 ; 87,100) |
| c50895c5 | (146,60 ; 95,90) | RX1 | R7.1 VDD | 0,901 | 0,10 | (146,677 ; 95,836) |
| 3320e0e7 | (175,00 ; 103,30) | GND | R3.2 VDD | 0,910 | 0,10 | (174,903 ; 103,326) |
| 7051e488 | (153,30 ; 106,35) | GND | Y1.2 OSC2 | 0,936 | 0,10 | (153,209 ; 106,392) |
| 24ed22fb | (184,00 ; 105,40) | GND | TP5.1 RS485_B | 0,970 | 0,05 | (184,013 ; 105,448) |
| 8249f9b9 | (167,10 ; 99,10) | VDD 0,8/0,4 | F2.2 VBUS | 0,971 | 0,05 | (167,051 ; 99,109) |
| ea29e43d | (152,90 ; 86,10) | GND | C8.1 AUX4 | 0,975 | 0,05 | (152,950 ; 86,100) |
| 94277965 | (145,60 ; 109,60) | GND | R16.1 | 0,985 | 0,05 | (145,638 ; 109,632) |

Coût : **19 vias** déplaçables de 0,05 à 1,70 mm (médiane 0,20 mm), chacun avec 1 ou 2 segments re-tendus ; **2 vias** (AUX3 4b56235b, STR 1f54d28a) demandent un re-routage local. Risque actuel : aucun (cuivre–cuivre min 0,408 mm ≥ 0,30 ; JLC 0,20).

### 2.9 Points de test +12 V et +48 V (R22, R28)

Recherche de zones libres mesurées (`001_tp_zones.py` : pastille Ø 2,2 / trou 1,0 ; isolation 0,60 pour Alim_48V, 0,40 pour Alim_1A sur les 2 couches ; cuivre nu d'un autre net ≥ 2,5 mm ; courtyard Ø 3,2 hors des autres ; trou–trou 0,5 ; raccord ≤ 6 mm). Étiquettes : `001_zones_libres.py etiquette` (cuivre ≥ 0,70 mm du 48 V, ≥ 0,50 de Alim_1A, ≥ 0,40 du reste ; sérigraphie ≥ 0,25 du vernis).

| TP | Net (R28) | Centre (mm) | Raccord | Cuivre nu autre net | Cuivre autre net | Courtyard | TP GND le plus proche | Étiquette `${VALUE}` (F.Cu + F.SilkS, h 1,4, trait 0,381) |
|---|---|---|---|---|---|---|---|---|
| TP6 | **+48V** (après F3 et D2 : C14.1, D2.2, D3.1, U5.1) | **(132,60 ; 130,00)** | 0 mm : sur la piste F.Cu 1,00 mm cff5e279 | 4,63 mm (C14.2 GND_BAT) ≥ 2,5 ✓ | 2,09 mm (via GND tenté) ≥ 0,6 ✓ | 0,90 mm (C14) | TP2 à 38,8 mm ✓ | centre (131,15 ; 125,20), 0° ; boîte 128,44–133,86 × 124,06–126,34 ; 0,76 mm du +48V ≥ 0,6 ✓ ; vernis 5,26 mm |
| TP7 | **+12V** (sortie U5.4 avant F1/F2) | **(177,50 ; 119,25)** | 3,10 mm sur B.Cu vers (174,40 ; 119,25), piste +12V B.Cu 1,00 mm (174,4 ; 116,7)–(174,4 ; 133,0) | 5,07 mm (D1.2) | 3,05 mm (via GND) | 0,88 mm (U5) | TP1 à 12,4 mm | centre (178,45 ; 115,90), 0° ; cuivre 0,99 mm (F2.1) ; sérigraphie 1,58 mm |
| TP8 (B01) | VBUS (après F2) | (172,50 ; 90,00) | 2,32 mm sur F.Cu vers (174,80 ; 90,30), piste VBUS 1,00 mm | 2,70 mm (J9.5 GND) | 2,05 mm (piste RESET B.Cu) | 1,10 mm (J9) | TP1 à 20,7 mm | centre (169,75 ; 86,45), 90° ; cuivre 1,23 mm |

Fichiers : `tp_zones_p48V_final.json` (1 seul candidat sur la carte), `tp_zones_p12V_fen.json` (20 candidats), `tp_zones_VBUS_fen.json`. Empreinte : `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` (lue : pastille ronde 2,2, trou 1,0, anneau 0,6, `${VALUE}` F.Cu + F.SilkS 1,4/0,381 à +3,9 mm, courtyard Ø 3,2). Les zones GND reculeront au re-remplissage (0,6 mm autour de TP6) : à confirmer par DRC.

### 2.10 Autres mesures

- R30 trous M3 (`001_trous_m3.py`) : les 6 NPTH 3,2 mm (M3x1…M3x6 à (119|184 ; 75|114|152)) ont **3,50 mm de rayon sans cuivre** sur les 2 faces (zone GND la plus proche) → Ø 7,0 mm libre pour une tête M3 (Ø 5,5 DIN 912 / 5,7 ISO 7380 : valeurs NON VÉRIFIÉ ici).
- R29 masque : TQFP-44 pas 0,8, pastilles 0,55, `pad_to_mask_clearance 0` → pont de vernis 0,25 mm ≥ 0,10 (calcul ; JLC [CAP]).
- Textes requis : `001_Contrôleur_PWM V1` et `BACNAT - 27.11.2026` en F.Cu (1,4 mm, trait 0,381 / 0,35) et F.SilkS (1,4 / 0,381), écart 0 mm (pcbcheck) → gardés (§5).
- Sérigraphie de puissance « 0V » et « +48V » à J10 : 1,2 mm / 0,18 ✓.
- Brochages : J9 bus 1 VBUS, 2 GND, 3 RS485_A, 4 RS485_B, 5 GND, 6 VBUS ; J1 ICSP 1 RESET, 2 VDD, 3 GND, 4 DB0, 5 DB1, 6 NC (pcbcheck). Esclaves 002/003/004 (netlists du 16.12) : J9 et J11 broches 1+6 = BUS_12V, 3 = A, 4 = B → **même brochage sur les 4 cartes** (R24 ✓).
- Terminaison : R5 120 Ω entre RS485_A (R5.2) et RS485_B (R5.1), permanente ; R3 390 Ω vers VDD sur A, R4 390 Ω vers GND sur B ; A − B au repos = 5 × 120 / 900 = 0,667 V (ancien rapport p. 7) (R23 ✓).

## 3. Écarts aux règles unifiées R01 à R30

| Règle | Mesure 001 | Écart | Gravité |
|---|---|---|---|
| R01 signal ≥ 0,508 | 341 seg. 0,30 ; 133 seg. 0,50 (tolérance A5 acceptée) | 341 segments | MINEUR (A1 : dérogation proposée, Q1) |
| R02 min absolu 0,381 (seulement au pied du TQFP) | 341 seg. < 0,381, dont 37 au pied (pcbcheck A2) | 341 | MINEUR (A1) |
| R03 puissance ≥ 1,27 | 57 seg. à 1,00 (+48V 12, +48V_F 5, +48V_IN 4, GND_BAT 11, +12V 9, +12V_LOC 6, VBUS 10) ; 1,00 mm = 2,4 A ≥ F3 T3,15 A ? → voir note | 57 | MINEUR (A1/A4) |
| R04 classe Default ≥ 0,508 + règle 0,381 | Default 0,30 ; `min_track_width` 0,2 ; aucune règle `track_width` dans le `.kicad_dru` | oui | MINEUR (A01/C01) |
| R05 vias 0,7/0,3 ; 0,8/0,4 VDD ; 1,0/0,5 ≥ 12 V | 106 / 10 / 2 | aucun | — |
| R06 centre via ≥ 1,0 mm d'une pastille d'un autre net | 21 vias, min 0,758 | 21 | MINEUR (A06, C02) |
| R07 isolation 0,30 | min 0,3485 | aucun | — |
| R08 TQFP 0,24 / 0,25 | pastilles U3 0,25 ; pistes min 0,50 (U12) | aucun ; condition à corriger (A3) | — (A01) |
| R09 48 V ≥ 0,60 | min 0,70 | aucun | — |
| R10 Alim_1A ≥ 0,40 | min 0,583 | aucun | — |
| R11 trou–cuivre ≥ 0,30 (0,35 si A8) | min 0,5485 ; 0 violation à 0,35 | aucun ; règle du projet 0,25 < JLC 0,28 | BLOQUANT au niveau de la règle (A01) |
| R12 trou–trou ≥ 0,50 | 0 violation ; règle du projet 0,25 < JLC 0,45 | règle | BLOQUANT règle (A01) |
| R13 cuivre–bord ≥ 0,50 | min 1,5 | aucun | — |
| R14 anneau via ≥ 0,20 | 0,20 | aucun | — |
| R15 anneau PTH ≥ 0,25 | 0,25 (U6.1) | aucun | — |
| R16 perçage ≥ 0,5 | PTH min 0,76 ; NPTH 3,2/3,25 | aucun | — |
| R17 texte sérigraphie h ≥ 1,0, trait ≥ 0,15 | « ICSP -> » et « BUS RS-485 » h 0,8 ; valeur J2 « BATT/PROG » trait 0,125 | 3 | MINEUR (A08, C03) |
| R18 trait sérigraphie ≥ 0,15 | 490 / 507 traits < 0,15 (empreintes de bibliothèque 0,12) | 490 | MINEUR (C05, A10 option JLC) |
| R19 sérigraphie ≥ 0,15 des pastilles, 0 texte sur pastille | 24 à 0 mm (22 textes, 2 traits) + 18 sous 0,15 ; 51 chevauchements | 93 | MAJEUR pour les textes (demande du 11.12, A07) ; MINEUR pour les traits (C04) |
| R20 textes nom + BACNAT cuivre + sérigraphie | ✓ écart 0 mm | aucun (gardés) | — |
| R21 texte cuivre ≥ 1,5 / 0,30 (conseillé) | 7 textes cuivre à 1,4 mm (2 textes requis + 5 étiquettes TP) | INFO (A6 : existants gardés) | INFO |
| R22 points de test jeu minimal + 001 +12 V / +48 V | GND ×2, VDD, A, B présents ; **+12 V (12 V bus) et +48 V absents** | 2 | MAJEUR (A04, A05) |
| R23 terminaison maître R5 120 Ω permanente | ✓ | aucun | — |
| R24 brochage RJ12 | ✓ identique aux 3 esclaves | aucun | — |
| R25 001 double face | F 28 / B 41 ✓ | aucun | — |
| R26 contour fermé | rectangle 75 × 88 ✓ | aucun | — |
| R27 2 couches 1,6 mm | ✓ | aucun | — |
| R28 TP 48 V après fusible, ≥ 2,5 mm de cuivre nu | à poser : TP6 4,63 mm ✓ | — | (A04) |
| R29 pont de masque ≥ 0,10 | 0,25 mm au TQFP | aucun | — |
| R30 zone libre tête M3 | Ø 7,0 mm libre ×6 | aucun | — |

Note R03 : F3 (T3,15 A) protège +48V_IN/+48V_F ; une piste 1,00 mm tient ≈ 2,4 A à ΔT 10 °C et 1,27 mm ≈ 2,8 A (REGLES §4). Le courant réel batterie à 60 W / 39 V / 0,9 (HYPOTHÈSE de rendement) = 1,7 A ≤ 2,4 A ; la règle 1,27 reste une règle d'uniformité (A4).

## 4. Points du §5 de la consigne

| Point (§5) | État mesuré le 16.12 | Action |
|---|---|---|
| Toutes : règles unifiées | `.kicad_dru` Eurocircuits du 02.12 ; règles plus fines que JLC (trou–cuivre 0,25, trou–trou 0,25, texte 0,8/0,08, sérigraphie 0) | A01 (`.kicad_dru` proposé, testé), C01 (`.kicad_pro`) |
| Toutes : architecture, Gerber JLC, implantation, BOM, rapport | `idees.docx` (pas `.md`) ; BOM dans `Documents\` ; aucun `Gerber_JLC`, aucun `Implantation` | A09, A10, B04 |
| Toutes : easter eggs (≤ 3) | aucun | A11 (3 propositions, §8) |
| Toutes : panneau JLC | hors audit de carte | — (étape 5 bis) |
| Toutes : vias 0,7/0,3 | ✓ 106 ; vias d'alim 0,8/0,4 (VDD, 10) et 1,0/0,5 (2) gardés | aucune |
| 001 : TP +12 V et +48 V | absents (TP6/TP7 retirés pendant le routage du 02.12, `points_de_test.md`) | A04 (TP6 +48V), A05 (TP7 +12V), B01 (TP8 VBUS) |
| 001 : PCB modifié après les Gerbers du 10.12 | aucune géométrie changée (§2.2) ; PCB ré-enregistré le 16.12 à 13:47 sans changement de structure | DRC complet après corrections puis Gerbers JLC (A10) |
| 001 : nettoyer la sérigraphie (76) | 75 + 1 identiques au 10.12 → **pas fait** | A07, A08, A02, C03, C04, C06 |
| 001 : BOM D3 = 2763057, F3 stock école | xlsx : D3 = **2793057** (faux) ; schéma : champ Farnell D3 = 2763057 ✓ ; `bon_commande.xlsx` l. 14 : 2763057 SMDJ58A × 5 ✓ ; F3 « STOCK » ✓ (schéma : champ Farnell 1360855) | A09 |
| 001 : textes BACNAT / nom gardés | présents, conformes R20 | aucune |
| 001 : fusibles et schéma de puissance inchangés | F1 T1,25 A, F2 T1,6 A, F3 T3,15 A, D2, D3, C14, U5 : rien proposé | aucune (§6.3 en INFO seulement) |

## 5. Décisions à reconsidérer (§6)

### 5.1 (§6.3) F2 T1,6 A sur le 12 V du bus contre « 5 esclaves à 500 mA max »

**FAITS** :
- F2 T1,6 A entre +12V et VBUS ; VBUS = J9.1 + J9.6 (2 contacts) et retour GND = J9.2 + J9.5 (netlist ; ancien rapport p. 4 : « 2 contacts RJ12 de 1 A chacun = 2 A », source du 1 A non citée).
- Esclaves (netlists 002/003/004 du 16.12) : F2 **500 mA** sur BUS_12V à l'entrée de chaque carte, TSR 2-2450 vers 5 V, relais G6S-2F 5 VDC : 3 sur le 002, 5 sur le 003, 0 sur le 004.
- G6S-2F 5 VDC : courant nominal **28,1 mA**, bobine 178 Ω, ≈ 140 mW (Omron, `2340365.pdf` p. 2).
- TSR 2 : courant d'entrée à vide 1 mA typ. (`tsr2_datasheet.pdf` p. 2) ; rendement 94 % (ancien rapport) ; 90 % retenu par prudence (HYPOTHÈSE).
- Contact Amphenol 54601 : fiche du fabricant **NON VÉRIFIÉ** (2 PDF Farnell hors délai, RS en 403). Indications secondaires (résultats de recherche, pas des preuves) : 2 A pour la série 54601 (fiche RS), 3 A pour la famille de prises modulaires FCI (Mouser) ; la 54601-906WPLF est listée « obsolète » (DigiKey, Farnell).

**Calcul** (légende : I5 = courant côté 5 V, I12 = courant côté 12 V, η = rendement) :
1. I12 = I5 · 5 / (η · 12) + 1 mA.

| Esclave | I5 (majorant) | I12 |
|---|---|---|
| 002 | PIC 4,5 + MAX485 60 + 3 × 28,1 + LED/tirages 10 (HYPOTHÈSE) = 158,8 mA | 74,5 mA |
| 003 | 4,5 + 60 + 5 × 28,1 + 10 = 215,0 mA | 100,5 mA |
| 004 | 4,5 + 60 + 10 + entrées optocoupleur du CL86T 3 × 16 (HYPOTHÈSE, NON VÉRIFIÉ) = 122,5 mA | 57,7 mA |
| **Total des 3 esclaves** | | **≈ 233 mA = 14,6 % de F2** |
| + 2 futurs modules comme le 003 | | ≈ 434 mA = 27 % |
| 5 esclaves au calibre de leur fusible (5 × 500 mA) | | 2 500 mA = 156 % de F2 (c'est une somme de calibres, pas une consommation) |

- Par contact (2 en parallèle, partage égal = HYPOTHÈSE) : réel 0,117 A ; à 1,6 A : 0,80 A (80 % de 1 A, 40 % de 2 A). Une cartouche temporisée tient environ 1,5 × In pendant ≥ 1 h selon CEI 60127 (NON VÉRIFIÉ, norme non lue) → 2,4 A → 1,2 A par contact dans un défaut lent.
- Câble plat 6 conducteurs, 28 AWG (HYPOTHÈSE ; 26 AWG fréquent) : 0,081 mm² → 0,01724 / 0,081 = 0,213 Ω/m par conducteur ; 2 en parallèle par polarité → boucle 0,213 Ω/m. Chute sur 2 m : 0,10 V à 233 mA, 0,68 V à 1,6 A ; TSR 2 accepte ≥ 6,5 V (ancien rapport) → marge > 4,8 V. Échauffement : 0,8² × 0,213 = 0,14 W/m par conducteur.
- Sélectivité : un court-circuit sur un esclave fait fondre son F2 500 mA avant F2 1,6 A du maître (rapport des calibres 3,2 ; I²t NON VÉRIFIÉ).

**Conclusion** : la consommation réelle prévue (≈ 0,23 A) est 7 fois sous F2 ; contacts et câble ne limitent pas. **Classement : INFO « décision à reconsidérer »** (aucune modification). À mesurer au banc : courant dans F2 (retirer F2, ampèremètre entre ses clips, `points_de_test.md`).

### 5.2 (§6.4) Câbles RJ12 « droits 1↔1 faits à la main »

**FAIT** : brochage du bus identique et symétrique sur les 4 cartes (1 et 6 = 12 V, 2 et 5 = GND, 3 = A, 4 = B). Un câble plat serti avec les deux fiches posées de la même façon sur le ruban relie 1↔6, 2↔5, 3↔4 : 12 V et GND restent justes (aucun dégât), **A et B sont permutés**. Le 001 n'a qu'une prise bus (J9) ; chaque esclave reçoit sur J9 et repart sur J11 (mêmes nets A/B) : un module voit A/B justes si le **nombre de câbles croisés** entre lui et le 001 est **pair**.
**Calcul** : avec A/B permutés, A − B au repos = −0,667 V (001 seul terminé, JP2 des esclaves ouverts) au lieu de +0,667 V → le récepteur lit des bits inversés → 100 % des trames perdues pour ce module et tous ceux qui suivent (si le nombre de câbles croisés est impair).

**Schéma de sertissage (câble droit 1↔1)**

```
 Fiche A (contacts vers toi, clip dessous)      Fiche B (même orientation, posée à côté)
  broche : 1   2   3   4   5   6                 broche : 1   2   3   4   5   6
  signal :12V GND  A   B  GND 12V                signal :12V GND  A   B  GND 12V
  fil    : c1  c2  c3  c4  c5  c6                fil    : c1  c2  c3  c4  c5  c6   <- MÊME ordre de couleurs
                                                  (sur un ruban plat : la fiche B est sertie
                                                   clip sur l'AUTRE face du ruban)

 Câble croisé (à ne pas utiliser) :              fil    : c6  c5  c4  c3  c2  c1   <- ordre inversé
```

| Broche fiche A | Signal | Broche fiche B (droit) | Broche fiche B si croisé |
|---|---|---|---|
| 1 | 12 V | 1 | 6 (12 V : sans danger) |
| 2 | GND | 2 | 5 (GND : sans danger) |
| 3 | A | 3 | **4 (B : bus muet)** |
| 4 | B | 4 | **3 (A : bus muet)** |
| 5 | GND | 5 | 2 |
| 6 | 12 V | 6 | 1 |

**Procédure de test de continuité** (à reprendre dans le rapport) :
1. Contrôle visuel : les deux fiches côte à côte, clips du même côté, contacts vers soi : l'ordre des couleurs doit être **identique** de gauche à droite.
2. Multimètre en bip, câble débranché : pour k = 1 à 6, fiche A broche k ↔ fiche B broche k : bip (< 1 Ω) ; fiche A broche 3 ↔ fiche B broche 4 et A4 ↔ B3 : **pas de bip**. 8 mesures, résultats notés sur une étiquette du câble (« testé droit, date »).
3. Contrôle sur carte, hors tension : 001 relié à un esclave ; ohmmètre entre TP4 (A) du 001 et le net A de l'esclave (R5.2 sur 002/003/004) : < 1 Ω ; entre TP4 et le net B de l'esclave (JP2.2 sur 002/003, R5.1 sur 004) : circuit ouvert.
4. Contrôle sous tension (le plus sûr) : chaîne branchée, tous les JP2 ouverts, aucune trame : sur chaque esclave, V(A) − V(B) ≈ **+0,67 V** (signe positif) ; si la mesure est ≈ −0,67 V, un nombre impair de câbles croisés précède ce module.

**Conclusion** : risque fonctionnel (bus muet), sans dégât matériel, détecté à 100 % par le test 4. **Classement : INFO « décision à reconsidérer »**, avec la procédure obligatoire avant le premier essai du kart (lien avec §6.1 : le comportement du 003 sans communication dépend de son watchdog).

## 6. BOM et Farnell

Accès ch.farnell.com : essai 1 `https://ch.farnell.com/2763057` → **HTTP 403** ; essai 2 recherche 2793057 → délai 60 s dépassé ; essai 3 page produit 2763057 → délai dépassé. **Arrêt (consigne) : tous les codes sont « NON VÉRIFIÉ (accès refusé, HTTP 403 / délai) »** sur ch.farnell.com. Les « indices » ci-dessous ne sont pas des preuves de stock Suisse.

| Réf. | Qté | Valeur | Empreinte | Fabricant / réf. fabricant | Code Farnell | Preuve | Statut |
|---|---|---|---|---|---|---|---|
| U2 | 1 | MAX485EESA | 21-0041B_8_MXM (SOIC-8) | Analog Devices (Maxim) MAX485EESA+ | 2518832 | xlsx + bon_commande l. 6 « MAX485EESA+ » | NON VÉRIFIÉ (403) |
| U1 | 1 | 74HCT541 | SOIC-20W | 74HCT541D (fabricant NON VÉRIFIÉ) | 1085319 | xlsx + bon_commande l. 7 | NON VÉRIFIÉ (403) |
| J2–J8 | 7 | barrette 1×3 | PinSocket_1x03_P2.54mm_Vertical | « D01 » (Harwin ? NON VÉRIFIÉ) | 3755799 | xlsx l. 5 seulement | NON VÉRIFIÉ (403) |
| U6 | 1 | TSR 2-2450 | TRACO_TSR-2_THT | Traco TSR 2-2450 | 2848984 | xlsx, bon_commande l. 11, champ schéma | NON VÉRIFIÉ (403) |
| U5 | 1 | TEN 60-4812WIN | TEN_60WIN_TRP | Traco TEN 60-4812WIN | 2451641 | xlsx, bon_commande l. 12 | NON VÉRIFIÉ (403) |
| D2 | 1 | STPS5H100B | TO-252-2 | STMicroelectronics STPS5H100B | 3129905 | xlsx, bon_commande l. 13, champ schéma | NON VÉRIFIÉ (403) |
| C14 | 1 | 220 µF 100 V | CP_Radial_D12.5mm_P5.00mm | EKYA101ELL221MK25S | 4631261 | xlsx, bon_commande l. 15, champ schéma | NON VÉRIFIÉ (403) |
| D3 | 1 | SMDJ58A | D_SMC | Littelfuse SMDJ58A (indice) | **2763057** | champ schéma ; bon_commande l. 14 « SMDJ58A : Diode TVS, SMDJ, Unidirectionelle, 58 V, 93.6 V, DO-214AB (SMC) » ; indice web : element14 (même codes que Farnell) « littelfuse/smdj58a/…/dp/2763057 » | NON VÉRIFIÉ (403) — cohérent sur 3 sources |
| D3 (xlsx) | — | — | — | — | **2793057** | aucune page trouvée par recherche web ; contredit le schéma et le bon de commande | **FAUX** (erreur de saisie, décision du 11.12) |
| F3 | 1 | T3,15 A céramique | Fuseholder_Clip-5x20mm | — | (champ schéma 1360855) | xlsx « STOCK » | **stock école** (code 1360855 NON VÉRIFIÉ) |
| F1, F2 | 1+1 | T1,25 A / T1,6 A | Fuseholder_Clip-5x20mm | — | — | xlsx « STOCK » | stock école |
| Clips F1–F3 | 6 | 5×20, pas 15 mm | — | — | — | xlsx « STOCK » | stock école |
| U3 | 1 | PIC18F45K22-I/PT | TQFP-44 | Microchip | — | xlsx « STOCK » | stock école |
| Y1 | 1 | 20 MHz | HC49-SD | — | — | STOCK | stock école |
| D1 | 1 | LED verte | 1206 | — | — | STOCK | stock école |
| R1–R14, R16–R22 | 21 | 100 / 47k / 390 ×2 / 120 / 470 / 10k ×8 / 1k ×6 / 0R | 0805 | — | — | STOCK | stock école |
| C1–C5, C7–C13 | 12 | 22 pF ×2, 100 nF ×4, 100 pF ×6 | 0805 | — | — | STOCK | stock école |
| C6 | 1 | 10 µF | CP_Elec_6.3x7.7 | — | — | STOCK | stock école |
| J1, J9 | 2 | RJ12 | RJ12_Amphenol_54601-x06_Horizontal | Amphenol 54601-906 (listé obsolète par les distributeurs, indice web) | — | STOCK | stock école |
| J10 | 1 | bornier 2 pôles 5,08 | SCREW_1x02_P5.08mm | — | — | STOCK | stock école |
| TP1–TP5 (+ TP6, TP7) | 5 (+2) | boucle | TP_Boucle_D2.2mm_Drill1.0mm | Keystone 5000-5004 ou fil | — | STOCK | stock école ; quantité à passer à 7 (A09) |
| M3x1–M3x6 | 6 | M3 × 10 | Spacer_M3x10mm | — | — | STOCK | stock école |
| U4 | 1 | logo EPTM | sérigraphie seule | — | — | — | sans achat |

Bilan Farnell : 9 codes distincts (8 du xlsx dont 1 faux + 2763057), **0 vérifié sur ch.farnell.com, 1 faux (2793057), 8 non vérifiés** ; F3 (1360855) stock école.

## 7. Liste des corrections (ordre d'application conseillé)

Classes : A à corriger · B proposition non appliquée · C à la main. Le serveur MCP était absent : **rien n'est appliqué**.

**001-A01 · A · BLOQUANT (règles) · `.kicad_dru` du projet**
- Problème : 4 règles du projet sont plus fines que JLC (trou–cuivre 0,25 < 0,28 ; trou–trou 0,25 < 0,45 ; texte 0,8/0,08 < 1,0/0,15 ; sérigraphie–pastille 0 < 0,15) et la règle TQFP ne filtre pas la face (A3).
- Solution recommandée : remplacer le `.kicad_dru` par `COORD\001\audit_travail\dru\001_PROPOSE.kicad_dru` (U01–U13 + J01/J02 ; U04 = 0,35 mm, A8 ; U12 limité à B.Cu ; U13 par `memberOfFootprint`), sauvegarde de l'ancien avant, fins de ligne LF.
- Option plus simple : ne changer que les 4 valeurs (0,35 / 0,50 / 1,0 / 0,15) dans l'ancien fichier.
- Opérations : copier le fichier proposé à la place de `…\001_Controlleur_PWM.kicad_dru` ; U02 reste à 0,30 tant que Q1 n'est pas tranchée, sinon 0,381.
- Critère : DRC kicad-cli sans erreur de syntaxe ; résultat attendu (essayé sur sous-copie) : 0 erreur, 61 avertissements (42 `silk_over_copper`, 15 `silk_overlap`, 2 `text_height`, 1 `text_thickness`, 1 bibliothèque) avant les corrections de sérigraphie.
- Si on ne corrige pas : le DRC du projet laisse passer des défauts que JLC refuse ou rend illisibles.

**001-C01 · C · MINEUR · `.kicad_pro` (Board Setup)**
- Problème : minimums `min_hole_clearance` 0,25, `min_hole_to_hole` 0,25, `min_text_height` 0,8, `min_text_thickness` 0,08, `min_silk_clearance` 0,0, largeur de sérigraphie par défaut 0,10, classe Default piste 0,30.
- Solution : Board Setup → Contraintes : 0,35 / 0,50 / 1,0 / 0,15 / 0,15 ; défaut sérigraphie 0,15 ; classe Default 0,508 si Q1 = refus (sinon 0,30 inchangé).
- Option plus simple : laisser le `.kicad_pro` ; le `.kicad_dru` (A01) signale déjà tout.
- Opérations : par le MCP si l'outil existe, sinon à la main (A_FAIRE_A_LA_MAIN.md).
- Critère : DRC identique à A01. Si on ne corrige pas : nouvelles pistes dessinées à 0,30 par défaut.

**001-A02 · A · MINEUR · PCB J2–J8**
- Problème : 6 erreurs `courtyards_overlap` (chevauchement 1,00 mm, pas 2,54 mm voulu) + 36 `silk_overlap` entre traits voisins.
- Solution : règles J01 (`courtyard_clearance min −1,1 mm`) et J02 (`silk_clearance min −1,0 mm`) limitées aux paires J2–J8 (déjà dans 001_PROPOSE, A01).
- Option plus simple : 6 + 36 exclusions DRC dans KiCad (à la main).
- Critère : `courtyards_overlap` = 0 et `silk_overlap` 51 → 15 (essai `drc\J2J8_essai.json`).
- Si on ne corrige pas : critère « DRC 0 erreur » jamais atteint.

**001-A04 · A · MAJEUR · PCB, ajout TP6 +48V (demande du 11.12)**
- Problème : aucun point de test +48 V (R22, R28).
- Solution : empreinte `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm`, valeur « +48V », net **+48V**, centre **(132,60 ; 130,00)** F.Cu, posé sur la piste F.Cu 1,00 mm uuid cff5e279-668b-48a4-86b6-7ff4ff5b3d87 (raccord 0 mm) ; texte `${VALUE}` F.Cu et F.SilkS déplacés au centre (131,15 ; 125,20), 0°, 1,4 mm / 0,381.
- Mesures : cuivre nu d'un autre net 4,63 mm (C14.2 GND_BAT) ≥ 2,5 ; cuivre autre net 2,09 mm ≥ 0,6 ; étiquette à 0,76 mm du +48V ; TP GND le plus proche 38,8 mm.
- Option plus simple : palper C14 borne + (130,20 ; 141,50) ou U5.1 (déjà dans `points_de_test.md`) — sans TP.
- Opérations : ajouter le symbole TP6 au schéma (net +48V, empreinte ci-dessus), mettre à jour le PCB, placer, re-remplir les zones.
- Critère : netcompare 0 différence ; DRC 0 `clearance` autour de TP6 (zones GND ≥ 0,6 mm) ; pcbcheck « point de test requis absent » −1.
- Si on ne corrige pas : demande du 11.12 non faite ; mesure du 48 V sur un composant au milieu de la carte.

**001-A05 · A · MAJEUR · PCB, ajout TP7 +12V (demande du 11.12, couvre aussi « 12 V du bus » par R28)**
- Problème : aucun point de test 12 V.
- Solution : même empreinte, valeur « +12V », net **+12V**, centre **(177,50 ; 119,25)** ; raccord B.Cu 1,00 mm (dérogation A1 ; 1,27 si Q1 = refus, à confirmer par DRC) de (177,50 ; 119,25) à (174,40 ; 119,25) sur la piste +12V B.Cu ; étiquette au centre (178,45 ; 115,90), 0°.
- Mesures : cuivre nu autre net 5,07 mm ; cuivre autre net 3,05 mm ; courtyard 0,88 mm (U5) ; TP1 GND à 12,4 mm.
- Option plus simple : TP sur VBUS (B01) à la place.
- Critère : identique à A04. Si on ne corrige pas : demande non faite, jeu minimal R22 incomplet.

**001-A06 · A · MINEUR · PCB, 19 vias (R06)**
- Problème : 19 vias ont leur centre entre 0,758 et 0,985 mm d'une pastille d'un autre net (règle 1,0 mm).
- Solution : déplacer chaque via à la « nouvelle position » du tableau §2.8 (0,05 à 1,70 mm), segments attachés re-tendus.
- Option plus simple : dérogation écrite pour les 9 vias à ≥ 0,90 mm (déplacements ≤ 0,10 mm, gain négligeable).
- Critère : pcbcheck « centre via < 1,00 mm » 25 → 3 paires (les 2 vias de C02) ; DRC sans nouvelle `clearance`.
- Si on ne corrige pas : aucun risque électrique (cuivre–cuivre ≥ 0,408 mm), règle unifiée non tenue.

**001-C02 · C · MINEUR · PCB, 2 vias à re-router**
- Problème : via AUX3 4b56235b (147,20 ; 98,50) à 0,800 mm de R7.2 ; via STR 1f54d28a (152,70 ; 95,90) à 0,850 mm de U3.37 : aucune position libre dans un rayon de 2,5 mm.
- Solution : re-router localement AUX3 et STR (déplacer aussi le via voisin RS485_A (147,20 ; 99,70)) ; option : dérogation nommée.
- Critère : pcbcheck 0 via < 1,0 mm. Si on ne corrige pas : 2 écarts justifiés.

**001-A03 · A · MINEUR · PCB, largeurs (arbitrage A1, décision de Nathanaël Q1)**
- Problème : 341 segments à 0,30, 133 à 0,50, 57 à 1,00 (règles 0,508 / 0,381 / 1,27).
- Solution recommandée : **dérogation 001** (0,30 = 3 × le minimum JLC, courants ≤ 162 mA sur 1,0 A admissible, §2.5). Si refus : élargir sur place 341 × 0,30 → 0,381 (100 %), puis 331 → 0,508 ; 133 × 0,50 → 0,508 ; 56 × 1,00 → 1,27 (le segment +48V cff5e279 reste à 1,00 : 0,035 mm manquant contre C14.2).
- Option plus simple : n'élargir que les 9 segments VDD qui portent > 100 mA (30,8 mm) à 0,508.
- Opérations : sélection par largeur → modifier la largeur, après A06/C02 (les vias déplacés peuvent débloquer des segments) ; uuid des 10 segments bloqués au §2.5.
- Critère : DRC 0 `clearance` ; pcbcheck largeurs conformes ou dérogation écrite.
- Si on ne corrige pas : aucun risque mesuré ; écart d'uniformité.

**001-A07 · A · MAJEUR · PCB sérigraphie, 20 textes (demande du 11.12)**
- Problème : 22 `silk_over_copper` et 15 `silk_overlap` causés par 20 textes (19 références + 2 « * » de U2).
- Solution : déplacer chaque texte à la position « après » du tableau §2.3 (uuid dans `silk.json`) ; supprimer de préférence un des deux « * » superposés de U2.
- Option plus simple : réduire les références B à 0,8 mm (refusé : JLC 1,0 mm minimum).
- Critère : DRC règles projet : `silk_over_copper` 24 → 2 (traits C04) et `silk_overlap` 51 → 36 (puis 0 avec A02) ; règles JLC : plus aucun texte sous 0,15 mm sauf R18 (C03).
- Si on ne corrige pas : JLC rogne les textes posés sur les pastilles (illisibles), demande non faite.

**001-A08 · A · MINEUR · PCB sérigraphie, 3 textes aux minimums JLC**
- Problème : référence U1 à 0,013 mm de F1.2 ; « BUS RS-485 » h 0,8 ; valeur J2 « BATT/PROG » trait 0,125.
- Solution : U1 (uuid 6727f2fd…) (138,00 ; 111,95) → (138,30 ; 114,70), 0° (0,59 mm du vernis) ; « BUS RS-485 » (uuid 6aced156…) (181,50 ; 101,30 ; h 0,8) → (180,05 ; 107,90 ; 90° ; h 1,0 / 0,15) ; valeur J2 (uuid 635af481…) trait 0,125 → 0,15.
- Critère : DRC JLC sans `text_height`/`text_thickness` pour ces textes. Si on ne corrige pas : texte < 1,0 mm illisible chez JLC.

**001-C03 · C · MINEUR · PCB sérigraphie, R18 et « ICSP -> »**
- Problème : référence R18 à 0,12–0,14 mm des pastilles de R19 ; « ICSP -> » h 0,8 ; la recherche automatique ne trouve aucune boîte libre (0 position).
- Solution : à la main : R18 tournée à 90° et placée à côté de son corps ; « ICSP » sans flèche à 1,0 / 0,15 près de J1.
- Option : garder 0,8 mm avec l'option JLC haute précision (A10 de REGLES).
- Critère : DRC JLC sans violation sur ces deux textes.

**001-C04 · C · MINEUR · Empreintes : traits sur pastilles**
- Problème : 2 traits B.SilkS (C6 sur F1.1, U1 sur F1.2) à 0 mm ; 12 traits des porte-fusibles F1/F2/F3 et 1 de D3 à 0,090–0,094 mm (< 0,15).
- Solution : édition locale des empreintes (raccourcir les traits de 0,1 à 0,2 mm) ; option : laisser JLC rogner la sérigraphie sur cuivre nu ([CHAR]).
- Critère : DRC JLC `silk_over_copper` = 0.

**001-C05 · C · MINEUR · Traits de sérigraphie 0,12 mm**
- Problème : 490 / 507 traits < 0,15 mm (empreintes standard KiCad).
- Solution : option JLC « haute précision » si disponible (trait 0,10 ; NON VÉRIFIÉ ici, arbitrage A10) ; sinon accepter (trait imprimé plus fin ou effacé) ; modifier les bibliothèques = coût élevé.
- Critère : décision écrite (Q2).

**001-C06 · C · INFO · Bibliothèques**
- Problème : DRC `lib_footprint_mismatch` U4 (logo EPTM) ; ERC `lib_symbol_mismatch` #FLG01 PWR_FLAG.
- Solution : mettre à jour depuis la bibliothèque (ou garder la copie locale) ; aucun effet électrique.

**001-A09 · A · MINEUR (erreur factuelle) · BOM**
- Problème : `Liste_Composants.xlsx` l. 12 : D3 = 2793057 (faux) ; TP « boucle » quantité 5.
- Solution : nouvelle version `Documents\BOM\001_Liste_Composants.xlsx` (ancien fichier conservé) : D3 = 2763057, boucles 7 (TP6, TP7), colonnes fabricant / réf. fabricant / stock CH / « stock école » ; codes à vérifier sur ch.farnell.com depuis un navigateur.
- Critère : 0 code faux ; chaque code avec une preuve. Si on ne corrige pas : risque de commander un autre article (la commande du 16.12 porte déjà 2763057).

**001-A10 · A · MAJEUR · Fabrication (étape 5)**
- Problème : aucun Gerber JLC, aucun plan d'implantation (2 faces), Gerbers du 10.12 au format Eurocircuits.
- Solution : après le DRC final, export `Documents\Gerber_JLC\2026-MM-JJ\` selon REGLES §5 + `LISEZMOI.txt` ; plans d'implantation F et B ; contrôles (contour 75 × 88, 191 trous + nouveaux TP).
- Critère : contrôles de l'étape 5. Si on ne corrige pas : rien à commander.

**001-A11 · A · INFO · Easter eggs (en dernier, §8)**
- 3 propositions ; DRC et netcompare identiques avant/après.

**001-B01 · B · INFO · TP8 VBUS** — (172,50 ; 90,00), raccord F.Cu 2,32 mm vers (174,80 ; 90,30) ; permet de voir F2 fondu (VBUS = 0 avec +12V présent) ; cuivre nu GND à 2,70 mm (J9.5).
**001-B02 · B · INFO · Sérigraphie J2–J8** — remplacer les 7 cadres par un seul rectangle autour du bloc (supprime les 36 « G » sans règle d'exception).
**001-B03 · B · INFO · 10 segments 0,30 non élargissables à 0,508** — re-routage local si la règle 0,508 est imposée (liste §2.5).
**001-B04 · B · INFO · Architecture** — `idées\idees.docx` → `idées\idees.md` (ARCHITECTURE n° 9).
**001-B05 · B · INFO · RJ12 Amphenol 54601-906** — listée obsolète (indice web) : prévoir un équivalent pour les futures cartes (stock école aujourd'hui).

## 8. Easter eggs proposés (au plus 3, à appliquer en dernier)

Zones libres MESURÉES par `001_zones_libres.py oeufs` (`zones_libres_oeufs.json`) : ≥ 0,50 mm des ouvertures de vernis, ≥ 0,30 mm des vias, ≥ 0,50 mm de toute sérigraphie, hors courtyards, **≥ 3,0 mm de tout cuivre Alim_48V sur les 2 couches**, ≥ 3,5 mm des trous M3, ≥ 1,0 mm du bord.

| N° | Contenu | Calque | Zone libre mesurée | Position / taille | Remarque |
|---|---|---|---|---|---|
| E1 | « PLEIN GAZ = 2,0 ms » (impulsion servo de la voie THR) | F.SilkS | 147,75–180,25 × 149,00–154,25 (32,5 × 5,25 mm) | centre (164,00 ; 151,60), h 1,5 mm, trait 0,20 mm, largeur estimée ≈ 24 mm (HYPOTHÈSE 0,9 × h par caractère) | sous U5 (courtyard jusqu'à y 147,6) : 1,4 mm de marge |
| E2 | « KART A L'ENVERS ? » (lu quand la carte est retournée) | B.SilkS, miroir | 147,75–180,25 × 149,00–154,25 (face B) | centre (164,00 ; 151,60), h 1,5 mm, trait 0,20 mm, ≈ 23 mm | face B : aucun CMS dans la zone |
| E3 | drapeau à damier 8 × 3 carrés de 1,0 mm (12 pleins) | F.SilkS | 167,00–179,50 × 80,00–85,50 (12,5 × 5,5 mm) | x 169,25–177,25 ; y 81,25–84,25 ; carrés `gr_rect` remplis | courtyard J9 à y ≥ 85,79 ; carrés remplis par le MCP : sinon A_FAIRE_A_LA_MAIN |

Aucun ne touche une pastille, un texte requis ou un courtyard ; tous sont à ≥ 3 mm du 48 V. Critère : DRC et netcompare identiques avant/après (même nombre de violations).

## 9. Matrice de couverture

| Méthode | Critère | Résultat | Confiance | Ce qui n'a PAS été vérifié |
|---|---|---|---|---|
| netcompare.py (schéma par kicad-cli) | 0 différence | 0 (copie 11.12 et PCB 13:47) | haute | — |
| `001_diff_structure.py` + diff texte | changements depuis le 03.12 | ordre de 5 segments ; 13:47 = remplissage seul | haute (test de mutation) | intention de Nathanaël pour le ré-enregistrement de 13:47 |
| Gerbers kicad-cli contre 10.12 | couche par couche | identiques hors dates/ordre ; remplissage ±0,11 mm² | haute | rendu visuel des différences (PNG non regardés par la reprise) |
| DRC kicad-cli (projet, JLC, unifié, sous-copies) | violations par type | 82 / 103 / 302 ; sondes A3, A8, A1, J2–J8 | haute | plafond 199 par type (track_width) |
| pcbcheck.py | règles unifiées | 436 violations, identique à la base | haute | — |
| Scripts 001 du premier agent (largeurs, vias, courants, silk, tp_zones, zones_libres) | relus, chiffres clés recoupés par sondage (DRC E_*, témoin A8, pcbcheck 25/25 paires) | cohérents | moyenne à haute | positions de textes et de TP non validées par un DRC après pose (pas d'édition du PCB autorisée) |
| `001_trous_m3.py` | R30 | 3,5 mm libres ×6 | haute | dimension réelle des têtes de vis |
| Lecture des fiches locales | G6S, TSR 2 | 28,1 mA ; 1 mA à vide | haute | fiche Amphenol 54601, Harwin D01, MAX485, 74HCT541 |
| Farnell CH | 9 codes | 0 vérifié (403 + 2 délais) | — | désignation, fabricant, stock CH, prix |
| Calculs §6.3 | consommation, contact, câble | 233 mA ≈ 15 % de F2 | moyenne (hypothèses chiffrées) | consommation mesurée, AWG du câble, CEI 60127 |
| Schéma | nets, brochages, terminaison, polarisation | conformes | haute | rendu du schéma regardé par la reprise (export `images\schema.pdf` du premier agent non relu) |

Fichiers de travail (tous dans `COORD\001\audit_travail\`) : `largeurs.json`, `courants.json`, `vias_R06.json`, `silk.json`, `tp_zones_*.json`, `zones_libres_oeufs.json`, `gerber_compare_1012_vs_{A,B}.json`, `gerbers_pcb_actuel_PAS_FABRICATION\`, `drc\*.json|rpt` (dont `A8_temoin_055`), `dru\*.kicad_dru` (dont `001_PROPOSE`), `pcb_1347\` (copie du PCB du 16.12 13:47, diffs), `netcompare_reprise.json`, `pcbcheck_reprise.json`, `rapport_ancien_texte.txt`, `images\`.

## 10. Questions pour Nathanaël

1. Q1 — Dérogation de largeurs pour le 001 (0,30 / 0,50 / 1,00 mm, courants ≤ 162 mA sur 0,30) : oui, ou élargissement (341 segments à 0,381 sur place, 331 à 0,508) ?
2. Q2 — Traits de sérigraphie 0,12 mm des bibliothèques (490) : option JLC haute précision, ou on accepte ?
3. Q3 — Point de test 12 V : TP7 sur +12V seul (recommandé), ou aussi TP8 sur VBUS ?
4. Q4 — Tu as ré-enregistré le PCB aujourd'hui à 13:47 (KiCad encore ouvert à 15:34) : rien n'a changé à part les zones ; peux-tu fermer KiCad avant la session de corrections et confirmer que ce fichier est la référence ?
5. Q5 — Câble du bus : section (26 ou 28 AWG), longueur totale, et la consommation mesurée d'un esclave (pour fermer la fiche §6.3) ?
6. Q6 — Les 3 easter eggs (§8) te conviennent-ils ?
