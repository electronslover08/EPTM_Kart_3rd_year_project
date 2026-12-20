# Audit carte 004 — 004_Contrôleur_Direction — 2026-12-16

## 0. En-tête

| Élément | Valeur |
|---|---|
| Carte | 004_Contrôleur_Direction (`CE\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\`) |
| Date | 16.12.2026 (DATE = 2026-12-16) |
| Phase | AUDIT, lecture seule. Serveur MCP KiCad absent : aucune correction appliquée ; ce document est le plan de corrections pour une session future avec MCP. |
| Modèle de l'agent | Claude Opus 5.5 (reprise d'un premier agent d'audit interrompu ; ses fichiers de `audit_travail\` et ses scripts `004_*.py` ont été relus et réutilisés, chiffres clés recontrôlés par sondage) |

**Fichiers lus** (originaux en lecture seule ; copies de travail vérifiées identiques par SHA-256 : `.kicad_pcb` = original, `.kicad_sch` = original).

| Fichier | Taille (octets) | Date |
|---|---|---|
| `…\004_Contrôleur_Direction\004_Contrôleur_Direction.kicad_pcb` | 881 950 | 11.12.2026 15:41 |
| `…\004_Contrôleur_Direction.kicad_sch` | 255 135 | 11.12.2026 14:29 |
| `…\004_Contrôleur_Direction.kicad_pro` | 16 607 | 11.12.2026 15:33 |
| `…\004_Contrôleur_Direction_drc_violations.json` (ancien DRC) | 26 888 | 11.12.2026 14:46 |
| `CE\004_Contrôleur_Direction\idées\idees.md` | 199 | — |
| `PACK\PROMPT_PRINCIPAL_v2_2026-12-15.md` ; `COORD\REGLES_UNIFIEES.md` ; `COORD\ARCHITECTURE.md` ; `COORD\CHOIX_MODELES.md` | — | 16.12.2026 |
| `COORD\004\base_2026-12-16\*` (erc, drc, drc_JLC, drc_UNIFIE, netlist, pcbcheck, stats) | — | 16.12.2026 10:21–10:49 |
| `COORD\004\audit_travail\*` (travail du 1er agent : isolations, déplacements de vias, zones libres, rendus) | — | 16.12.2026 10:52–11:28 |
| `doc\datasheets\CL86T-V41_Manual.pdf` (13 p.) ; `doc\datasheets\34E1K-85_Full_Datasheet.pdf` (1 p., rendue en PNG et lue) | — | — |
| `doc\analyses\analyse de la direction 251126.docx` ; `analyse du kart 261126.docx` | 288 398 / 14 399 | — |
| `liste_composants_v2.xlsx` ; `bon_commande.xlsx` ; `001_Controlleur_PWM\Documents\Liste_Composants.xlsx` (openpyxl read_only) | — | — |
| `002_Contrôleur_MOTEUR.kicad_pcb` (JP2 de référence, lecture des lignes 13 981–14 260) | — | — |

**Commandes exécutées par cet agent** (toutes en lecture seule ; scripts : `py_compile` + `python -m pyflakes` puis exécution réelle, 0 avertissement pyflakes) :

1. `python netcompare.py --pcb copie\…kicad_pcb --sch copie\…kicad_sch --kicad-cli kicad-cli.exe --json audit_travail\netcompare_reprise.json --strict` → **0 différence**, code 0 (46 composants, 46 empreintes, 158 pastilles, 57 nets).
2. `python pcbcheck.py --pcb copie\…kicad_pcb --rules regles_unifiees.json --card 004 --json audit_travail\pcbcheck_reprise.json` → 106 violations, JSON **identique octet par octet** à `base_2026-12-16\pcbcheck.json`.
3. `004_resume_travail.py`, `004_drc_compte.py` (comptage des DRC base / JLC / UNIFIÉ / sous-copies A8), `004_voisins.py` (voisins des segments à modifier, trou-cuivre des vias), `004_table_vias.py` (table des 45 vias), `004_sch_objets.py` (objets du schéma par fenêtre), `004_pdf_cherche.py` (CL86T, 34E1K), `004_rendu.py` (34E1K en PNG), `004_docx_xlsx_cherche.py` (rapport de réduction, BOM).
4. `004_zones_libres.py --gabarit jp2 --fenetre 150 74.6 168 86 --net-pad1 /TERM_B --net-pad2 B --cible 156 78.5 --via-new 0.7` → 3 601 positions conformes, la plus proche de R5 à 4,78 mm.
5. `004_plan_construit.py` puis `004_plan_valide.py --pcb copie --plan audit_travail\plan_audit.json --json audit_travail\plan_audit_resultat.json` (plan complet appliqué **en mémoire**) → 0 paire cuivre < 0,30 mm hors teardrop, 0 R06, 0 trou-trou < 0,50, 0 recouvrement de courtyard, 0 extrémité de piste libre. **Test de mutation** : TP_B déplacé sur la piste A (`plan_mutation_TPB.json`) → 1 défaut détecté (−1,21 mm, court-circuit) : le contrôle est sensible.
6. Correctif apporté à `004_iso_paires.py` (script de cette carte, prise en charge des rectangles de texte cuivre « bbox », sans try/except) : l'exécution du plan échouait avant (KeyError 'bbox').
7. Farnell : `WebFetch https://ch.farnell.com/2848984` → **HTTP 403** ; `…/search?st=9695915` → délai dépassé (60 s) ; `…/fr-CH/w/search?st=7277733` → délai dépassé. Arrêt après 3 essais (consigne).

Aucun fichier n'a été écrit hors de `COORD\004\` et `COORD\scripts\004_*`. Aucune commande kicad-cli nouvelle n'a été nécessaire (les DRC des sous-copies du 1er agent ont été relus et leurs fichiers `.kicad_dru` comparés octet par octet).

---

## 1. Verdict

**0 BLOQUANT · 10 MAJEUR · 10 MINEUR · 3 INFO** (liste des corrections, § 7) + 1 décision à reconsidérer classée MAJEUR (§ 6.5 prise d'origine).
**La carte ne peut pas être commandée en l'état** : elle est fabricable chez JLC (0 erreur au DRC JLC), mais 6 demandes explicites du 11.12 ne sont pas faites (JP2, vias 0,7/0,3, points de test, texte BACNAT, marqueur NC, Gerbers JLC), l'ERC a 2 erreurs et les règles unifiées donnent 106 écarts (pcbcheck) et 16 isolations < 0,30 mm.

---

## 2. FAITS vérifiés et mesures clés

| Mesure | Valeur | Source |
|---|---|---|
| Contour | 100,0 × 54,0 mm, rectangle fermé (4 lignes), x 100–200, y 60–114 | pcbcheck.txt ; stats.json |
| Empreintes | 46, toutes F.Cu (31 CMS, 15 THT), 0,852 /cm², 158 pastilles | pcbcheck.txt |
| Pistes | 234 : 188 × 0,508 mm, 46 × 1,27 mm ; min 0,508 | pcbcheck.txt ; stats.json |
| Vias | 45 × 0,6/0,3 mm (anneau 0,15) ; R06 min 1,046 mm (0 via < 1,0 mm d'une pastille d'un autre net) | pcbcheck.txt |
| Trous | 45 vias + 40 PTH + 10 NPTH = 95 | pcbcheck.txt ; stats.json |
| Isolation mini mesurée par KiCad | 0,265 mm (piste) | stats.json |
| Zones | GND sur F.Cu et B.Cu, isolation 0,3 mm, connexion pleine des pastilles | `.kicad_pcb` (zones 029232af…, ad1659c7…) |
| netcompare | 0 différence | commande 1 |
| ERC | 2 erreurs (`power_pin_not_driven` #PWR01 +5V, #PWR02 GND), 2 avertissements (`multiple_net_names` VDD/+5V, `no_connect_connected` R12.1 / NC à (105,41 ; 113,03)) | base\erc.rpt |
| DRC règles du projet | 0 violation | base\drc.json |
| DRC règles JLC (`audit_JLC.kicad_dru`) | 0 erreur, 15 avertissements : 9 `silk_over_copper` (0,090–0,094 mm < 0,15, empreintes F1, F2, D2), 6 `text_height` 0,9 mm | base\drc_JLC.json |
| DRC règles unifiées (`audit_UNIFIE.kicad_dru`) | 106 erreurs + 15 avert. = 121 : 45 `via_diameter`, 45 `annular_width`, **16 `clearance`**, 9 silk, 6 text_height | base\drc_UNIFIE.json |
| DRC unifié avec trou–cuivre 0,35 mm (A8) | **0 `hole_clearance`** (sous-copie `sc_A8_trou035`, dru différent de 1 octet : 0.30 → 0.35) ; idem après vias 0,7 (`sc_vias07_A8`) | audit_travail ; fc /b |
| Trou–cuivre minimal après vias 0,7 | 0,400 mm (vias A et GND en (150,9 ; 80,5/81,4)) | vias.json |
| DRC unifié après vias 0,7 (sans déplacement) | 30 `clearance` (16 existantes + 14 nouvelles) | sc_vias07_UNIFIE\drc.json |
| Ancien DRC (11.12 14:46) | 39 avertissements : 19 `silk_over_copper` + 14 `silk_overlap` (= 33) + 6 `nonmirrored_text_on_back_layer` | copie\…_drc_violations.json |
| Textes face B | 3 textes B.Cu + 3 jumeaux B.SilkS, miroir = oui, écart cuivre/silk 0 mm | pcbcheck.txt |
| RJ12 | J9, J11 : 1 BUS_12V, 2 GND, 3 A, 4 B, 5 GND, 6 BUS_12V ; J1 : 1 RESET, 2 VDD, 3 GND, 4 DB0, 5 DB1, 6 NC | pcbcheck.txt |
| JP1 | 1 LOC_5V, 2 VDD, 3 BUS_5V (barrette 1×3, inchangée) | pcbcheck.txt |
| R5 120 Ω | R5.1 = B (155,0 ; 78,5), R5.2 = A (157,0 ; 78,5) : terminaison permanente | objets.json |

### 2.1 Les 16 isolations < 0,30 mm du DRC unifié (valeur KiCad = valeur recalculée, écart 0,000 mm)

| n° | Valeur (mm) | Couche | Lieu (x ; y) | Objets | Cause |
|---|---|---|---|---|---|
| 1 | 0,256 | B.Cu | 155,49 ; 71,50 | piste B (153,5→167,1 ; 71,5) ↔ J9.1 BUS_12V | piste entre les 2 rangées de broches RJ12 (pas 2,54, rangées à ± 1,27 mm) |
| 2 | 0,257 | B.Cu | 153,50 ; 71,50 | piste B (152,2 ; 70,2)→(153,5 ; 71,5) ↔ J9.3 A | idem |
| 3 | 0,265 | B.Cu | 156,0 ; 81,2 | BUS_12V 1,27 mm ↔ via A (154,8 ; 81,2) | via trop près |
| 4 | 0,265 | F.Cu | 154,8 ; 82,7 | VDD 1,27 mm ↔ via DIR (154,8 ; 83,9) | via trop près |
| 5 | 0,267 | F.Cu | 150,9 ; 80,5 | via A (150,9 ; 80,5) ↔ VDD 1,27 mm | via trop près |
| 6 | 0,271 | F.Cu | 142,53 ; 82,0 | TX1 (134,6→146,2 ; 82,0) ↔ D3.1 GND | piste sous D3 |
| 7 | 0,286 | B.Cu | 112,77 ; 79,7 | DB0 ↔ J1.5 DB1 | piste entre broches RJ12 |
| 8–9 | 0,291 | B.Cu | 111,5 ; 78,7 | DB0 (2 segments) ↔ J1.5 DB1 | idem |
| 10–11 | 0,292 | B.Cu | 146,8 ; 88,7–89,5 | DIRECTION ↔ PULSE- (pistes parallèles à 0,80 mm d'axe) | entraxe 0,80 au lieu de 0,808 |
| 12 | 0,292 | F.Cu | 152,2 ; 76,7 | RX1 ↔ VDD (vers U2.8) | |
| 13 | 0,2945 | F.Cu | 159,3 ; 78,6 | RX1 ↔ via A (158,7 ; 79,2) | via |
| 14 | 0,2945 | F.Cu | 148,1 ; 75,4 | PEND+ ↔ via A (148,7 ; 74,8) | via |
| 15 | 0,296 | B.Cu | 155,43 ; 88,7 | DIRECTION ↔ F2.1 BUS_12V | |
| 16 | 0,298 | F.Cu | 125,8 ; 87,7 | GND ↔ VDD près de C3 | |

Contrôle indépendant (`004_iso_paires.py`, toutes paires de nets différents, exceptions TQFP U12/U13 comme le DRC) : 23 paires hors teardrop (le DRC regroupe certaines paires d'un même objet : J9.2, J11.6, D3.2, F2.2 et un 2e segment DIRECTION en plus) + 8 contacts de teardrops (régénérés par KiCad, non signalés par le DRC). Écart à JLC : le pire (0,256) vaut 2,6 × le minimum JLC 0,10 mm [CAP].

### 2.2 Schéma (FAITS, `004_sch_objets.py` sur le `.kicad_sch`)

- Marqueur NC `f563926a-e526-47c0-a6f7-b409c6a62039` à (105,41 ; 113,03) posé au bout du fil `dc2e8575…` (105,41→107,95 ; 113,03) qui va au label global `LED_ALARM` ; la netlist met **U3.5 (RX2/AN27/RD7)** et **R12.1** dans le net `LED_ALARM`. C'est donc bien le « marqueur NC de U3.5 » : la broche est utilisée (LED D6 ALARM via R12). L'autre NC voisin (105,41 ; 118,11, uuid 0529140b…) est sur une broche réellement libre : à garder.
- Aucun `PWR_FLAG` dans le schéma. VDD n'est alimenté que par JP1.2 (symbole `Conn_01x03_Socket`, broches passives) : l'ERC ne voit aucune sortie d'alimentation sur VDD/+5V (#PWR01) ni sur GND (#PWR02).
- R5 (`Device:R`, (177,80 ; 83,82), rotation 180°) : broche 2 en haut (177,80 ; 80,01) → A ; broche 1 en bas (177,80 ; 87,63) → fil `57f1cedb…` → jonction (177,80 ; 88,90) → B.
- Valeur de U3 = « PIC18F45K22-IP » avec empreinte TQFP-44 : « -I/P » est le boîtier DIP-40, le TQFP est « -I/PT » (remarque déjà écrite dans `liste_composants_v2.xlsx`, ligne 4).
- Zone libre du schéma mesurée : fenêtre (176–192 ; 89–102) = 0 objet.

---

## 3. Écarts aux règles unifiées R01 à R30

| Règle | Mesure 004 | Écart | Gravité |
|---|---|---|---|
| R01 piste signal ≥ 0,508 | 188 seg. à 0,508 | conforme | — |
| R02 min absolu 0,381 | min 0,508 | conforme (la correction 004-A09 propose 0,40 mm sur 5 segments entre broches RJ12 : dérogation à décider) | — |
| R03 puissance ≥ 1,27 | 46 seg. à 1,27 ; 4 seg. 0,508 sur J3/J4 (PULSE-, DIRECTION, ALARM+, PEND+, signaux de quelques mA) | arbitrage A4 : classe B | MINEUR (004-B01) |
| R04 classe Default ≥ 0,508 + `.kicad_dru` | Default 0,20/0,20, via 0,6/0,3 ; **pas de `.kicad_dru`** | non conforme | MAJEUR (004-A06, 004-C03) |
| R05 vias 0,7/0,3 | 45 × 0,6/0,3 | 45 vias | MAJEUR (004-A08) |
| R06 via ≥ 1,0 mm d'une pastille | min 1,046 ; après plan : 0 violation | conforme | — |
| R07 isolation 0,30 | 16 (DRC) / 23 paires (calcul) < 0,30, min 0,256 | non conforme | MINEUR (004-A09, A10) ; vias : 004-A08 |
| R08 pied du TQFP 0,24/0,25 | 0 violation (DRC) | conforme (lecture stricte « au pied » : voir 004-B02) | — |
| R09/R10 48 V, Alim_1A | classes absentes | sans objet | — |
| R11 trou–cuivre ≥ 0,30 (A8 : 0,35) | 0 violation à 0,35 avant et après vias 0,7 ; min 0,400 | conforme, R11 = 0,35 possible pour le 004 | INFO (004-B03) |
| R12 trou–trou ≥ 0,50 | 0 violation ; après plan 0 | conforme | — |
| R13 cuivre–bord ≥ 0,50 | 0 violation | conforme | — |
| R14 anneau via ≥ 0,20 | 0,15 (45 vias) | réglé par R05 | (004-A08) |
| R15 anneau PTH ≥ 0,25 | min 0,25 (U5.1) | conforme | — |
| R16 perçage ≥ 0,5 | PTH min 0,76 ; NPTH 3,2/3,25 | conforme | — |
| R17 texte silk ≥ 1,0 / 0,15 | 6 textes h 0,9 (ALARM, PEND, PWR, CCW, PUL, CW, x ≈ 133) | non conforme | MINEUR (004-A13) |
| R18 trait silk ≥ 0,15 | 238 / 248 traits < 0,15 (empreintes de bibliothèque, 0,12) | non conforme | MINEUR (004-C01, arbitrage A10) |
| R19 silk ≥ 0,15 des pastilles | 9 à 0,090–0,094 (F1, F2, D2 : contours de bibliothèque) | non conforme (JLC retire la silk sur cuivre nu [CHAR]) | MINEUR (004-C02) |
| R20 textes nom + BACNAT | « V1.0 NATBAC » + « 11.12.2026 » (B.Cu + B.SilkS, miroir OK) ; pas de « 004_Contrôleur_Direction V1 » | non conforme | MAJEUR (004-A12) |
| R21 texte cuivre 1,5 / 0,30 | 9 textes cuivre, tous h 1,5 t 0,30 | conforme | — |
| R22 points de test | 0 TP ; manquent GND, VDD, 12 V bus, A, B | non conforme | MAJEUR (004-A04, A11) |
| R23 terminaison esclave | R5 120 Ω directement A–B | non conforme | MAJEUR (004-A03, A07) |
| R24 brochage RJ12 | J9/J11/J1 conformes | conforme | — |
| R25 faces | 46 F.Cu | conforme | — |
| R26 contour | 1 rectangle fermé | conforme | — |
| R27 empilage | 2 couches, 1,6 mm | conforme | — |
| R28 TP 48 V | sans objet (pas de 48 V) ; TP 12 V proposé **après F2** (BUS_12V_F) | — | — |
| R29 masque | option de commande | à choisir à la commande | — |
| R30 trous M3 | 4 × NPTH 3,2 ; aucun cuivre d'un autre net à < 0,96 mm du bord du trou M3x4 (texte proposé) | à confirmer avec la tête de vis (Ø NON VÉRIFIÉ) | — |
| Règles du `.kicad_pro` plus fines que JLC (REGLES § 2) | `min_hole_clearance` 0,25, `min_hole_to_hole` 0,25, `min_text_height` 0,8, `min_text_thickness` 0,08, `min_silk_clearance` 0, `silk_line_width` 0,10 | « BLOQUANT au niveau de la règle » (REGLES § 2) ; défauts réels sur la carte : 0 trou, 6 textes, 9 silk | MAJEUR (004-A06/C03) |

---

## 4. Points du § 5 de la consigne

| Point (§ 5) | État mesuré le 16.12 | Action |
|---|---|---|
| Toutes : règles unifiées | 004 sans `.kicad_dru`, classe Default 0,20 | 004-A06, 004-C03 |
| Toutes : architecture | pas de `Documents\` (ARCHITECTURE.md) | créer `Documents\Gerber_JLC\DATE\`, `Implantation\`, `BOM\004_Liste_Composants.xlsx`, `Images\` à l'étape 5 |
| Toutes : Gerber JLC + implantation + BOM + rapport | rien n'existe | 004-A15, 004-A14 (étapes 5 et 7) |
| Toutes : easter eggs (≤ 3) | — | 004-A16 (3 propositions, § 8) |
| Toutes : panneau JLC | — | hors de cet audit (étape 5 bis) ; carte 100 × 54 rectangulaire, apte au V-cut |
| Toutes / 004 : vias 0,7/0,3 en gardant ≥ 1,0 mm | 45 × 0,6/0,3 ; à 0,7 : 14 nouvelles isolations < 0,30 ; plan : 13 vias déplacées de 0,05 à 0,269 mm + 1 via qui suit TX1, R06 = 0 après | 004-A08 |
| 004 : JP2 en série avec R5, même empreinte, ouvert | absent ; aucune place à < 4,78 mm de R5 (3 601 positions libres, toutes à droite de la diagonale RX1) | 004-A03 (schéma), 004-A07 (PCB : R5 déplacée, JP2 en (164,3 ; 78,9)) |
| 004 : nettoyer les 33 avertissements de sérigraphie | **fait par Nathanaël** : 11.12 = 19 silk_over_copper + 14 silk_overlap + 6 non-miroir ; 16.12 = 0 avec les règles du projet ; avec les règles JLC il en reste 9 silk_over_copper (contours de bibliothèque F1/F2/D2 à 0,09 mm des pastilles) + 6 textes h 0,9 | confirmer ; 004-C02, 004-A13 |
| 004 : texte « V1.0 NATBAC 11.12.2026 » → BACNAT | inchangé (B.Cu + B.SilkS) | 004-A12 |
| 004 : marqueur NC de U3.5 à effacer | présent (uuid f563926a…), cause de l'avertissement ERC `no_connect_connected` | 004-A02 |
| 004 : DRC JLC puis premier export Gerber | DRC JLC fait sur copie : 0 erreur, 15 avert. ; Gerber non fait (doit suivre les corrections) | 004-A15 |
| 004 : points de test du jeu minimal | 0 | 004-A04, 004-A11 |
| Ne pas faire : capteur d'angle, entrée analogique, ENA, fin de course, JP1 | respecté : aucune proposition | — |
| F1 150 mA = stock école | F1 sans code Farnell | stock école (§ 6) |

---

## 5. Décisions à reconsidérer (§ 6)

Seul le point 6.5 concerne la carte 004. Aucune modification de conception n'est proposée en A pour ce point.

### 6.5 — Prise d'origine « par la montée du courant en butée »

**FAITS (sources)**
- Le 004 ne mesure aucun courant : la netlist ne contient ni shunt ni entrée analogique utilisée ; les seules entrées venant du driver sont `ALARM +` (J4.1 → U3.8 RB0/INT0, R3 10 k) et `PEND +` (J4.2) (netlist, net « ALARM + » : J4.1, R3.1, U3.8).
- CL86T V4.1 (`CL86T-V41_Manual.pdf`, p. 3 du PDF, § 1) : « Over-voltage, over-current protections, **position following error** » ; « Closed loop or open loop control setting by SW6 ».
- Même manuel, p. 12 du PDF (page 10 du manuel), § 8, défaut n° 7 (7 clignotements) : « **Position following error** … b) Motor torque is not enough or motor speed is too high » ; puis : « When above protections are active, **the motor shaft will be free** or the red LED blinks. **Reset the drive by repowering it** ».
- Même manuel, p. 9 du PDF (page 7), § 6.2 : la sortie ALM+/ALM− change d'état « when over voltage or over current protection happens » (le texte ne cite pas explicitement l'erreur de suivi). Sortie ALM : 30 VDC / 100 mA max (p. 5).
- **Seuil de l'erreur de suivi : absent du manuel** → NON VÉRIFIÉ (ni en pas, ni en temps).
- Moteur 34E1K-85 (fiche StepperOnline, rendue et lue) : couple de maintien **8,50 N·m**, 6,00 A/phase, pas 1,8°, codeur 1000 PPR (4000 CPR).
- Réducteur : `liste_composants_v2.xlsx`, feuille « 5 Direction », ligne 4 : « EG34-G5 … Planetary Gearbox **Gear Ratio 5:1** » ; ligne 6 : 2 roues crantées de 46 dents, « la roue de la colonne est le miroir de celle du réducteur » → 46/46 = 1.

**Calcul** (légende : C_m couple moteur, i rapport du réducteur, k rapport des roues, η rendement, C_col couple sur la colonne)
1. C_col = C_m · i · k · η = 8,5 × 5 × 1 × η = **42,5 N·m** (η = 1) ; **38 N·m** si η = 0,9 (HYPOTHÈSE, rendement du EG34-G5 NON VÉRIFIÉ).
2. Résolution à la colonne : 1,8° / (5 × 1) = **0,36° par pas entier**.
- Couple de sortie admissible du réducteur EG34-G5 : NON VÉRIFIÉ (fiche absente) ; si sa valeur nominale est < 42,5 N·m, le réducteur est le maillon faible en butée.
- Courant de réglage du CL86T (sélecteur S1, « 2 out current settings ») : valeurs NON VÉRIFIÉES ; le couple en butée peut dépasser 8,5 N·m si le pic du driver (8 A max, p. 3) dépasse les 6 A nominaux du moteur (HYPOTHÈSE).

**Conclusion.** En boucle fermée (SW6 réglé ainsi), un blocage en butée produit une erreur de suivi. Le driver passe alors en défaut, **l'arbre devient libre** et le défaut ne s'efface **qu'en coupant l'alimentation du driver** (manuel p. 10). Or le 004 ne peut pas couper le driver : pas d'ENA ni de relais, par décision de Nathanaël. La « montée du courant » n'est pas observable par le 004 : seule ALM remonte, et le manuel ne garantit pas que l'erreur de suivi agit sur la sortie ALM. Avant ce défaut, la colonne reçoit jusqu'à ≈ 38–42,5 N·m, pendant une durée inconnue (seuil NON VÉRIFIÉ). Les butées logicielles dépendent de cette origine : une origine fausse décale tout le débattement.
**Classement : MAJEUR** (décision à reconsidérer). Il n'y a pas de modification de carte. Il faut valider au banc, avant de rouler : (a) ALM change-t-il d'état sur l'erreur de suivi ? Mesure ALM+ sur le TP ou sur J4.1 ; (b) le temps entre la butée et le défaut ; (c) la procédure de réarmement (coupure du 48 V du driver). Variante logicielle possible : prise d'origine lente avec courant réduit (S1) ou en boucle ouverte (SW6), selon le manuel ; elle reste à essayer.

---

## 6. BOM et Farnell (reconstruite depuis la netlist, 46 composants, 26 lignes)

Farnell : **5 codes, 0 vérifié, 0 faux, 5 NON VÉRIFIÉS**. Les 3 essais sur ch.farnell.com ont échoué le 16.12 (HTTP 403, puis 2 délais dépassés). Les autres composants n'ont pas de code dans le schéma. La 3e colonne de preuve reprend ce que disent les classeurs du projet (ce n'est pas une preuve Farnell).

| Réf. | Qté | Valeur | Empreinte | Fabricant / réf. | Code Farnell | Preuve | Statut |
|---|---|---|---|---|---|---|---|
| U5 | 1 | TSR 2-2450 | Alim_EPTM:TRACO_TSR-2_THT | Traco / TSR 2-2450 | 2848984 | bon_commande.xlsx « matériel commandé » l. 11 : « TSR 2-2450 : Convertisseur DC/DC … 5 V, 2 A », 10 commandés ; ch.farnell.com HTTP 403 | NON VÉRIFIÉ (accès refusé, 403) ; déjà acheté |
| U2 | 1 | MAX485EESA | MAX485EESA:21-0041B_8_MXM | Analog Devices (Maxim) / MAX485EESA+ | 2518832 (absent du schéma, champ MPN seul) | bon_commande l. 6 ; liste_v2 l. 5 : 10 commandés « 1 par module » | NON VÉRIFIÉ (accès refusé) ; déjà acheté |
| C7 | 1 | 22 µF 50 V | 00_Capacitor:CP_Elec_6.3x7.7 | NON VÉRIFIÉ | 9695915 | champ Farnell du schéma | NON VÉRIFIÉ (délai dépassé) |
| D2 | 1 | SMBJ15A | Alim_EPTM:D_SMB | NON VÉRIFIÉ | 7277733 | champ Farnell du schéma | NON VÉRIFIÉ (délai dépassé) |
| F2 | 1 | 500 mA (5×20) + 2 clips | Fuseholder_Clip-5x20mm_P15.00x5.00mm | NON VÉRIFIÉ | 3515970 | champ Farnell du schéma (fusible ou clip : NON VÉRIFIÉ) | NON VÉRIFIÉ (non essayé : arrêt après 3 essais) |
| F1 | 1 | 150 mA (5×20) + 2 clips | idem | — | — | consigne § 2 Achat | **stock école** |
| U3 | 1 | PIC18F45K22-I/PT (schéma : « -IP », faux) | TQFP-44_10x10mm_P0.8mm | Microchip | — | liste_v2 l. 4 « En stock — Possédé » | stock (dit par Nathanaël, liste v2) |
| Y1 | 1 | 20 MHz HC49-SD | Crystal_SMD_HC49-SD_HandSoldering | — | — | 001 : « STOCK » | HYPOTHÈSE stock (comme 001) – à confirmer |
| D1, D3–D7 | 6 | LED verte 1206 | LED_SMD_1206 | — | — | 001 : « STOCK » | HYPOTHÈSE stock |
| R9–R13 | 5 | 1 kΩ 0805 | R_0805 | — | — | 001 : « STOCK » | HYPOTHÈSE stock |
| R3, R4, R7, R8 | 4 | 10 kΩ 0805 | R_0805 | — | — | idem | HYPOTHÈSE stock |
| R1 / R2 / R5 / R6 | 1/1/1/1 | 100 Ω / 47 kΩ / 120 Ω / 470 Ω 0805 | R_0805 | — | — | idem | HYPOTHÈSE stock |
| C1, C2 | 2 | 22 pF 0805 | C_0805 | — | — | idem | HYPOTHÈSE stock |
| C3, C4, C5 | 3 | 100 nF 0805 | C_0805 | — | — | idem | HYPOTHÈSE stock |
| C6 | 1 | 10 µF (6,3 × 7,7) | CP_Elec_6.3x7.7 | — | — | aucune | NON COMMANDABLE (aucun code, pas déclaré stock) |
| J1, J9, J11 | 3 | RJ12 Amphenol 54601-x06 | RJ12_Amphenol_54601-x06_Horizontal | Amphenol | — | 001 : « STOCK » | HYPOTHÈSE stock |
| J2, J3, J4, J10 | 4 | bornier 2 pôles 5,08 | SCREW_1x02_P5.08mm_Horizontal | — | — | 001 : « STOCK » | HYPOTHÈSE stock |
| JP1 | 1 | barrette 1×3 2,54 + cavalier | PinHeader_1x03_P2.54mm_Vertical | — | — | aucune | NON VÉRIFIÉ |
| M3x1–M3x4 | 4 | entretoise M3×10 | Spacer_M3x10mm | — | — | aucune | NON VÉRIFIÉ (mécanique) |
| U4 | 1 | logo EPTM (sérigraphie) | LOGO_EPTM_15mm | — | — | — | pas d'achat |
| **à ajouter** JP2 | 1 | pont de soudure ouvert | Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm | — | — | cuivre du PCB | pas d'achat |
| **à ajouter** TP1–TP5 | 5 | points de test | TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm | — | — | selon le 001 (boucle ou pastille nue) | NON VÉRIFIÉ (boucle à acheter ?) |

---

## 7. Liste des corrections (dans l'ordre d'application conseillé)

Le plan complet du PCB (A07, A08, A09, A10, A11) a été appliqué **en mémoire** et vérifié (`audit_travail\plan_audit.json` → `plan_audit_resultat.json`). Résultat : 0 paire de cuivre < 0,30 mm hors teardrop, 0 R06, 0 trou-trou < 0,50, 0 recouvrement de courtyard, 0 extrémité libre. Il reste 1 contact de teardrop VDD ↔ C4.2 à 0,2949 mm, déjà présent ; KiCad le régénère et le DRC ne l'a pas signalé. Coordonnées en mm, repère du PCB (contour x 100–200, y 60–114).

### Schéma (puis « Mettre à jour le PCB depuis le schéma »)

**004-C04 · C · MINEUR · Projet (fp-lib-table)**
- Problème : l'empreinte de point de test `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` (R22) n'est dans aucune bibliothèque du 004. Le fp-lib-table contient 3 bibliothèques : lib_Alim_EPTM, lib_MAX485EESA, lib_V23079F1101B301.
- Solution : copier `lib_TestPoint` du projet 001 dans le dossier du 004 et l'ajouter au `fp-lib-table` avec `${KIPRJMOD}`. Comme sur le 001, cela se fait à la main (`A_FAIRE_A_LA_MAIN.md`).
- Option plus simple : aucune ; une empreinte standard TestPoint de KiCad casserait l'uniformité R22.
- Vérification : l'empreinte se charge dans KiCad.
- Si on ne corrige pas : A04 et A11 sont impossibles.

**004-A01 · A · MINEUR · Schéma (#PWR01, #PWR02)**
- Problème : l'ERC donne 2 erreurs `power_pin_not_driven` (VDD/+5V et GND). Aucune sortie d'alimentation n'est déclarée, car VDD arrive par la barrette JP1, qui est passive.
- Solution : ajouter 2 symboles `power:PWR_FLAG`.
  - #FLG01 sur le fil VDD `a8d2b5d6…` (35,56 → 24,13 ; 152,40), broche en (30,48 ; 152,40).
  - #FLG02 sur le net GND : broche sur celle de #PWR025 (49,53 ; 181,61), qui est le GND de U5. Prévoir un fil de 2,54 mm si les symboles se superposent.
- Option plus simple : déclarer la broche de sortie de U5 en « Power output ». Cela ne suffit pas : U5 alimente BUS_5V, pas VDD.
- Vérification : ERC à 0 erreur. netcompare reste à 0 différence (les PWR_FLAG sont neutralisés).
- Si on ne corrige pas : le critère de fin « ERC 0 erreur » échoue.

**004-A02 · A · MAJEUR · Schéma (U3.5)**
- Problème : un marqueur NC (uuid `f563926a-e526-47c0-a6f7-b409c6a62039`, en (105,41 ; 113,03)) est posé sur U3.5 RD7, alors que cette broche pilote LED_ALARM (R12, D6). Demande du 11.12.
- Solution : supprimer ce seul marqueur NC. Garder celui en (105,41 ; 118,11).
- Vérification : l'avertissement `no_connect_connected` disparaît. La netlist ne change pas (U3.5 et R12.1 restent dans LED_ALARM).
- Si on ne corrige pas : un avertissement ERC trompeur reste.

**004-A05 · A · MINEUR · Schéma/BOM (U3)**
- Problème : la valeur de U3 est « PIC18F45K22-IP » (référence du boîtier DIP-40) alors que l'empreinte est un TQFP-44.
- Solution : valeur → « PIC18F45K22-I/PT ».
- Vérification : la valeur est la même dans le PCB. netcompare compare les valeurs : mettre à jour le PCB.
- Si on ne corrige pas : risque de commander le mauvais boîtier.

**004-A03 · A · MAJEUR · Schéma (R5, JP2)**
- Problème : R5 120 Ω est branchée en permanence entre A et B. La règle R23 et la demande du 11.12 veulent 120 Ω en série avec un pont de soudure JP2 ouvert. Si le 004 n'est pas en bout de bus, sa terminaison s'ajoute à celle du maître et à celle du dernier esclave : 120/3 = 40 Ω, sous les 54 Ω de charge prévus par la norme RS-485 (valeur de la norme NON VÉRIFIÉE ce jour).
- Solution :
  - (1) Supprimer le fil `57f1cedb-…` (177,80 ; 87,63 → 88,90). La jonction (177,80 ; 88,90) garde 2 fils, et B reste continu entre U2 et le label B.
  - (2) Poser un label local `TERM_B` sur la broche 1 de R5 (177,80 ; 87,63).
  - (3) Ajouter JP2 = `Jumper:SolderJumper_2_Open` (valeur `SolderJumper_2_Open`), empreinte `Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm`, en (182,88 ; 93,98), dans la zone (176–192 ; 89–102) mesurée vide. Broche 1 → label `TERM_B`, broche 2 → label global `B`.
  - Nets obtenus : R5.1 = JP2.1 = `/TERM_B`, R5.2 = A, JP2.2 = B, comme sur le 002 (lu dans 002_Contrôleur_MOTEUR.kicad_pcb).
- Vérification : la netlist contient un net `/TERM_B` (R5.1, JP2.1) et B n'a plus R5.1.
- Si on ne corrige pas : la terminaison reste permanente ; risque de surcharge du bus si le 004 n'est pas en bout de ligne.

**004-A04 · A · MAJEUR · Schéma (TP1–TP5)**
- Problème : il n'y a aucun point de test (R22, demande du 11.12).
- Solution : ajouter 5 symboles de point de test, de même symbole et même empreinte que le 001 (`TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm`), dans la zone libre (184–192 ; 89–102), au pas de 2,54 mm.

| TP | Net | Valeur `${VALUE}` | Justification |
|---|---|---|---|
| TP1 | GND | GND | jeu minimal |
| TP2 | VDD | VDD | 5 V logique, jeu minimal |
| TP3 | BUS_12V_F | 12V | 12 V du bus, mesuré après F2 : une pointe qui glisse fait fondre F2 (500 mA) et non le fusible du maître |
| TP4 | A | A | jeu minimal |
| TP5 | B | B | jeu minimal |

  - Aucun TP sur OSC1/OSC2. Aucun TP supplémentaire : ALARM+ et PEND+ se mesurent déjà sur J4.
- Vérification : netcompare donne 0 différence après la mise à jour du PCB.

### Règles

**004-A06 · A · MAJEUR · Projet (`004_Contrôleur_Direction.kicad_dru`)**
- Problème : le projet n'a pas de fichier `.kicad_dru` ; le DRC du projet laisse passer 0,20 mm d'isolation et des vias 0,6/0,3 (R04, R05, R07).
- Solution : copier `COORD\scripts\audit_UNIFIE.kicad_dru` (règles U01 à U13) **sans modification** sous le nom `004_Contrôleur_Direction.kicad_dru`, avec fins de ligne LF. Ce fichier est déjà validé sur une copie du 004 : DRC sans erreur de syntaxe, 121 violations attendues avant corrections. Si le chef de projet adopte l'arbitrage A8 : U04 = 0,35 mm, ce qui donne 0 violation sur le 004 (§ 2).
- Vérification : après les corrections, le DRC charge le fichier et affiche les noms de règles « U0x » dans le rapport.
- Si on ne corrige pas : le DRC final ne contrôle pas les règles unifiées.

**004-C03 · C · MINEUR · `.kicad_pro` (Board Setup)**
- Problème : la classe Default vaut 0,20/0,20 avec via 0,6/0,3. Les contraintes `min_hole_clearance` 0,25, `min_hole_to_hole` 0,25, `min_text_height` 0,8, `min_text_thickness` 0,08, `min_silk_clearance` 0 et `silk_line_width` 0,10 sont plus fines que JLC.
- Solution : dans Board Setup, Default → piste 0,508, isolation 0,30, via 0,7/0,3 ; contraintes → 0,30 (ou 0,35), 0,50, 1,0, 0,15, 0,15, 0,15. Faire par le MCP si un outil le permet, sinon à la main.
- Vérification : les nouvelles pistes et vias se créent à 0,508 et 0,7/0,3.
- Si on ne corrige pas : chaque piste ou via ajoutée part avec de mauvaises valeurs par défaut.

### PCB

**004-A08 · A · MAJEUR · PCB (45 vias)**
- Problème : 45 vias en 0,6/0,3 (anneau 0,15). Passées à 0,7/0,3 sur place, elles créent 14 nouvelles isolations < 0,30 mm (min 0,200 mm, entre la via A et la via GND en (150,9 ; 80,5/81,4)).
- Solution : passer les 45 vias à 0,7/0,3 et déplacer les 13 vias de la table ci-dessous. Les extrémités de pistes posées sur chaque via suivent. Le déplacement maximal est 0,269 mm. Le trou-cuivre minimal après correction est 0,400 mm (≥ 0,35).
- Les 31 autres vias s'agrandissent sur place. Leurs isolations 0,296 sont couvertes par l'exception TQFP U12 (0,25), voir B02 ; leur R06 minimal est 1,046 mm, et 1,0 mm reste garanti après le plan (centre inchangé, le diamètre n'entre pas dans R06).
- Option plus simple : passer à 0,7/0,3 sans déplacer, avec une exception `.kicad_dru` à 0,20 mm. Refusée : 0,20 mm reste au-dessus de JLC (0,10) mais viole R07.
- Vérification : DRC unifié sans aucun `via_diameter`, `annular_width` ni `clearance` lié aux vias ; pcbcheck donne R05 = 45 × 0,7/0,3.
- Si on ne corrige pas : décision du 11.12 non faite ; anneau de 0,15 mm.

Table de chaque via (iso = isolation cuivre-cuivre minimale vers un autre net, zones GND exclues car re-remplies ; « DRC unifié 0,7 » = verdict du DRC KiCad avec les exceptions TQFP) :

| n° | uuid (8) | net | x ; y (mm) | iso 0,6 | iso 0,7 | objet le plus proche (0,7) | trou-cuivre 0,7 | DRC unifié 0,7 | action |
|---|---|---|---|---|---|---|---|---|---|
| 1 | f18bcab2 | GND | 150.90 ; 81.40 | 0.300 | 0.200 | via A 150.90,80.50 | 0.400 | violation | déplacer → (150.80 ; 81.35), 0.112 mm |
| 2 | 2e5ce9e7 | A | 150.90 ; 80.50 | 0.267 | 0.200 | via GND 150.90,81.40 | 0.400 | violation | déplacer → (151.15 ; 80.40), 0.269 mm |
| 3 | 8a52ad19 | A | 154.80 ; 81.20 | 0.265 | 0.215 | piste BUS_12V B.Cu 1,27 (x 156) | 0.415 | violation | déplacer → (154.70 ; 81.30), 0.141 mm |
| 4 | df2f680e | DIR | 154.80 ; 83.90 | 0.265 | 0.215 | piste BUS_12V B.Cu 1,27 (x 156) | 0.415 | violation | déplacer → (154.70 ; 84.00), 0.141 mm |
| 5 | 4c75f13d | LED_PEND | 125.40 ; 75.80 | 0.265 | 0.215 | piste VDD F.Cu 1,27 (x 124,2) | 0.415 | violation | déplacer → (125.45 ; 75.80), 0.050 mm |
| 6 | 86826366 | PEND + | 123.10 ; 75.30 | 0.266 | 0.216 | teardrop VDD F.Cu | 0.416 | violation | déplacer → (123.05 ; 75.30), 0.050 mm |
| 7 | 7dbf3fa0 | GND | 132.40 ; 86.20 | 0.294 | 0.244 | piste OSC2 B.Cu | 0.445 | violation | déplacer → (132.40 ; 86.15), 0.050 mm |
| 8 | 6d7705c5 | A | 148.70 ; 74.80 | 0.294 | 0.244 | piste PEND+ F.Cu | 0.445 | violation | déplacer → (148.65 ; 74.65), 0.158 mm |
| 9 | 7c003ec0 | A | 158.70 ; 79.20 | 0.294 | 0.244 | piste RX1 F.Cu | 0.445 | violation | déplacer → (158.65 ; 79.25), 0.071 mm |
| 10 | 3f99ddf9 | GND | 144.80 ; 71.00 | 0.300 | 0.250 | piste ALARM+ B.Cu | 0.450 | violation | déplacer → (144.85 ; 71.05), 0.071 mm |
| 11 | 42c40306 | GND | 144.80 ; 73.40 | 0.329 | 0.279 | teardrop PEND+ / via PEND+ | 0.479 | violation | déplacer → (144.75 ; 73.40), 0.050 mm |
| 12 | 6099285e | PEND + | 145.20 ; 72.50 | 0.385 | 0.285 | via GND 144.80,73.40 | 0.485 | violation | aucun déplacement (OK après le n° 11) |
| 13 | 0377e870 | GND | 125.10 ; 71.70 | 0.346 | 0.296 | piste VDD F.Cu | 0.496 | OK (U12) | agrandir sur place |
| 14 | aaa96002 | GND | 129.00 ; 69.20 | 0.346 | 0.296 | piste LED_PEND B.Cu | 0.496 | violation | déplacer → (129.00 ; 69.25), 0.050 mm |
| 15 | b0764d02 | GND | 144.80 ; 78.20 | 0.346 | 0.296 | piste DIR B.Cu | 0.496 | OK (U12) | agrandir sur place |
| 16 | c14882c2 | GND | 125.90 ; 83.10 | 0.346 | 0.296 | piste VDD F.Cu | 0.496 | OK (U12) | agrandir sur place |
| 17 | f892e8a7 | GND | 144.80 ; 75.80 | 0.346 | 0.296 | piste RX1 B.Cu | 0.496 | violation | déplacer → (144.80 ; 75.75), 0.050 mm |
| 18 | bde35a70 | ALARM + | 121.20 ; 70.20 | 0.346 | 0.296 | piste LED_PEND B.Cu | 0.496 | OK (U12) | agrandir sur place |
| 19 | 748f51df | LED_CCW | 128.90 ; 75.30 | 0.346 | 0.296 | piste TX1 B.Cu | 0.496 | OK (U12) | agrandir sur place |
| 20 | 8d9d8088 | DIR | 127.40 ; 75.30 | 0.346 | 0.296 | piste TX1 B.Cu | 0.496 | OK (U12) | agrandir sur place |
| 21 | db968424 | DIRECTION | 134.30 ; 80.00 | 0.346 | 0.296 | piste DIR B.Cu | 0.496 | OK (U12) | agrandir sur place |
| 22 | a63b5c18 | TX1 | 132.40 ; 74.40 | 0.346 | 0.296 | piste LED_CCW B.Cu | 0.496 | OK (U12) | agrandir sur place |
| 23 | 55278bab | B | 154.50 ; 80.20 | 0.355 | 0.305 | teardrop A F.Cu | 0.505 | OK | agrandir sur place |
| 24 | dd451d91 | GND | 144.80 ; 68.60 | 0.365 | 0.315 | piste ALARM+ B.Cu | 0.515 | OK | agrandir sur place |
| 25 | 8b8f17d7 | DB1 | 116.10 ; 78.40 | 0.389 | 0.339 | piste DB0 F.Cu | 0.539 | OK | agrandir sur place |
| 26 | c84af254 | RX1 | 134.30 ; 73.50 | 0.446 | 0.396 | piste PEND+ B.Cu | 0.596 | OK | agrandir sur place |
| 27 | 5c2cc08e | LED_PEND | 134.30 ; 69.20 | 0.446 | 0.396 | piste ALARM+ B.Cu | 0.596 | OK | agrandir sur place |
| 28 | 6b74de40 | DB0 | 116.10 ; 79.70 | 0.446 | 0.396 | piste RESET F.Cu | 0.596 | OK | agrandir sur place |
| 29 | e01c0f00 | PULSE - | 132.50 ; 81.60 | 0.446 | 0.396 | piste TX1 B.Cu | 0.596 | OK | agrandir sur place |
| 30 | 378c7dcd | DIR | 145.50 ; 79.10 | 0.540 | 0.440 | via GND 144.80,78.20 | 0.640 | OK | agrandir sur place |
| 31 | ce75058b | GND | 144.90 ; 88.30 | 0.507 | 0.457 | piste DIRECTION B.Cu | 0.657 | OK | agrandir sur place |
| 32 | 67540de8 | OSC1 | 129.90 ; 86.50 | 0.577 | 0.527 | piste OSC2 B.Cu | 0.727 | OK | agrandir sur place |
| 33 | 61d2aace | RX1 | 145.70 ; 76.70 | 0.673 | 0.573 | via GND 144.80,75.80 | 0.773 | OK | agrandir sur place |
| 34 | 674cdb99 | TX1 | 134.60 ; 82.00 | 0.648 | 0.598 | piste PULSE- B.Cu | 0.798 | OK | suit TX1 (A10) → (134.60 ; 82.05) |
| 35 | d2c51a32 | LED_CCW | 134.30 ; 75.30 | 0.719 | 0.669 | piste RX1 B.Cu | 0.869 | OK | agrandir sur place |
| 36 | f4050dcd | OSC2 | 128.10 ; 83.10 | 0.750 | 0.700 | pastille U3.32 | 0.900 | OK | agrandir sur place |
| 37 | ca568e8b | GND | 159.40 ; 109.80 | 0.837 | 0.786 | pastille C6.1 VDD | 0.987 | OK | agrandir sur place |
| 38 | 384bb3fb | GND | 144.80 ; 80.60 | 0.846 | 0.796 | piste TX1 F.Cu | 0.996 | OK | agrandir sur place |
| 39 | ed3eef66 | GND | 152.70 ; 84.50 | 0.865 | 0.815 | piste VDD F.Cu 1,27 | 1.015 | OK | agrandir sur place |
| 40 | 57f17cfc | RESET | 112.80 ; 69.60 | 0.965 | 0.915 | piste VDD F.Cu 1,27 | 1.115 | OK | agrandir sur place |
| 41 | bc879fd4 | OSC2 | 134.80 ; 89.80 | 1.045 | 0.995 | piste VDD F.Cu 1,27 | 1.195 | OK | agrandir sur place |
| 42 | b6a33d94 | GND | 165.00 ; 83.70 | 1.520 | 1.470 | pastille R8.1 DIR | 1.670 | OK | agrandir sur place |
| 43 | 13bef6f1 | GND | 168.70 ; 100.90 | 2.365 | 2.315 | piste VDD F.Cu 1,27 | 2.515 | OK | agrandir sur place |
| 44 | 107ad51f | GND | 176.70 ; 100.20 | 2.973 | 2.923 | pastille D2.1 BUS_12V_F | 3.123 | OK | agrandir sur place |
| 45 | d3d03fa0 | OSC1 | 128.10 ; 94.50 | 3.465 | 3.415 | piste VDD F.Cu 1,27 | 3.615 | OK | agrandir sur place |

Calcul : iso_0,7 = iso_0,6 − 0,05 mm (le rayon passe de 0,30 à 0,35 mm), sauf quand l'objet le plus proche est une autre via qui grossit aussi (n° 1, 2 et 12 : −0,10 mm). Table complète, uuid en entier : `audit_travail\table_vias.md`. Pistes qui suivent : liste nominative dans `audit_travail\iso_paires_vias07_drc.json` (clé `pistes_a_suivre`).

**004-A07 · A · MAJEUR · PCB (R5, JP2, pistes A/B/TERM_B)**
- Problème : il n'y a pas de place pour JP2 près de R5 (156 ; 78,5). La recherche exacte (gabarit JP2, isolation 0,30, R06, courtyards, vias à 0,7) trouve 3 601 positions conformes dans la fenêtre (150–168 ; 74,6–86), mais la plus proche est à 4,78 mm de R5, en (160,6 ; 77,2), derrière la diagonale RX1. De plus, la pastille R5.1 recouvre le nœud en T de B en (154,5 ; 78,5) : R5.1 ne peut pas changer de net sur place.
- Solution (plan vérifié) : R5 et JP2 vont dans la zone libre F.Cu/B.Cu (161–172 ; 76,4–81), entre la piste PEND+ (y 75,8) et R7/R8.
  1. Segment B `7dbe48dd…` : (155,0 ; 78,5)–(153,6 ; 78,5) → (154,5 ; 78,5)–(153,6 ; 78,5).
  2. Supprimer le segment A `8f23662c…` (157,0 ; 78,5→79,0).
  3. Segment A `d4268d69…` : (157,0 ; 79,0)–(154,8 ; 81,2) → (156,8 ; 79,2)–(154,7 ; 81,3). Il se termine sur le T de `7c8ac45f` et suit la via n° 3.
  4. R5 : (156,0 ; 78,5 ; 0°) → (167,8 ; 80,2 ; 0°). Nets : R5.1 = /TERM_B en (166,8 ; 80,2), R5.2 = A en (168,8 ; 80,2).
  5. Ajouter JP2 (`Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm`, F.Cu) en (164,3 ; 78,9), angle 90°. JP2.2 = B en haut (164,3 ; 78,25), JP2.1 = /TERM_B en bas (164,3 ; 79,55). Courtyard (163,05–165,55 ; 77,25–80,55).
  6. Pistes 0,508 mm et via à créer :
     - B.Cu B (161,9 ; 71,5)→(161,9 ; 77,6). Elle part en T de la piste B y 71,5 et passe entre les courtyards de J9 (x ≤ 160,03) et de J11 (x ≥ 162,21).
     - Via B 0,7/0,3 en (161,9 ; 77,6).
     - F.Cu B (161,9 ; 77,6)→(167,6 ; 77,6), jusqu'au centre de TP_B.
     - F.Cu B (164,3 ; 77,6)→(164,3 ; 78,25), vers JP2.2.
     - F.Cu /TERM_B (164,3 ; 79,55)→(164,95 ; 80,2)→(166,8 ; 80,2).
     - B.Cu A (163,2 ; 79,2)→(164,2 ; 80,2)→(171,3 ; 80,2). Elle part du coin existant des pistes A `0c7e87bd`/`270ae20b` et va jusqu'à TP_A.
     - F.Cu A (168,8 ; 80,2)→(171,3 ; 80,2), de R5.2 à TP_A.
- Compromis : R5 s'éloigne de 11,8 mm. La boucle A–R5–JP2–B s'allonge d'environ 30 mm de piste. C'est négligeable aux débits RS-485 du projet (débit NON VÉRIFIÉ, mais un tronçon de quelques cm reste très inférieur à la longueur d'onde à quelques centaines de kbit/s ; HYPOTHÈSE).
- Option plus simple : JP2 en série du côté A. Elle demande aussi de retirer le nœud A de la pastille R5.2 (diagonale `d4268d69`) ; elle n'est pas plus courte et elle diverge du 002.
- Vérification : netcompare = 0 ; DRC unifié sans `clearance` près de (161–172 ; 76–81) ; JP2 ouvert : résistance A–B à l'ohmmètre > 10 kΩ (carte non alimentée, MAX485 seul) ; JP2 fermé : ≈ 120 Ω.
- Si on ne corrige pas : voir A03.

**004-A09 · A · MINEUR · PCB (pistes B sous J9/J11, DB0 sous J1)**
- Problème : 5 segments à 0,508 mm passent entre deux rangées de broches RJ12 (rangées à ± 1,27 mm, pastilles Ø 1,52). Isolations : B = 0,256 mm (J9.1, J9.2, J9.3, J11.6), DB0 = 0,286 / 0,291 mm (J1.5). R07 demande 0,30 mm. La largeur maximale compatible avec 0,30 mm est 2 × (1,27 − 0,76 − 0,30) = 0,42 mm.
- Solution : passer à 0,40 mm les segments `abff9094` (153,5→167,1 ; 71,5), `b95213d6`, `9809010e`, `20dc8720` et `f6ba2df5`. Gain de 0,054 mm : B = 0,310 et DB0 = 0,340 / 0,345. Il faut une **dérogation nommée à R01/R02** (0,40 ≥ 0,381 mais hors du pied du TQFP), à décider par Nathanaël (Q2). La capacité IPC reste ≈ 1,2 A pour des signaux de quelques mA.
- Option plus simple : garder 0,508 et ajouter une règle `.kicad_dru` « piste entre broches RJ12 : 0,25 mm » (2,5 × le minimum JLC). Plus robuste mécaniquement, mais elle assouplit R07.
- Vérification : DRC sans `clearance` près de J1/J9/J11.
- Si on ne corrige pas : 5 isolations à 0,256–0,291 mm, sans risque de fabrication (JLC : 0,10 mm).

**004-A10 · A · MINEUR · PCB (TX1, DIRECTION/PULSE-, RX1, GND près de C3)**
- Problème : 7 isolations entre 0,271 et 0,298 mm (n° 6, 10–12, 15, 16 du § 2.1).
- Solution : décaler les segments sur la même droite pour garder les angles. Valeurs avant → après :
  - TX1 : `dd06f6b3` y 82,00 → 82,05 ; `cec91b20` début (146,2 ; 82,0) → (146,2 ; 82,05) ; via `674cdb99` (134,6 ; 82,0) → (134,6 ; 82,05). Isolation à D3 : 0,271 → 0,321.
  - DIRECTION : `6021bebf` (146,8 ; 88,7)–(189,2 ; 88,7) → (146,85 ; 88,75)–(189,15 ; 88,75) ; `0acecdbb` fin → (146,85 ; 88,75) ; `960c5d24` début → (189,15 ; 88,75).
  - PULSE- : `2412f028` (140,4 ; 89,5)–(192,8 ; 89,5) → (140,5 ; 89,6)–(192,8 ; 89,6) ; `f2b0bb43` fin → (140,5 ; 89,6). Isolations F2 : 0,296 → 0,346 ; DIRECTION/PULSE- : 0,292 → 0,342.
  - RX1 : `0c16e5e3` (148,2 ; 76,7)–(157,4 ; 76,7) → (148,25 ; 76,65)–(157,35 ; 76,65) ; `b8609ded` fin → (148,25 ; 76,65) ; `3247c1ea` début → (157,35 ; 76,65). Isolation à VDD : 0,292 → 0,342 ; à PEND+ : 0,392 → 0,342.
  - GND : `529254cc` début et `33b19d2b` fin (125,8 ; 87,7) → (125,85 ; 87,7). Isolation à VDD : 0,298 → 0,348.
- Vérification : DRC unifié = 0 `clearance`.
- Si on ne corrige pas : 7 écarts de 0,002 à 0,029 mm.

**004-A11 · A · MAJEUR · PCB (TP1–TP5)**
- Problème : 0 point de test.
- Solution (positions vérifiées, étiquette `${VALUE}` à +3,9 mm à droite, en F.Cu + F.SilkS) :

| TP | Position (mm) | Connexion |
|---|---|---|
| TP_B | (167,6 ; 77,6) | bout de la piste B de A07 ; 1,84 mm de l'axe de la diagonale A en B.Cu, soit 0,48 mm de cuivre à cuivre |
| TP_A | (171,3 ; 80,2) | bout de la piste A B.Cu de A07 et de la piste depuis R5.2 |
| TP_GND | (171,0 ; 83,6) | zone GND F.Cu/B.Cu, connexion pleine |
| TP_12V | (176,5 ; 87,0) | nouvelle piste F.Cu BUS_12V_F de **1,27 mm** (R03a) (171,0 ; 87,0)→(176,5 ; 87,0), depuis F2.2 ; pastille à 0,40 mm de la piste DIRECTION décalée (B.Cu) |
| TP_VDD | (148,2 ; 104,0) | posé sur la piste VDD 1,27 mm `2314c940` (x 148,2) |

  - TP_12V est à 8,6 mm de TP_A (≥ 5 mm entre le 12 V et le bus) ; TP_GND est voisin de A, ce qui est sans danger.
  - Étiquettes à 1,4 mm de hauteur (estimation 5,0 × 1,8 mm pour 3 caractères).
- Vérification : DRC sans erreur, silk sans recouvrement, chaque TP sur son net.
- Si on ne corrige pas : demande du 11.12 non faite ; pas de mesure au banc.

**004-A12 · A · MAJEUR · PCB (textes B.Cu + B.SilkS)**
- Problème : le texte « V1.0 NATBAC » est faux (il faut BACNAT) et le nom « 004_Contrôleur_Direction V1 » manque (R20).
- Solution, en B.Cu **et** B.SilkS superposés, miroir, h 1,5, trait 0,30 :
  - « DIRECTION » (B.Cu `e434a957…` + jumeau B.SilkS) → « 004_Contrôleur_Direction V1 » en (175,4 ; 106,5). Zone (157,8–193,0 ; 105,6–107,4) mesurée libre en B.Cu, au plus près 0,96 mm de M3x4.
  - « V1.0 NATBAC » (`bf13c115…` + jumeau) → « BACNAT - JJ.MM.AAAA » en (176,0 ; 109,9). Zone (165–187 ; 109,0–110,8) libre à 5,3 mm.
  - Supprimer « 11.12.2026 » (`86bfed0d…` + jumeau B.SilkS).
- **Date proposée** : celle de l'enregistrement de la version corrigée (le jour de la session MCP), car la carte change (JP2, 5 TP, 45 vias). Sur le 001 et le 002, la date suit la date de conception. Alternative : garder 11.12.2026, date de la dernière modification de Nathanaël (Q1).
- Si la largeur dépasse la zone (≈ 34 mm estimés pour 27 caractères) : h 1,2 / trait 0,25, ce qui reste ≥ JLC 1,0 / 0,15.
- Vérification : pcbcheck donne BACNAT = True, NATBAC = False, nom présent, jumeaux à 0 mm, miroir.
- Si on ne corrige pas : identification fausse de la carte.

**004-A13 · A · MINEUR · PCB (F.SilkS)**
- Problème : 6 textes de sérigraphie font 0,9 mm de haut, sous le minimum JLC de 1,0 mm (R17) : ALARM (132,78 ; 73,4), PEND (133,11 ; 71,0), PWR (133,48 ; 68,6), CCW (133,48 ; 75,8), PUL (133,48 ; 80,6), CW (133,93 ; 78,2).
- Solution : hauteur 0,9 → 1,0 mm, trait 0,15 inchangé. Pas des lignes : 2,4 mm.
- Vérification : DRC JLC sans `text_height`.
- Si on ne corrige pas : caractères peut-être illisibles selon JLC [CAP].

**004-C01 · C · MINEUR · Empreintes de bibliothèque**
- Problème : 238 des 248 traits de sérigraphie font < 0,15 mm (0,12 mm dans les bibliothèques KiCad).
- Solution : selon l'arbitrage A10, soit l'option JLC sérigraphie « haute précision », soit modifier les empreintes à la main.
- Si on ne corrige pas : traits fins, peut-être irréguliers.

**004-C02 · C · MINEUR · Empreintes F1, F2, D2**
- Problème : 9 contours de sérigraphie sont à 0,090–0,094 mm des pastilles (R19 : 0,15).
- Solution : éditer les contours dans les empreintes, ou accepter que JLC les tronque (sérigraphie retirée sur le cuivre nu [CHAR]).
- Si on ne corrige pas : contours rognés, sans effet électrique.

**004-A16 · A · INFO · Easter eggs** : voir § 8, à appliquer en dernier, avec un DRC et netcompare avant et après.

**004-A15 · A · MAJEUR · Fabrication**
- Problème : il n'existe pas de Gerber JLC (demande du 11.12).
- Solution : après toutes les corrections, re-remplir les zones, lancer le DRC unifié et JLC (0 erreur), puis exporter les Gerber et le perçage selon [K9] dans `Documents\Gerber_JLC\DATE\`. Nombre de trous attendu : 46 vias + 45 PTH (40 + 5 TP) + 10 NPTH = **101**.
- Vérification : critères de l'étape 5.

**004-A14 · A · MAJEUR · BOM**
- Problème : aucune BOM pour le 004 ; 5 codes Farnell non vérifiés (accès refusé) ; 15 lignes sans code.
- Solution : créer `Documents\BOM\004_Liste_Composants.xlsx` à partir du § 6, revérifier les 5 codes sur ch.farnell.com depuis un navigateur, et faire confirmer par Nathanaël le « stock » des passifs, des RJ12 et des borniers (Q3).
- Si on ne corrige pas : composants non commandables (C6, JP1, entretoises).

### Propositions non appliquées (B)

**004-B01 · B · MINEUR · PCB** : 4 segments de 0,508 mm arrivent sur J3/J4 (PULSE- 52,4 mm, DIRECTION 5,4 mm, ALARM+ 10,6 mm, PEND+ 3,8 mm). Ce sont des signaux de bornier de quelques mA (ALM 100 mA max, manuel CL86T p. 5). Les élargir à 1,27 mm serait purement mécanique. Arbitrage A4 : classe B, non appliqué. Si on ne corrige pas : aucun risque (0,508 mm ≈ 1,5 A selon IPC).

**004-B02 · B · INFO · PCB** : lecture stricte de R08, où l'exception de 0,25 mm ne vaut qu'au pied du TQFP (courtyard + 0,5 mm). 5 vias de plus seraient en défaut à 0,296 mm : TX1 (132,4 ; 74,4) → (132,2 ; 74,4) ; GND (144,8 ; 78,2) → (144,8 ; 78,15) ; DIRECTION (134,3 ; 80,0) → (134,3 ; 80,05) ; ALARM+ (121,2 ; 70,2) → (121,25 ; 70,2) ; GND (125,1 ; 71,7) sans position trouvée dans un rayon de 0,6 mm (re-routage local). Source : `iso_paires_vias07_strict.json`. Cause : la règle U12 `intersectsCourtyard('U3')` exempte toute la piste dès qu'elle touche le courtyard.

**004-B03 · B · INFO · Règles** : R11 à 0,35 mm (arbitrage A8) donne 0 violation sur le 004, avant et après les vias 0,7 ; la valeur minimale est 0,400 mm.

---

## 8. Easter eggs proposés (3, à appliquer en dernier)

Les trois vont sur la face arrière, zone mesurée (101,5–117,0 ; 87,0–97,2). Cette zone n'a aucune empreinte sur l'autre face (courtyards J1 jusqu'à y 83,71, J10 à partir de y 102,19, R1 jusqu'à 84,45, U3 à partir de x 118,3). Elle n'a ni pastille ni via de la face B à moins de 3,8 mm, ne contient aucun texte requis et la carte n'a pas de 48 V. Calque **B.SilkS**, miroir, sans net, hauteur 1,2 mm, trait 0,20 mm (≥ JLC 1,0 / 0,15).

| n° | Contenu | Centre (mm) | Zone libre mesurée | Distance au cuivre B le plus proche | Justification |
|---|---|---|---|---|---|
| E1 | « 1 pas = 0,36° » | (109,25 ; 88,1) | 15,5 × 2,2 | 3,80 mm (pastille J1) | 1,8° / 5 (fiche 34E1K-85 et EG34-G5 5:1, roues 46/46) |
| E2 | « JP2 = fin de bus » | (109,25 ; 92,1) | 15,5 × 2,2 | 7,80 mm | rappelle quand fermer le pont |
| E3 | « Tout droit ! » | (109,25 ; 96,1) | 15,5 × 2,2 | 9,40 mm (pastille J10.1) | clin d'œil à la direction du kart |

Largeur estimée : 13 à 17 caractères × 1,2 × 0,9 ≈ 14–18 mm. E2 peut déborder : dans ce cas, réduire à h 1,0 ou raccourcir en « JP2 : fin bus ». À vérifier par le DRC et un rendu. Critère : netcompare donne 0 différence et le DRC est identique (même nombre, mêmes types) avant et après.

---

## 9. Matrice de couverture

| Méthode | Critère | Résultat | Confiance | Ce qui n'a PAS été vérifié |
|---|---|---|---|---|
| netcompare.py (kicad-cli 10.0.8) | schéma ↔ PCB | 0 différence | haute | — |
| pcbcheck.py | R01–R27 | 106 violations (identique à la base) | haute | textes cuivre : rectangles estimés |
| DRC KiCad (projet, JLC, UNIFIÉ, A8 0,35, vias 0,7) | erreurs/avert. | 0 / 15 / 121 / 0 trou-cuivre / 30 clearance | haute | aucun DRC n'a été lancé sur le plan corrigé (impossible sans éditer le PCB) |
| 004_iso_paires.py (toutes paires) | isolation 0,30 avec exceptions TQFP | 23 paires (16 DRC) ; recalcul = valeur KiCad à 0,000 mm près | haute | zones GND (re-remplies) ; textes |
| 004_plan_valide.py + test de mutation | plan complet en mémoire | 0 défaut cuivre, R06, trou-trou, courtyards, extrémités | moyenne-haute | silk des nouvelles empreintes ; textes BACNAT et easter eggs (rectangles estimés) ; teardrops régénérés ; rectangles englobants pour les courtyards |
| 004_zones_libres.py | place de JP2 près de R5 | aucune à < 4,78 mm | haute | — |
| Lecture du schéma (objets, netlist) | NC U3.5, PWR_FLAG, R5 | causes ERC identifiées | haute | rendu visuel du schéma non regardé par cet agent (PNG du 1er agent disponibles) |
| Manuel CL86T, fiche 34E1K | § 6.5 | erreur de suivi → arbre libre, reset par coupure ; 8,5 N·m | haute (texte cité) | seuil d'erreur de suivi ; ALM sur erreur de suivi ; rendement et couple admissible du EG34-G5 |
| Farnell | 5 codes | 0 vérifié (403 / délai) | — | tous les codes |
| Sérigraphie 11.12 → 16.12 | corrections de Nathanaël | 39 → 0 (règles du projet) ; 15 avert. selon JLC | haute | — |

---

## 10. Questions pour Nathanaël

1. Date du texte « BACNAT - JJ.MM.AAAA » du 004 : celle de la version corrigée (proposé), ou 11.12.2026 ?
2. Pistes B (sous J9/J11) et DB0 (sous J1) : réduire 5 segments à 0,40 mm (dérogation à R01/R02, isolation 0,31 mm), ou garder 0,508 avec une exception « RJ12 » à 0,25 mm dans le `.kicad_dru` ?
3. Les passifs 0805/1206, le quartz, les RJ12, les borniers et JP1 du 004 sont-ils « STOCK » comme sur le 001 ? C6 10 µF et les entretoises M3 n'ont aucune source.
4. R5 et JP2 partent dans la zone libre (164–169 ; 78–81), à 12 mm de l'ancienne R5 : d'accord ?
5. Prise d'origine : avez-vous vérifié au banc que l'ALM du CL86T change d'état sur une erreur de suivi, et comment le driver sera-t-il réarmé (coupure de son alimentation) ? Quel est le couple admissible du réducteur EG34-G5 ?
