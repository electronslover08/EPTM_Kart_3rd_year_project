# Audit de la carte 002_Contrôleur_MOTEUR — 2026-12-16

## 0. En-tête

| Champ | Valeur |
|---|---|
| Carte | 002_Contrôleur_MOTEUR (`CE\002_Contrôleur_MOTEUR\Projet KICAD 10.0\002_Contrôleur_MOTEUR\`) |
| Date | 16.12.2026 (rédaction terminée vers 15:50) |
| Phase | AUDIT, lecture seule. MCP KiCad absent : rien n'est corrigé aujourd'hui, ce document est le plan de corrections. |
| Modèle de l'agent | Claude Opus 5.5 (`claude-opus-5-5`), 2e agent d'audit. Il reprend le travail du 1er agent, interrompu par la limite d'usage vers 11:28. |
| Fichiers de travail | `COORD\002\audit_travail\` ; script ajouté : `COORD\scripts\002_vias_nets.py` |

**Fichiers lus** (RACINE = `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET`)

| Fichier | Octets | Date |
|---|---|---|
| `_agents_pcb_2026-12-11\PROMPT_PRINCIPAL_v2_2026-12-15.md` | 30 254 | 16.12.2026 10:33 |
| `coordination\REGLES_UNIFIEES.md` / `ARCHITECTURE.md` / `CHOIX_MODELES.md` | 19 738 / 4 119 / 5 447 | 16.12.2026 10:31–10:50 |
| `002_…\idées\idees.md` | 1 712 | 03.12.2026 11:24 |
| `Rapport_002_Controleur_MOTEUR_schema.pdf` / `_schema_PCB.pdf` / `_schema_PCB_2026-12-09.pdf` (lus par leur texte extrait, `audit_travail\pdf_txt\`) | 1 232 187 / 2 112 977 / 5 884 570 | 03.12 14:06 / 10.12 08:45 / 10.12 08:45 |
| `002_Contrôleur_MOTEUR.kicad_pcb` | 1 160 127 | 10.12.2026 08:26 |
| `002_Contrôleur_MOTEUR.kicad_sch` / `Relais.kicad_sch` | 226 359 / 126 690 | 09.12.2026 15:57 |
| `002_Contrôleur_MOTEUR.kicad_pro` / `.kicad_dru` / `fp-lib-table` | 19 223 / 2 058 / 428 | 09.12 10:39 / 04.12 14:24 / 03.12 08:29 |
| `coordination\002\base_2026-12-16\*` (erc, drc, drc_JLC, drc_UNIFIE, netlist.net 105 927, pcbcheck, stats) | — | 16.12.2026 10:21–10:49 |
| `doc\datasheets\2340365.pdf` (Omron G6S, K093-E1-11) | 1 906 832 | 27.11.2026 |
| `doc\datasheets\18f45k22.pdf` (DS40001412G) | 5 839 368 | 25.08.2025 |
| `doc\datasheets\controlleur_motor_DSH600.pdf` | 265 584 | 25.11.2026 |
| `doc\anciens projets\SIDLAU_Karting_électrique_v1\PDF\Datasheet_contrôleur_BAC0501.pdf` | 738 285 | 02.12.2015 |
| Travaux du 1er agent : `analyse_geo_final.json/.txt` (63 256), `bom_sources.txt` (47 406, lecture openpyxl de la BOM du 001, de `liste_composants_v2.xlsx` et de `bon_commande.xlsx`), `bom_002_reconstruite.csv`, `netlist_lisible.txt`, `drc_trou035\`, `drc_mutation060\`, `exports\propositions_F.png` | — | 16.12.2026 10:52–11:28 |

**Commandes exécutées par moi (2e agent)**

1. `Get-FileHash` (SHA-256) de la copie de travail contre l'original pour `.kicad_pcb`, les 2 `.kicad_sch`, `.kicad_pro` et `.kicad_dru` : 5 fichiers sur 5 identiques. La copie représente donc bien le fichier du 10.12 08:26.
2. `python netcompare.py --pcb copie\002_Contrôleur_MOTEUR.kicad_pcb --sch copie\002_Contrôleur_MOTEUR.kicad_sch --kicad-cli …\kicad-cli.exe --json audit_travail\netcompare_agent2.json --strict` : **0 différence**, code de sortie 0.
3. `python pcbcheck.py --pcb copie\… --rules scripts\regles_unifiees.json --card 002 --json audit_travail\pcbcheck_agent2.json` : 55 violations, identiques à `base_2026-12-16\pcbcheck.txt`.
4. `kicad-cli pcb drc --help`, puis `kicad-cli pcb drc --format json --severity-all --refill-zones --schematic-parity --units mm -o audit_travail\drc_trou035\drc_trou035_verif_agent2.json audit_travail\drc_trou035\002_Contrôleur_MOTEUR.kicad_pcb` (sous-copie du 1er agent : `.kicad_dru` unifié avec trou–cuivre **0,35 mm**). Résultat : 11 violations (9 `silk_over_copper` et 2 `text_height`), 0 `hole_clearance`, 0 pastille non connectée, 0 écart de parité. Le hash du `.kicad_pcb` de la sous-copie est le même avant et après (pas de `--save-board`).
5. `COORD\scripts\002_vias_nets.py` (nouveau) : `py_compile` (code 0), `python -m pyflakes` (code 0, aucun message), puis exécution sur la copie : vias, largeurs et zones par net, textes cuivre.
6. Python de KiCad, `-I` (pymupdf) : extraction des pages 1 à 3 de `2340365.pdf`, de la page 537 de `18f45k22.pdf`, des 6 pages de `Datasheet_contrôleur_BAC0501.pdf` (→ `pdf_txt\BAC0501.txt`) et d'un PDF Golden Motor téléchargé (3KW, 20 p.).
7. Web : 4 recherches (BAC-0501 / Miromax / Golden Motor). 3 lectures de pages : goldenmotor.bike → HTTP 429 ; freshdesk Golden Motor → page de connexion, abandonné ; PDF Infineon (guide Golden Motor 3KW) → lu. Farnell : 3 essais, tous refusés (voir § 6).

Le 1er agent avait déjà relancé ERC et DRC (`erc_relance.rpt` : 0 erreur, 7 avertissements ; `drc_projet_relance.rpt` : 0 violation). Il avait aussi fait la sous-copie à 0,35 mm, la mutation à 0,60 mm (`drc_mut060.json` : 62 `hole_clearance`, ce qui prouve que la règle est bien évaluée), l'analyse géométrique des vias, des points de test, des zones libres et des trous M3 (`002_analyse_geo.py`), et la BOM brute. Je les réutilise et je les ai vérifiés par sondage (§ 9).

---

## 1. Verdict

**1 BLOQUANT · 3 MAJEUR · 6 MINEUR · 10 INFO.**
**La carte ne peut pas être commandée en l'état.** Le cuivre lui-même passe les minimums JLC : 0 erreur et 11 avertissements de sérigraphie. Mais cinq choses bloquent :
- les règles du projet sont plus fines que JLC (BLOQUANT au sens de REGLES_UNIFIEES § 2) ;
- les points de test demandés le 11.12 manquent (0 sur 16) ;
- il n'y a ni BOM ni codes Farnell vérifiés : 8 codes sur 8 non vérifiés, et environ 20 lignes n'ont aucun code ;
- il n'existe aucun Gerber JLC ni plan d'implantation ;
- 25 vias sont à moins de 1,0 mm d'une pastille d'un autre net.

---

## 2. FAITS vérifiés et mesures clés

| Mesure | Valeur | Source |
|---|---|---|
| Contour | rectangle 74,00 × 82,00 mm (x 100–174, y 70–152), 1 primitive `rect` | pcbcheck_agent2.json |
| Couches, épaisseur | F.Cu + B.Cu, 1,6 mm | pcbcheck ; stats.json |
| Empreintes | 50, toutes en F (33 CMS, 16 traversantes, 1 logo), soit 0,824 / cm² ; 195 pastilles | pcbcheck ; stats.json |
| Netlist schéma ↔ PCB | 50 composants / 50 empreintes, 73 nets, **0 différence** | netcompare_agent2.json |
| ERC | 0 erreur, 7 avertissements : 1 `multiple_net_names` (VDD / +5V), 6 `lib_symbol_mismatch` (JP2, 2 × PWR_FLAG, D3, D5, D6) | erc_relance.rpt (16.12 11:28) |
| DRC, règles du projet | 0 violation, 0 pastille non connectée | drc_projet_relance.rpt |
| DRC, minimums JLC (`audit_JLC.kicad_dru`) | 11 avertissements : 2 `text_height` (0,8 mm) et 9 `silk_over_copper` (0,090–0,094 mm, sur F1 ×4, F2 ×4, D2 ×1) | base\drc_JLC.rpt |
| DRC, règles unifiées | mêmes 11 | base\drc_UNIFIE.rpt |
| DRC, trou–cuivre 0,35 mm (A8) | **0 violation** ; minimum mesuré par la mutation à 0,60 : **0,477 mm** (via OSC1 → pastilles U3.22/U3.23) | drc_trou035_verif_agent2.json ; drc_mut060.json |
| Pistes | 459 segments : 316 × 0,508 et 143 × 1,27 mm ; 0 sous 0,508 | pcbcheck |
| Puissance | BUS_12V 19 seg. et BUS_12V_F 14 seg. à 1,27 mm, tous en F.Cu, **0 via** ; BUS_5V 4 seg. et LOC_5V 8 seg. à 1,27 ; nets de borniers (CMD_*, CTRL_*, Net-(J2-Pin_3), Net-(J10-Pin_2)) à 1,27 | 002_vias_nets.py |
| Isolation minimale piste–piste | 0,292 mm, au pied du TQFP U3 (règle « Sortie TQFP U3 » à 0,25) | stats.json ; DRC 0 violation |
| Vias | 78, tous 0,7/0,3, anneau 0,20 ; 0 dans une pastille ; GND 22, VDD 14, LOC_5V 2, signaux 40 | pcbcheck ; 002_vias_nets.py |
| Vias à < 1,0 mm d'une pastille d'un autre net | **25 vias, 45 paires**, minimum 0,627 mm | pcbcheck ; analyse_geo_final.json |
| Trous | 78 vias de 0,30 ; PTH 20 × 1,30, 18 × 0,76, 6 × 1,00 ; NPTH 6 × 3,25 (tétons RJ12) et 4 × 3,20 (M3) ; total 132 | stats.json ; pcbcheck |
| Anneau PTH minimal | 0,25 mm (U5.1) | pcbcheck |
| Textes cuivre | `BACNAT - 03.12.2026` (125,3 ; 74,6) et `002_Contrôleur_MOTEUR V1` (125,3 ; 78,0), F.Cu, 1,4 mm, trait 0,35 / 0,381, chacun doublé en F.SilkS (écart 0 mm) | 002_vias_nets.py ; pcbcheck |
| Textes de sérigraphie < 1,0 mm | `<- ICSP` (114,5 ; 91,8) et `BUS RS-485` (155,5 ; 95,5), 0,8 mm | pcbcheck ; drc_JLC |
| Traits de sérigraphie < 0,15 mm | 325 sur 335 (empreintes de bibliothèque à 0,12) | pcbcheck |
| Points de test | **0** | pcbcheck |
| RJ12 du bus J9 = J11 | 1 BUS_12V · 2 GND · 3 A · 4 B · 5 GND · 6 BUS_12V | pcbcheck ; netlist |
| RJ12 de programmation J1 | 1 RESET (vers /MCLR par R1 100 Ω, tirage R2 47 kΩ) · 2 VDD · 3 GND · 4 DB0 (RB7/PGD) · 5 DB1 (RB6/PGC) · 6 NC | netlist |
| JP2 | `Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm`, entre /TERM_B et B ; R5 120 Ω entre A et /TERM_B | netlist ; pcbcheck |
| JP1 | barrette 1×3 : 1 LOC_5V · 2 VDD · 3 BUS_5V | netlist |
| Relais | 3 × G6S-2F 5 VDC (K2, K4, K5). Pas de 4e relais. | netlist |
| Règles `.kicad_pro` | Default 0,30 / 0,30, via 0,7/0,3 ; `min_hole_clearance` 0,25 ; `min_hole_to_hole` 0,25 ; `min_text_height` 0,8 ; `min_text_thickness` 0,08 ; `min_silk_clearance` 0 ; `silk_line_width` 0,10 ; `silk_text_thickness` 0,10 | lecture JSON du `.kicad_pro` |
| Règles `.kicad_dru` | trou–cuivre 0,25 ; cuivre–bord 0,5 ; anneau de via 0,175 (texte « Eurocircuits ») ; TQFP U3 0,25 / 0,24 ; **pas** de `track_width min 0.381` | `.kicad_dru` |
| Bibliothèque des points de test | `TestPoint_EPTM` existe seulement dans le 001 (`lib_TestPoint\TestPoint_EPTM.pretty\TP_Boucle_D2.2mm_Drill1.0mm[_GND].kicad_mod`) ; **absente** du `fp-lib-table` du 002 | Glob ; fp-lib-table |
| Historique | Le rapport du 09.12 décrivait 30 vias (21 × 0,7/0,3, 6 × 0,8/0,4, 3 × 1,0/0,5). Le PCB a été re-routé le 10.12 à 08:26 : 78 vias, tous 0,7/0,3. | Rapport 09.12 p. 2 ; mesure |

**Contacts du G6S-2F au repos** (fiche Omron K093-E1-11, p. 5, « Terminal Arrangement, Top View » : bobine 1 (+) et 12 (−), communs 4 et 9, repos 3 et 10, travail 5 et 8) appliqués à la netlist :

| Relais (commande) | Commun | Repos (relais non alimenté) | Travail (alimenté) |
|---|---|---|---|
| K2 (RE0 → Q2) | 4 = CTRL_MES (J3.2, vers le contrôleur) | 3 = CMD_MES (J2.2, pédale) | 5 = PCB_ADC (DAC U1.8) |
| K4 pôle 1 (RE0 → Q4) | 4 = CTRL_IN (J5.1) | 3 = CMD_IN (J4.1, inverseur du kart) | 5 = PCB_IN |
| K4 pôle 2 | 9 = CTRL_OUT (J5.2) | 10 = CMD_OUT (J4.2) | 8 = PCB_OUT |
| K5 (RE1 → Q5) | 4 = PCB_OUT | 3 = non connecté | 5 = PCB_IN |

Conséquence : au repos (sans 5 V, ou avec le PIC en reset : grilles tirées par 100 kΩ), la pédale et l'inverseur d'origine vont directement au contrôleur. En mode RC (RE0 = 1), le sens dépend de K5 : RE1 = 1 ferme CTRL_IN–CTRL_OUT, RE1 = 0 les laisse ouverts.

---

## 3. Écarts aux règles unifiées R01 à R30

| Règle | Mesure | Écart | Gravité |
|---|---|---|---|
| R01 piste de signal ≥ 0,508 | 316 seg. à 0,508 | aucun | — |
| R02 minimum 0,381 au pied du TQFP | 0 seg. < 0,508 | aucun | — |
| R03 puissance ≥ 1,27 (R03a/b/c, A4) | 12 V, 5 V bus/local et borniers à 1,27 ; VDD 80 seg. à 0,508 et 57 à 1,27 ; GND 33 seg. à 0,508 | aucun | — |
| R04 classe Default ≥ 0,508 et `track_width min 0.381` dans le `.kicad_dru` | Default 0,30 ; `min_track_width` 0,2 ; pas de règle 0,381 | ✗ | MINEUR (002-A02) |
| R05 vias 0,7/0,3 | 78 × 0,7/0,3 ; aucun via sur le 12 V | aucun (les vias VDD 0,7/0,3 portent ≤ 0,14 A, pour 1,5 A admissibles par via d'après le calcul IPC de REGLES § 4) | — |
| R06 centre de via ≥ 1,0 mm d'une pastille d'un autre net | 25 vias, 45 paires, min 0,627 | ✗ (−0,373 mm au pire) | MINEUR (002-A04, arbitrage A7) |
| R07 isolation 0,30 | DRC unifié : 0 | aucun | — |
| R08 TQFP 0,24 / 0,25 | 0,292 piste–piste ; 0,277 via–pastille (§ 5 bis) | aucun | — |
| R09 48 V | sans objet (12 V maximum sur la carte) | — | — |
| R10 Alim_1A ≥ 0,40 | DRC U10 : 0 | aucun | — |
| R11 trou–cuivre ≥ 0,30 (0,35 selon A8) | 0 à 0,30 ; **0 à 0,35** ; min 0,477 | aucun. Le 002 permet de passer R11 à 0,35. | — |
| R12 trou–trou ≥ 0,50 | DRC U05 : 0 | aucun | — |
| R13 cuivre–bord ≥ 0,50 | DRC U03 : 0 | aucun | — |
| R14 anneau de via ≥ 0,20 | 0,20 | aucun | — |
| R15 anneau PTH ≥ 0,25 | 0,25 (U5.1), juste à la limite | aucun | — |
| R16 perçage ≥ 0,5 | PTH min 0,76 ; NPTH 3,20 / 3,25 | aucun | — |
| R17 texte de sérigraphie ≥ 1,0 / 0,15 | 2 textes à 0,8 | ✗ | MINEUR (002-A05) |
| R18 trait de sérigraphie ≥ 0,15 | 325 / 335 traits à 0,12 | ✗ | MINEUR (002-C02) |
| R19 sérigraphie ≥ 0,15 des pastilles | 9 à 0,090–0,094 (F1, F2, D2) | ✗ | MINEUR (002-C01) |
| R20 textes nom + BACNAT, cuivre + sérigraphie | présents, doublés, écart 0 mm | aucun (gardés, décision du 11.12) | — |
| R21 texte cuivre 1,5 / 0,30 (conseillé, A6) | 1,4 mm | INFO, non modifié | INFO |
| R22 points de test (jeu minimal + « le plus possible ») | 0 | ✗ (5 du jeu minimal manquent, 11 demandés pour le 002) | MAJEUR (002-A03) |
| R23 JP2 pont de soudure ouvert en série avec 120 Ω | conforme | aucun | — |
| R24 brochage RJ12 | conforme | aucun | — |
| R25 composants en F | 50 / 50 en F | aucun | — |
| R26 contour unique fermé | 1 rectangle | aucun | — |
| R27 2 couches, 1,6 mm | conforme | aucun | — |
| R28 point de test 48 V | sans objet | — | — |
| R29 pont de masque ≥ 0,10 | **NON VÉRIFIÉ** (non mesuré) | — | — |
| R30 place pour tête de vis M3 | cuivre hors GND à 3,77 (M3x3) / 6,63 / 7,26 / 7,93 mm ; courtyard à 3,70–4,86 mm ; besoin supposé r = 3,5 mm (NON VÉRIFIÉ) | aucun (marge de 0,20 mm sur M3x3) | INFO |
| Règles du projet plus fines que JLC (REGLES § 2) | trou–cuivre 0,25 (JLC PTH 0,28) ; trou–trou 0,25 (JLC 0,45) ; texte 0,8 / 0,08 (JLC 1,0 / 0,15) ; sérigraphie–pastille 0 (JLC 0,15) ; trait par défaut 0,10 (JLC 0,15) | ✗ | BLOQUANT au niveau de la règle (002-A01) |

---

## 4. Points du § 5 de la consigne

| Point | État mesuré le 16.12 | Action |
|---|---|---|
| Toutes : règles uniformisées | `.kicad_pro` et `.kicad_dru` encore réglés pour Eurocircuits | 002-A01 + 002-A02 |
| Toutes : architecture des fichiers | `Documents\` ne contient que `Gerber_Eurocircuits\` ; pas de `BOM\`, `Gerber_JLC\`, `Implantation\` ni `Images\` ; `idées\idees.md` présent ; 3 anciens rapports à la racine | 002-A08 et 002-A09 (étape 5), nouveau rapport à l'étape 7 |
| Toutes : Gerber JLC, implantation, BOM, nouveau rapport | rien de produit | 002-A08 et 002-A09 |
| Toutes : easter eggs (≤ 3) | 3 proposés (§ 8) | 002-A10, en dernier |
| Toutes : panneau JLC | Contour rectangulaire 74 × 82 mm, 2 couches, 1,6 mm : admissible géométriquement. V-cut possible (coupes droites). Le prix spécial ≤ 102 × 102 mm est perdu si la carte est panneautée [XTRA]. | étape 5 bis (chef de projet) |
| Toutes : vias 0,7/0,3 | 78 / 78 | conforme |
| 002 : le plus possible de points de test | 0. 16 positions mesurées ; TX1 sans position trouvée | 002-A03 (+ 002-C03 pour TX1) |
| 002 : notes du schéma | « F1 : 150 mA ; F2 : 500 mA (à adapter à la charge) » (racine, texte l. 4511). La valeur réelle est F1 = 250 mA T (Littelfuse 0215.250MXP, idees.md du 03.12). Note « QUAND TU CONTINUE LIS LE IDEE.MD » (racine, l. 4522). | **INFO seulement, ne pas corriger** (refus de Nathanaël) |
| 002 : textes « BACNAT - 03.12.2026 » et « V1 » | présents en F.Cu + F.SilkS | gardés |
| Ne pas faire : 4e relais | 3 relais (K2, K4, K5). idees.md : « pour la marche arrière faudrait gérer le bouton physique directement via un 4e relais » | INFO, aucune action |
| Ne pas faire : changer JP1 | JP1 inchangé (1×3 : LOC_5V / VDD / BUS_5V). La position du cavalier par défaut (2-3 bus) dépend de l'assemblage, pas du PCB. | aucune action |
| Ne pas faire : ENA, fin de course, arrêt d'urgence supplémentaire | rien de tel sur la carte | aucune action |

---

## 5. Décisions à reconsidérer (§ 6) — fiche 6.2 : inversion avant/arrière en roulant pour freiner

**FAITS**
1. Les rapports du 03.12 et du 09.12 (p. 3) disent : « En mode télécommandé, le freinage se fait par le moteur seul (consigne ramenée au neutre, puis marche arrière), sans disque. »
2. Le **manuel du BAC-0501 n'a pas été trouvé**.
   - Le fichier local `Datasheet_contrôleur_BAC0501.pdf` est en réalité le « Cruise Controller User Guide V1.2 » de Golden Motor (10.06.2009, 6 p.). Il ne couvre que les **BAC-0281/0282/0283** (p. 2). Il annonce seulement « Support Forward and Reverse Control » et « Excessive Current Protection », sans valeur ni comportement en roulant.
   - Le fichier `controlleur_motor_DSH600.pdf` est la fiche d'un **driver de moteur pas à pas Transmotec DSH-600** (24–110 VDC, 6 A). Il n'a aucun rapport avec le BAC-0501.
   - Le guide Golden Motor « 3KW » (PDF web, p. 16–17) ne décrit que l'inversion du sens par câblage, batterie débranchée.
   - La page produit goldenmotor.bike a répondu HTTP 429. Selon l'extrait du moteur de recherche (page non lue, NON VÉRIFIÉ) : 2000 W, 24–60 V, « regenerative braking (active only when the hand brake is squeezed) ».
   - Un raccourci du projet NANJ indique « BAC-0501 48V100A » (titre de page, NON VÉRIFIÉ).
3. **Ce que fait le BAC-0501 si l'on inverse le sens en roulant : NON VÉRIFIÉ** (courant, protection, freinage par inversion ou refus d'inverser).
4. Omron G6S-2F (K093-E1-11) :
   - p. 2 : charge nominale 0,5 A / 125 VAC et 2 A / 30 VDC, courant commuté max 2 A, 220 VDC max ; bobine 5 V : 28,1 mA, 178 Ω, 140 mW, enclenchement à 75 % max, relâchement à 10 % min ;
   - p. 3 : résistance de contact 75 mΩ max, temps d'enclenchement et de relâchement 4 ms max, durée de vie électrique 100 000 manœuvres DC à charge nominale, niveau P 10 µA à 10 mVDC (contacts Ag + alliage d'or : adaptés aux petits signaux).
5. Le 002 n'a **aucune mesure de vitesse** : aucun net ne vient du moteur ni des Hall (netlist, 73 nets). Le firmware ne peut donc pas savoir si le kart est arrêté avant de basculer K5.

**Calcul**
- Contacts : J5 et J2/J3 transportent des signaux de commande (consigne 1,165–3,245 V ; entrée du sens du contrôleur). Avec un courant d'entrée supposé ≤ 10 mA (HYPOTHÈSE, valeur du BAC-0501 non trouvée), on est à 10 mA / 2 A = 0,5 % du courant nominal du G6S-2F, et au-dessus du niveau P de 10 µA. Les contacts conviennent. L'usure est négligeable : 100 000 manœuvres à charge nominale, bien plus à 10 mA.
- Bascule : K5 change d'état en ≤ 4 ms. K4 met le sens en mode RC avec, au maximum, 4 ms où CTRL_IN et CTRL_OUT ne sont reliés à rien (entrée « ouverte » vue par le contrôleur ; effet NON VÉRIFIÉ).
- Énergie à dissiper (HYPOTHÈSE : masse kart + pilote 150 kg, 30 km/h = 8,33 m/s) : E = ½ · m · v² = ½ · 150 · 8,33² ≈ 5,2 kJ. Si le contrôleur freine à pleine puissance, 48 V × 100 A = 4,8 kW (valeurs non vérifiées). L'arrêt prendrait alors au moins 5,2 / 4,8 ≈ 1,1 s. Si le contrôleur ignore l'inversion au-dessus d'une certaine vitesse (comportement inconnu), il n'y a **aucun freinage en mode RC**, seulement la roue libre.

**Conclusion** : le relais n'est pas le maillon faible. L'inconnue est le comportement du BAC-0501. Le freinage du mode RC repose sur une fonction non documentée, sans mesure de vitesse sur la carte.
**Classement : INFO « décision à reconsidérer »** (aucun chiffre vérifié ne permet de passer en MAJEUR). Aucune modification de conception n'est proposée.
**RECOMMANDATION** : avant tout roulage en mode RC, faire un essai roues levées. Consigne à 50 %, puis neutre, puis RE1 basculé : mesurer le courant batterie (pince), le temps d'arrêt de la roue et les codes de bip. Puis à 100 %. Ajouter au firmware une temporisation au neutre avant inversion, et la régler d'après l'essai.

### 5 bis. Le minimum R06 de 0,627 mm (point demandé)
- Via OSC1 `95e8b700` en (125,10 ; 96,90), 0,7/0,3, dans le courtyard de U3. Son centre est à 0,627 mm du bord des pastilles U3.22 et U3.23. Ces deux broches sont **non connectées** (RA3 et RA4).
- Cuivre–cuivre = 0,627 − 0,35 (rayon du via) = **0,277 mm**. C'est moins que R07 (0,30), mais la règle « Pastilles TQFP U3 : isolation 0,24 mm » s'applique, car B est une pastille de U3 : le DRC passe, avec 0,037 mm de marge.
- Trou–pastille = 0,627 − 0,15 = 0,477 mm. La mutation DRC à 0,60 mm mesure exactement **0,477** : les deux outils, pcbcheck (indépendant) et KiCad, concordent.
- 9 vias sur 25 sont dans le courtyard de U3. 8 des 25 sont exactement à 0,650 mm, soit 0,300 mm de cuivre–cuivre : le routeur automatique du 04.12 a posé ces vias pile à l'isolation minimale.
- Risque électrique faible (≥ 0,277 mm, contre 0,10 mm minimum chez JLC). R06 sert au soudage à la main et à la reprise : pas de pont de soudure via–pastille.

---

## 6. BOM et Farnell

**Accès Farnell : refusé.** 3 essais avec des codes et des URL différents :
1. WebFetch `https://ch.farnell.com/dp/2076221` : délai de 60 s dépassé ;
2. WebFetch `https://ch.farnell.com/search?st=1332113` : délai de 60 s dépassé ;
3. `Invoke-WebRequest https://ch.farnell.com/omron/g6s-2f-dc5/dp/2076221` : **HTTP 403**.

J'ai arrêté là (consigne). **Tous les codes sont « NON VÉRIFIÉ (accès refusé, HTTP 403 / délai dépassé), 16.12.2026 »**.

BOM reconstruite depuis `base_2026-12-16\netlist.net` (50 références). Codes tirés du champ `Farnell` du schéma, de `bon_commande.xlsx` (feuille « matériel commandé », lu en lecture seule par le 1er agent) et de la BOM du 001 (lignes STOCK).

| Réf. | Qté | Valeur | Empreinte | Fabricant / réf. fabricant | Code Farnell | Preuve | Statut |
|---|---|---|---|---|---|---|---|
| U3 | 1 | PIC18F45K22-IP (**faux : -I/PT**, voir 002-A06) | TQFP-44 10×10 P0,8 | Microchip PIC18F45K22-I/PT | — | BOM 001 « STOCK » ; bon_commande « possédé » | stock école |
| U2 | 1 | MAX485EESA | SOIC-8 (21-0041B) | Maxim (ADI) MAX485EESA+ | 2518832 | bon_commande (10 commandés pour tous les modules) | NON VÉRIFIÉ |
| U1 | 1 | MCP4921-ESN | SOIC-8 | Microchip MCP4921-E/SN | 1332113 | bon_commande l. 10 | NON VÉRIFIÉ |
| U5 | 1 | TSR 2-2450 | TRACO_TSR-2_THT | TRACO TSR 2-2450 | 2848984 | champ schéma + bon_commande | NON VÉRIFIÉ |
| K2, K4, K5 | 3 | G6S-2F 5VDC | Relay_DPDT_Omron_G6S-2F | Omron G6S-2F DC5 | 2076221 | bon_commande l. 9 (20 commandés) | NON VÉRIFIÉ |
| Q2, Q4, Q5 | 3 | FDN337N | SOT-23-3 | onsemi FDN337N (NON VÉRIFIÉ) | — | aucune source | **non commandable** (code manquant) |
| D2 | 1 | SMBJ15A | D_SMB | fabricant NON VÉRIFIÉ | 7277733 | champ schéma | NON VÉRIFIÉ |
| D3, D5, D6 | 3 | 1N4148W | SOD-123 | — | — | aucune source | code manquant |
| D1 | 1 | LED verte | 1206 | — | — | BOM 001 « STOCK » (même article) | stock école (à confirmer pour le 002) |
| C8 | 1 | 22 µF 50 V | CP_Elec_6.3x7.7 | NON VÉRIFIÉ (boîtier 6,3 mm à vérifier) | 9695915 | champ schéma | NON VÉRIFIÉ |
| C6 | 1 | 10 µF | CP_Elec_6.3x7.7 | — | — | aucune source | code manquant |
| C1, C2 | 2 | 22 pF | 0805 | — | — | BOM 001 « STOCK » | stock école (à confirmer) |
| C3, C4, C5, C7 | 4 | 100 nF | 0805 | — | — | BOM 001 « STOCK » | stock école (à confirmer) |
| R1 | 1 | 100 Ω | 0805 | — | — | aucune | code manquant |
| R2 | 1 | 47 kΩ | 0805 | — | — | aucune | code manquant |
| R5 | 1 | 120 Ω | 0805 | — | — | BOM 001 « STOCK » | stock école (à confirmer) |
| R6 | 1 | 470 Ω | 0805 | — | — | BOM 001 « STOCK » | stock école (à confirmer) |
| R7, R8 | 2 | 10 kΩ | 0805 | — | — | aucune | code manquant |
| R10, R12, R13 | 3 | 100 kΩ | 0805 | — | — | aucune | code manquant |
| Y1 | 1 | 20 MHz | HC49-SD CMS | — | — | BOM 001 « STOCK » | stock école |
| F1 | 1 | 250 mA T | clips 5×20 P15 | Littelfuse 0215.250MXP | 1354599 | champ schéma ; idees.md 03.12 | NON VÉRIFIÉ |
| F2 | 1 | 500 mA (T selon idees.md) | clips 5×20 P15 | NON VÉRIFIÉ | 3515970 | champ schéma | NON VÉRIFIÉ |
| (clips F1, F2) | 4 | clip 5×20 | — | — | — | BOM 001 « STOCK » | stock école (à confirmer) |
| J1, J9, J11 | 3 | RJ12 | Amphenol 54601-x06 | Amphenol 54601-x06 | — | BOM 001 « STOCK » | stock école (à confirmer) |
| J4, J5, J10 | 3 | bornier 2P | SCREW_1x02 P5,08 | — | — | BOM 001 « STOCK » (J10) | stock école (à confirmer) |
| J2, J3 | 2 | bornier 3P | SCREW_1x03 P5,08 | — | — | aucune | code manquant |
| JP1 (+ cavalier) | 1 + 1 | barrette 1×3 | PinHeader 1x03 P2,54 | — | — | aucune | code manquant |
| JP2 | 1 | pont de soudure | SolderJumper-2 | — (cuivre seul) | — | `exclude_from_bom` | rien à acheter |
| U4 | 1 | logo EPTM | sérigraphie | — | — | — | rien à acheter |
| M3x1–M3x4 | 4 | entretoise M3 × 10 | Spacer_M3x10mm | — | — | BOM 001 « STOCK » | stock école (à confirmer) |

Bilan :
- 8 codes Farnell en tout : 0 vérifié, 0 faux, 8 non vérifiés.
- 11 lignes sans code et sans « stock école » déclaré : FDN337N, 1N4148W, 10 µF, 100 Ω, 47 kΩ, 10 kΩ, 100 kΩ, bornier 3P, barrette + cavalier, et 2 lignes de fusibles et de clips à confirmer.
- 12 lignes « stock école » à confirmer : le stock du 001 ne vaut pour le 002 que si Nathanaël le dit.

---

## 7. Liste des corrections (dans l'ordre d'application conseillé)

Coordonnées en mm, repère de la page KiCad (contour x 100–174, y 70–152). Avant toute série : sauvegarde locale, kicadnet/netcompare et DRC « avant ».

### 002-A01 · A · BLOQUANT (au niveau de la règle) · Règles du projet plus fines que JLC
- **Où** : `002_Contrôleur_MOTEUR.kicad_pro` (design_settings) et `.kicad_dru`.
- **Problème** : trou–cuivre 0,25 mm (JLC PTH–piste 0,28) ; trou–trou 0,25 (JLC 0,45) ; texte 0,8 / 0,08 (JLC 1,0 / 0,15) ; sérigraphie–pastille 0 (JLC 0,15) ; trait de sérigraphie par défaut 0,10 (JLC 0,15).
- **Solution** : remplacer le `.kicad_dru` par `COORD\scripts\audit_UNIFIE.kicad_dru` (U01–U13), avec **U04 = 0,35 mm**. A8 le permet ici : 0 violation à 0,35 sur le 002, minimum mesuré 0,477. Dans le `.kicad_pro` : `min_hole_clearance` 0,25 → 0,35 ; `min_hole_to_hole` 0,25 → 0,50 ; `min_text_height` 0,8 → 1,0 ; `min_text_thickness` 0,08 → 0,15 ; `min_silk_clearance` 0 → 0,15 ; `silk_line_width` et `silk_text_thickness` 0,10 → 0,15.
- **Option plus simple** : seulement le `.kicad_dru` (le DRC applique la règle la plus stricte) ; le `.kicad_pro` reste incohérent.
- **Opérations** : `.kicad_dru` en texte (autorisé, fins de ligne LF, sauvegarde avant). `.kicad_pro` par le MCP (réglages de la carte), sinon `A_FAIRE_A_LA_MAIN.md` (Fichier > Configuration de la carte > Contraintes).
- **Vérification** : DRC chargé sans erreur de syntaxe = exactement les 11 avertissements connus (2 `text_height`, 9 `silk_over_copper`) avant les autres corrections.
- **Si on ne corrige pas** : un futur re-routage pourrait poser un trou à 0,25 mm du cuivre ou deux trous à 0,25 mm, que JLC ne garantit pas, sans alerte du DRC.

### 002-A02 · A · MINEUR · R04 : classe Default et piste minimale
- **Où** : `.kicad_pro`, classe Default ; `.kicad_dru`.
- **Problème** : classe Default 0,30 mm (règle 0,508) ; aucune règle `track_width min 0.381`.
- **Solution** : Default : piste 0,30 → 0,508, isolation 0,30 inchangée ; règle U02 (déjà dans `audit_UNIFIE.kicad_dru`).
- **Option plus simple** : U02 seule.
- **Vérification** : DRC = 0 nouvelle violation (les 316 segments font 0,508).
- **Si on ne corrige pas** : une piste ajoutée à 0,30 passerait sans alerte.

### 002-A04 · A · MINEUR · R06 : 25 vias à moins de 1,0 mm d'une pastille d'un autre net (45 paires, min 0,627)
- **Où** : PCB, zone U3 / U1 / U2 / K4.
- **Problème** : 25 vias, de 0,627 à 0,994 mm du bord de pastille. 9 sont dans le courtyard de U3.
- **Solution** : déplacer le via et prolonger ses segments. Coût mesuré pour 23 vias (`analyse_geo_final.json`) : déplacement de 0,05 à 0,57 mm (6,40 mm en tout), longueur de piste ajoutée de −0,18 à +0,54 mm (+2,91 mm en tout). 2 vias demandent un re-routage local (tableau).
- **Option plus simple** : dérogation pour les 9 vias du courtyard de U3 (cuivre–cuivre ≥ 0,277 mm ≥ règle TQFP 0,24). On ne déplace alors que les 16 autres (déplacements ≤ 0,57 mm).
- **Opérations** (uuid · net · avant → après · déplacement · Δlongueur) :

| uuid | net | avant | après | d (mm) | ΔL (mm) | remarque |
|---|---|---|---|---|---|---|
| 95e8b700 | OSC1 | (125,10 ; 96,90) | (126,10 ; 95,60) | 1,64 | +1,32 | **conflit** : segment F.Cu f9406fcd en défaut (−0,66 mm). Re-router OSC1, voir 002-B01. |
| de88887d | OSC1 | (125,70 ; 96,30) | (126,05 ; 95,95) | 0,49 | 0,00 | |
| 769401fa | VDD | (145,60 ; 88,50) | (145,55 ; 88,15) | 0,35 | +0,12 | |
| d8f47112 | VDD | (139,60 ; 91,30) | (139,70 ; 91,30) | 0,10 | +0,01 | |
| e42d965c | VDD | (134,40 ; 99,40) | (134,40 ; 99,45) | 0,05 | 0,00 | |
| 0a7aaca4 | GND | (128,30 ; 84,80) | (128,30 ; 84,55) | 0,25 | −0,08 | |
| 2de284a0 | GND | (130,00 ; 87,60) | (130,00 ; 87,95) | 0,35 | +0,35 | U3 |
| b3fa1680 | GND | (130,70 ; 96,40) | (130,70 ; 96,00) | 0,40 | +0,37 | U3 |
| 07b62ef7 | CTRL_OUT | (125,50 ; 132,20) | (125,50 ; 132,15) | 0,05 | +0,01 | |
| 7778d886 | CTRL_OUT | (125,50 ; 135,00) | (125,50 ; 135,05) | 0,05 | 0,00 | |
| 9921860e | PCB_OUT | (123,40 ; 132,50) | (123,40 ; 132,60) | 0,10 | −0,03 | |
| 9ea60d06 | CMD_OUT | (125,60 ; 124,80) | (125,60 ; 124,85) | 0,05 | 0,00 | |
| 4917ab40 | CMD_REL_DIR_MAN_RC | (126,20 ; 99,10) | (126,20 ; 99,50) | 0,40 | 0,00 | |
| cc641cec | CMD_REL_DIR_MAN_RC | (128,50 ; 96,40) | (128,45 ; 96,05) | 0,35 | +0,54 | U3 ; cible de la liaison du TP RE1 (002-A03) |
| 8401de5d | PCB_ADC | (141,90 ; 94,00) | (142,20 ; 94,05) | 0,30 | +0,07 | |
| 316808c5 | DIR | (143,00 ; 90,70) | (142,95 ; 90,75) | 0,07 | +0,05 | |
| b6fa7169 | CMD_REL_MAN_RC | (127,10 ; 96,30) | (127,40 ; 96,00) | 0,42 | +0,54 | U3 |
| 56dad7f3 | RX1 | (143,00 ; 85,30) | (142,95 ; 85,25) | 0,07 | +0,10 | |
| 6f88ffd2 | RX1 | (137,60 ; 86,90) | (137,25 ; 86,90) | 0,35 | +0,32 | |
| 7e4bea5d | DB0 | (122,90 ; 93,80) | (122,55 ; 93,90) | 0,36 | 0,00 | |
| ebeee873 | DB0 | (125,70 ; 93,80) | (126,05 ; 93,80) | 0,35 | +0,39 | U3 |
| 8763c730 | SPI1_SCK | (137,10 ; 91,80) | (137,45 ; 91,35) | 0,57 | −0,18 | |
| 95c043fb | SPI1_SCK | (134,30 ; 91,80) | aucune position dans un rayon de 3 mm | — | — | **re-routage** de SPI1_SCK sous U3, ou dérogation |
| dd5fc3e3 | TX1 | (134,30 ; 90,30) | (133,95 ; 90,05) | 0,43 | +0,14 | U3 |
| f404523d | TX1 | (143,40 ; 92,70) | (143,75 ; 93,05) | 0,49 | +0,19 | |

- **Vérification** : pcbcheck → « centre via < 1,00 mm » = 0, ou seulement les vias en dérogation, listés nommément. DRC unifié = 11 avertissements connus et 0 erreur. netcompare = 0.
- **Si on ne corrige pas** : rien au niveau électrique (≥ 0,277 mm) ; plus de risque de pont de soudure au soudage à la main de U3 et à la reprise.

### 002-A03 · A · MAJEUR · R22 : aucun point de test (demande explicite du 11.12, « le plus possible »)
- **Où** : schéma (racine) + PCB ; bibliothèque.
- **Problème** : 0 point de test. Le jeu minimal (GND, VDD, 12 V bus, A, B) manque, ainsi que les 6 points demandés pour le 002.
- **Solution** : 16 points de test `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` (variante `_GND` pour les GND : liaison thermique à la zone). Pastille Ø 2,2, trou 1,0. Étiquette `${VALUE}` 1,4 mm en F.Cu + F.SilkS. Entraxe ≥ 5,08 mm. Aucun sur OSC1/OSC2. Positions mesurées par `002_analyse_geo.py` dans des zones libres : isolation ≥ 0,30 (0,40 pour le 12 V), courtyard r 1,6, bord ≥ 0,5, étiquette sans recouvrement.

| Valeur | Net exact | Raison | Centre TP | Liaison (couche, largeur, longueur, cible) | Étiquette | Marge d'isolation |
|---|---|---|---|---|---|---|
| GND | GND | jeu minimal, côté bus | (156,25 ; 100,00) | zone GND F+B (thermique) | à gauche | 0,70 |
| VDD | VDD | jeu minimal (5 V logique après JP1) | (114,50 ; 96,00) | directe : la pastille recouvre la piste VDD 1,27 F.Cu | à droite | 0,56 |
| 12V | BUS_12V_F | jeu minimal (12 V après F2) | (160,00 ; 122,00) | F.Cu 1,27, 1,56 mm → seg 1d0ba056 | dessous | ≥ 9 |
| A | A | jeu minimal RS-485 | (156,25 ; 81,75) | B.Cu 0,508, 8,39 mm → J9.3 | dessus | 0,11 |
| B | B | jeu minimal RS-485 | (160,00 ; 78,25) | F.Cu 0,508, 4,35 mm → seg bf4bb6bb | à droite | ≥ 9 |
| DAC | PCB_ADC | sortie DAC U1.8 (demandé) | (151,00 ; 123,00) | F.Cu 0,508, 1,30 mm → seg efa098ed | à droite | 0,50 |
| MP | CMD_MES | mesure pédale J2.2, repos de K2 (demandé) | (151,00 ; 128,25) | B.Cu 0,508, **21,45 mm** → J2.2 | à droite | 0,50 |
| MC | CTRL_MES | mesure vers contrôleur J3.2, commun de K2 (demandé) | (151,00 ; 136,75) | F.Cu 0,508, 3,28 mm → seg 0b6af31e | à droite | 1,85 |
| 5VL | LOC_5V | 5 V local J10 + F1 (demandé) | (115,75 ; 116,75) | B.Cu 1,27, 5,23 mm → F1.2 | à gauche | **0,02** |
| RE0 | CMD_REL_MAN_RC | commande K2 + K4 (demandé) | (119,50 ; 100,75) | F.Cu 0,508, 1,24 mm → seg 3c05353f | dessus | 1,26 |
| RE1 | CMD_REL_DIR_MAN_RC | commande K5 (demandé) | (132,75 ; 82,50) | B.Cu 0,508, **14,54 mm** → via cc641cec (position **après** 002-A04 : 128,45 ; 96,05) | dessus | 0,07 |
| GND | GND | 2e masse, côté relais / DAC | (112,00 ; 120,50) | zone GND F+B (thermique) | à gauche | 0,65 |
| 5VB | BUS_5V | sortie du TSR (JP1.3) | (160,25 ; 110,75) | F.Cu 1,27, 2,01 mm → seg 15ec11e8 | dessous, 90° | 0,48 |
| 12B | BUS_12V | 12 V du bus avant F2 | (163,75 ; 74,75) | B.Cu 1,27, 9,33 mm → J9.6 | à droite | ≥ 9 |
| DIR | DIR | DE et /RE du MAX485 | (150,75 ; 97,50) | F.Cu 0,508, 4,63 mm → seg 6c4c167d | à droite | 0,65 |
| RX | RX1 | UART RX1 (RC7) | (146,75 ; 81,25) | B.Cu 0,508, 4,05 mm → seg c8f1f4ab | dessus | **0,015** |

- **Compromis** : 4 liaisons longues en B.Cu (MP 21,45 ; RE1 14,54 ; 12B 9,33 ; A 8,39 mm) coupent le plan GND de B.Cu. RE1 passe sous U3. 3 marges sont < 0,10 mm (5VL, RE1, RX) : elles reposent sur l'hypothèse « courtyard = rectangle englobant ».
- **Option plus simple** : seulement les 11 points requis (jeu minimal + 6 demandés). Pour MP et RE1, chercher une position avec une liaison ≤ 5 mm : MP près d'un segment CMD_MES 1,27 F.Cu près de J2 ; RE1 près de R13/Q5.
- **Opérations** :
  1. Copier `001\…\lib_TestPoint\` dans le projet 002 et ajouter `(lib (name "TestPoint_EPTM") (type "KiCad") (uri "${KIPRJMOD}/lib_TestPoint/TestPoint_EPTM.pretty"))` au `fp-lib-table`.
  2. Schéma racine : 16 symboles TestPoint TP1–TP16, valeur = étiquette ci-dessus, chacun relié par une étiquette globale du nom du net. Tous ces nets sont déjà des `global_label` (vérifié) ; GND par symbole d'alimentation.
  3. PCB : mise à jour depuis le schéma, placement aux centres ci-dessus, pistes de liaison, re-remplissage des zones.
- **Vérification** : netcompare = 0 (66 composants : +16 composants, +16 broches) ; pcbcheck « point de test requis absent » = 0 ; DRC unifié = 0 erreur, sans nouvel avertissement ; aucun TP sur OSC1/OSC2.
- **Si on ne corrige pas** : demande du 11.12 non faite ; au banc, il faut piquer sur les pattes des CMS (risque de court-circuit au pas de 0,8 mm de U3).

### 002-A05 · A · MINEUR · R17 : 2 textes de sérigraphie à 0,8 mm
- **Où** : PCB, F.SilkS : `<- ICSP` (114,5 ; 91,8) et `BUS RS-485` (155,5 ; 95,5).
- **Solution** : hauteur et largeur 0,8 → 1,0 mm, trait → 0,15 mm (`BUS RS-485` passe d'environ 8 à environ 10 mm de long).
- **Option plus simple** : si `BUS RS-485` déborde, le remplacer par `RS-485` (6 caractères, environ 6 mm à 1,0 mm).
- **Vérification** : DRC `text_height` = 0, aucun nouveau `silk_overlap` ni `silk_over_copper`.
- **Si on ne corrige pas** : JLC dit que les caractères < 1,0 mm sont illisibles [ORD].

### 002-C01 · C · MINEUR · R19 : 9 traits de sérigraphie à 0,090–0,094 mm des pastilles
- **Où** : PCB, empreintes F1 (traits en (103,1–107,0 ; 107,5 / 113,5)), F2 ((165,0 / 171,0 ; 111,0 / 114,9)) et D2 ((165,05 ; 130,85)).
- **Solution** : dans l'éditeur d'empreinte, raccourcir les traits d'au moins 0,06 mm aux extrémités (de 0,09 à ≥ 0,15 mm). Ou mettre à jour l'empreinte de bibliothèque.
- **Option plus simple** : ne rien faire. JLC retire d'office la sérigraphie sur le cuivre nu [CHAR].
- **Pourquoi C** : le MCP ne sait pas modifier les traits internes d'une empreinte (HYPOTHÈSE à vérifier dans la session MCP).
- **Vérification** : DRC `silk_over_copper` = 0.

### 002-C02 · C · MINEUR · R18 : 325 traits de sérigraphie sur 335 à 0,12 mm
- **Où** : empreintes de bibliothèque (C1–C8, D1–D6, F1, F2, J1–J11, JP1, JP2, K2–K5, M3x1–4, Q, R, U, Y1).
- **Solution** : passer les traits à 0,15 mm dans les empreintes, ou commander l'option JLC « haute précision » (trait 0,10 / hauteur 0,8, coût à chiffrer, arbitrage A10).
- **Option plus simple** : accepter. 0,12 = −20 % sous le minimum JLC : risque de traits pâles ou interrompus, sans effet électrique.
- **Vérification** : pcbcheck « trait < 0,150 » = 0 traits.

### 002-A06 · A · MINEUR · Valeur de U3 fausse
- **Où** : schéma et PCB, U3, champ Value.
- **Problème** : `PIC18F45K22-IP` désigne le boîtier PDIP (« P = PDIP, PT = TQFP », DS40001412G p. 537), alors que l'empreinte est un TQFP-44.
- **Solution** : `PIC18F45K22-IP` → `PIC18F45K22-I/PT`, au schéma puis par mise à jour du PCB.
- **Vérification** : netcompare = 0 (valeur identique des deux côtés).
- **Si on ne corrige pas** : risque de commander le DIP-40.

### 002-A08 · A · MAJEUR · BOM absente, codes Farnell non vérifiés
- **Où** : `Documents\BOM\002_Liste_Composants.xlsx` (à créer).
- **Problème** : pas de BOM. 8 codes sur 8 non vérifiés (Farnell inaccessible le 16.12). 11 lignes sans code ni stock école.
- **Solution** : créer le xlsx depuis le tableau du § 6 ; vérifier chaque code sur ch.farnell.com depuis un navigateur ; trouver les codes de FDN337N, 1N4148W SOD-123, 10 µF 6,3 mm, 100 Ω / 47 kΩ / 10 kΩ / 100 kΩ 0805, bornier 3P 5,08, barrette 1×3 + cavalier ; confirmer le « stock école ».
- **Vérification** : une ligne de preuve par code (URL, désignation, stock CH, date).
- **Si on ne corrige pas** : la carte ne peut pas être assemblée.

### 002-A09 · A · MAJEUR · Fabrication : Gerber JLC et implantation absents
- **Où** : `Documents\Gerber_JLC\2026-12-16\` (ou à la date de la correction), `Documents\Implantation\`.
- **Solution** : étape 5, depuis le fichier final après le DRC final. Couches F/B.Cu, F/B.Mask, F/B.SilkS, Edge.Cuts. Perçage PTH et NPTH séparés, **132 trous attendus** + 16 trous de TP = 148. LISEZMOI : 74 × 82 mm, 2 couches, 1,6 mm, 35 µm.
- **Vérification** : contour 74 × 82 dans le Gerber ; nombre de trous = 148.

### 002-B01 · B · INFO · Quartz routé sur 2 couches
- **Où** : PCB, OSC1 et OSC2, 2 vias chacun autour de (125 ; 96).
- **Proposition (non appliquée)** : router Y1–U3.30/31 entièrement en F.Cu. Cela supprimerait les 2 vias OSC1 de 002-A04, dont le via à 0,627 mm en conflit, et raccourcirait les boucles du quartz.
- **Coût** : re-routage local sous U3, NON CHIFFRÉ.

### 002-C03 · C · INFO · Point de test TX1 non placé
- **Problème** : 310 positions faisables, toutes refusées : 302 pour la liaison, 8 pour l'étiquette.
- **Solution** : placement à la main si Nathanaël le veut ; sinon RX1 + DIR suffisent pour observer le bus côté PIC.

### 002-A10 · A · INFO · Easter eggs (en dernier, § 8)
- **Vérification** : netcompare et DRC identiques avant et après.

**INFO sans correction** :
- notes du schéma « F1 : 150 mA » et « QUAND TU CONTINUE LIS LE IDEE.MD » (ne pas corriger) ;
- ERC : 7 avertissements (VDD / +5V reliés : nom de net VDD retenu, voulu ; 6 symboles différents de la bibliothèque) ;
- textes cuivre à 1,4 mm (R21 conseillé 1,5, gardés, A6) ;
- § 6.2 (fiche § 5) ;
- 4e relais d'idees.md (non demandé) ;
- R30 : M3x3, marge de 0,27 mm sur l'hypothèse r = 3,5 ;
- valeur U1 `MCP4921-ESN` (référence exacte : MCP4921-E/SN, cosmétique).

---

## 8. Easter eggs proposés (au plus 3, à appliquer en dernier)

Zones libres **mesurées** par `002_analyse_geo.py` : rectangles sans pastille, sans courtyard ni sérigraphie, à ≥ 1 mm du bord, hors de 4 mm autour des trous M3. J'ai vérifié qu'elles ne recouvrent aucune pastille de TP ni aucune étiquette de 002-A03. La carte n'a pas de 48 V.

| N° | Contenu | Calque | Zone libre mesurée | Position | Taille |
|---|---|---|---|---|---|
| EE1 | `1,165 V - 3,245 V` (plage de la consigne d'accélérateur, rapport du 09.12 p. 3) | F.SilkS | 20 × 4 mm, coin (139,25 ; 71,25) | centre (149,25 ; 73,25) | h 1,0 mm, trait 0,18 mm, environ 17 mm de long |
| EE2 | `4096 pas` (DAC 12 bits) | F.SilkS | 12 × 4 mm, coin (101,25 ; 122,5) | centre (107,25 ; 124,5) | h 1,2 mm, trait 0,20 mm, environ 9,6 mm |
| EE3 | pictogramme de kart : rectangle 6 × 2,5 mm + 4 cercles Ø 1,5 mm (roues) | F.SilkS (gr_rect, gr_circle) | 8 × 8 mm, coin (106,25 ; 128,0) | centre (110,25 ; 132,0) | trait 0,20 mm |

Si le MCP ne sait pas tracer de graphisme, EE3 va dans `A_FAIRE_A_LA_MAIN.md`. Critère : DRC (`silk_overlap`, `silk_over_copper`, `text_height`) et netcompare identiques avant et après.

---

## 9. Matrice de couverture

| Méthode | Critère | Résultat | Confiance | Ce qui n'a PAS été vérifié |
|---|---|---|---|---|
| Hash copie / original | 5 fichiers identiques | ✓ | haute | — |
| netcompare.py (kicad-cli 10.0.8) | 0 différence | 0 | haute | — |
| ERC kicad-cli (1er agent, relu) | 0 erreur | 0 / 7 avertissements | haute | — |
| DRC projet / JLC / unifié (zones re-remplies, parité) | erreurs, avertissements | 0 / 11 / 11 | haute | les règles JLC de masque (R29) |
| DRC trou–cuivre 0,35 (sous-copie, relancé par moi) + mutation 0,60 (1er agent) | violations | 0 ; mutation 62 ; min 0,477 | haute | — |
| pcbcheck.py (relancé) | règles R01–R27 | 55 violations, détaillées | haute (validé contre IPC-D-356 à 0,002 mm) | — |
| Sondage croisé R06 | 0,627 − 0,15 = 0,477 (pcbcheck) = 0,477 (DRC KiCad) | concordant | haute | — |
| 002_vias_nets.py (nouveau, py_compile + pyflakes + exécution) | vias et largeurs par net | 0 via sur le 12 V | haute | — |
| 002_analyse_geo.py (1er agent) | positions des vias et des TP, zones libres | 23 vias sur 25 faisables, 16 TP sur 17 | **moyenne** : courtyards en rectangles englobants, larmes ignorées, zones re-remplies supposées | validation par DRC après placement réel ; tête de vis M3 r = 3,5 mm NON VÉRIFIÉ |
| Fiche G6S-2F (p. 2, 3, 5) | contacts, brochage | 2 A / 30 VDC ; repos 3/10 | haute | courant d'entrée réel du BAC-0501 |
| Manuel BAC-0501 | comportement à l'inversion | **non trouvé** | — | tout le § 6.2 côté contrôleur |
| Fiche PIC (DS40001412G p. 537) | suffixe du boîtier | PT = TQFP | haute | — |
| Farnell | 8 codes | 0 vérifié (403 / délai dépassé) | — | désignation, stock CH, prix |
| Lecture visuelle | `propositions_F.png` (rendu du 1er agent) | cohérent avec les tables | moyenne | pas de nouveau rendu (économie) |
| Non fait | coude de 90° signalé dans le rapport du 09.12 ; pistes 1,27 sous les composants ; pont de masque ; dimensions réelles de C8 (9695915) | — | — | à faire en phase CORRECTION |

---

## 10. Questions pour Nathanaël

1. As-tu le vrai manuel du BAC-0501 (Golden Motor / Miromax) ? Le PDF « Datasheet_contrôleur_BAC0501 » est le guide des BAC-028x. Es-tu d'accord pour un essai d'inversion roues levées avant de rouler en mode RC ?
2. Points de test : valides-tu les 16 (et TX1 en option) ? Acceptes-tu les liaisons longues en B.Cu (MP 21 mm, RE1 15 mm), ou préfères-tu les 11 points requis seulement ?
3. R06 : dérogation pour les 9 vias sous U3 (≥ 0,277 mm de cuivre), ou déplacement des 25 (dont 2 re-routages : OSC1 et SPI1_SCK) ?
4. « Stock école » : est-il valable pour le 002 (passifs 0805, LED, quartz, RJ12, borniers 2P, clips, entretoises) ? As-tu des FDN337N, des 1N4148W, des borniers 3P et une barrette avec cavalier ?
5. Quel fusible est le code Farnell 3515970 (F2 500 mA T ?), et C8 (9695915) est-il bien en boîtier 6,3 mm ?
6. Sérigraphie à 0,12 mm des empreintes : on l'accepte, ou on prend l'option JLC haute précision ?
