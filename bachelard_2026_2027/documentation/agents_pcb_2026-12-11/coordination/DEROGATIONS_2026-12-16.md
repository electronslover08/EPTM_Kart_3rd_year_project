# Dérogations nommées des cartes 001 à 004 — 2026-12-16

Rédigé par l'agent « outil dérogations » (sans MCP, aucun fichier de projet modifié). Fichiers lisibles par la machine : `COORD\NNN\derogations.json`. Outil : `COORD\scripts\pcbcheck_derog.py`.

**Sources des décisions** : `PROMPT_REPRISE_CORRECTION.md` § 3 (Q1 à Q10, réponse de Nathanaël du 16.12 : « fais tout ce qui est le meilleur selon toi »), `REGLES_UNIFIEES.md` § 6 (arbitrages A1 à A12), `PLAN_CORRECTIONS.md` § 2. **Sources des objets** (uuid, coordonnées, comptes) : copies des PCB actuels du 16.12.2026 vers 17:09 dans `COORD\NNN\correction_2026-12-16\derog_test\` (SHA-256 dans `copie_source.txt`), lues par `scripts\derog_inspecte.py`, et les audits `NNN\audit.md`.

## 1. Format de `derogations.json` et usage de l'outil

### 1.1 Fichier

```json
{
 "carte": "004",
 "version": "2026-12-16",
 "derogations": [
  {
   "id": "D-004-04",                      // unique, D-NNN-xx
   "etat": "decidee",                     // "decidee" (couvre) ou "proposee" (évaluée, ne couvre rien)
   "outil": "pcbcheck",                   // "pcbcheck" ; "drc" = documentée, contrôlée par drc_copie.py
   "regle": "piste signal < 0.508 mm hors pied QFP",   // texte EXACT de la règle pcbcheck, ou liste de textes
   "regle_unifiee": "R01/R02",            // facultatif
   "objet": "…", "valeur": "…",           // facultatifs, texte
   "filtre": { … },                       // obligatoire, non vide (voir 1.2)
   "nombre_attendu": 5,                   // violations couvertes attendues APRÈS correction
   "justification": "… chiffrée …",
   "decision": "Q5 du 16.12.2026 …",
   "a_completer": "…", "source": "…", "note": "…"      // facultatifs
  }
 ]
}
```

Champ inconnu, champ obligatoire absent, `etat` hors liste, `nombre_attendu` non entier, filtre vide ou clé de filtre inconnue (ex. faute de frappe `largueur`) : **code 3**, rien n'est évalué.

### 1.2 Clés de filtre (toutes en ET ; une liste = « l'une des valeurs »)

| Clé | Compare à (champ de la violation pcbcheck) |
|---|---|
| `net`, `net_regex` | `net` (pistes, vias) ou `net_via` (règle R06) |
| `couche` | `layer` ou `couche` |
| `largeur` (+ `tol_largeur`, défaut 0,001) | `w` |
| `x1,y1,x2,y2` (+ `tol`, défaut 0,01 mm) | extrémités du segment, dans un sens ou l'autre |
| `x,y` (+ `tol`) | position d'un via (`via` ou `x`,`y`) ou d'un texte |
| `boite` [xmin, ymin, xmax, ymax] | tous les points de la violation dedans |
| `uuid` (liste, 8 caractères hexadécimaux au moins) | l'objet est retrouvé dans `--pcb` par son uuid ; la violation doit porter sur sa géométrie (segment : extrémités ; via/texte : position, `tol`) |
| `sauf_uuid` | exclut les violations portant sur ces objets (sert aux « filets » génériques, ex. D-002-06) |
| `pastille`, `pastille_regex` | `pastille` (ex. `U3.22`) |
| `arrive_sur_bornier` | `arrive_sur_bornier` (ex. `J3.1`) |
| `texte`, `texte_regex` | `texte` |
| `h_min`, `t_min` | `h`, `t` (plancher des textes) |
| `cuivre_cuivre_min`, `centre_bord_min` | `cuivre_cuivre_mm`, `centre_via_bord_pastille_mm` |
| `fonction` | `fonction` (point de test absent) |
| `largeurs_traits` (obligatoire), `lib_regex`, `empreintes_seulement`, `nombre_traits` | **seulement** pour la violation agrégée `trait de serigraphie < 0.150 mm` : chaque groupe (empreinte, bibliothèque, largeur) de traits sous 0,15 mm doit être accepté par une dérogation décidée ; avec `--pcb`, contrôle par empreinte (`derog_inspecte.cmd_silk`), sans `--pcb`, par largeur seulement ; `nombre_traits` = nombre exact de traits acceptés |

### 1.3 Commande et codes de sortie

```
python COORD\scripts\pcbcheck_derog.py --pcbcheck <pcbcheck.json> --derog COORD\NNN\derogations.json --pcb <le .kicad_pcb mesuré> [--json <sortie.json>]
```

- Une violation est couverte par la **première** dérogation décidée qui correspond ; si plusieurs correspondent : anomalie `chevauchement`.
- Anomalies signalées : `nombre_different` (couvre plus **ou** moins que `nombre_attendu`, avec le sens), `nombre_traits_different`, `uuid_introuvable`, `uuid_ambigu`, `pcb_different` (taille de `--pcb` ≠ `fichier_taille_octets` du JSON, ou nombre de traits différent), `chevauchement`.
- Codes : **0** tout couvert sans anomalie ; **1** au moins une violation NON couverte ; **2** tout couvert mais anomalie(s) ; **3** fichier de dérogations invalide, ou filtre `uuid` sans `--pcb`.
- Critère de fin d'une carte (PROMPT § 4.3) : **code 0** (ou 2 avec chaque anomalie expliquée dans `correction.md`).

### 1.4 Validation de l'outil (FAITS du 16.12.2026)

- `py_compile` + `python -m pyflakes` : 0 message pour `pcbcheck_derog.py`, `pcbcheck_derog_test.py`, `derog_inspecte.py`.
- Test de mutation `scripts\pcbcheck_derog_test.py` sur la copie du 004 (copies `MUTATION_*` dans `004\correction_2026-12-16\derog_test\mutations\`, jamais le fichier du projet) : **11 / 11 PASS** (`mutations\bilan_tests.json`) :

| Cas | Mutation | Résultat |
|---|---|---|
| T0 | état réel | D-004-05 couvre 4, D-004-04 couvre 0, code 1 |
| M1 | 5 segments RJ12 à 0,40 (A09 simulée) | D-004-04 couvre 5/5, non couvertes inchangées (102) |
| M2 | un des 5 à 0,39 | D-004-04 couvre 4, 1 violation 0,39 non couverte |
| M3 | D-004-02/03 passées en « decidee » | violation agrégée des traits couverte (01/02/03 = 1/1/1) |
| M4 | `nombre_traits` 210 au lieu de 211 | anomalie `nombre_traits_different` (trouvé 211) |
| M5 | D-004-05 retirée | 4 violations de bornier non couvertes |
| M6 | un uuid inexistant | anomalie `uuid_introuvable`, D-004-04 couvre 4 |
| M7 | clé `largueur` | code 3 |
| M8 | filtre uuid sans `--pcb` | code 3 |
| M9 | `--pcb` d'une autre taille | anomalie `pcb_different` (881 950 contre 881 940 octets) |
| M10 | `nombre_attendu` 4 pour 5 couvertes | anomalie `nombre_different`, sens « plus » |

## 2. Liste des dérogations nommées

Légende : **décidée** = décision du 16.12 citée ; **proposée** = trouvée par cet agent, sans décision, ne couvre rien tant que le chef de projet ne la passe pas en « decidee ».

### 2.1 Toutes les cartes

| Id | État | Règle | Objet | Valeur | Justification chiffrée | Décision |
|---|---|---|---|---|---|---|
| D-001-01 / D-002-01 / D-003-01 / D-004-01 | décidée | R18 trait de sérigraphie ≥ 0,15 | traits des empreintes de bibliothèque à 0,12 mm : 451 / 298 / 406 / 211 traits (**1 366** en tout), 0 trait de carte à 0,12 | 0,12 mm | 80 % du minimum JLC 0,15 [CAP] ; visuel seulement | **Q2** ; PLAN § 2.9 ; A10 |
| D-00N-02 (4 cartes) | **proposée** | R18 | 3 polygones pleins du logo U4 `00_Misc:LOGO_EPTM_15mm_sérigraphie` (contour −0,000001 mm, `fill yes`) | contour 0 | ce n'est pas un trait : surface remplie ; finesse des détails du logo NON VÉRIFIÉ | aucune |
| D-00N-03 (4 cartes) | **proposée** | R18 | traits B.SilkS à **0,10 mm** de `00_Mecanic:Spacer_M3x10mm` : 36 (001, 6 entretoises) / 24 / 24 / 24 | 0,10 mm | 67 % du minimum JLC ; Q2 ne vise que 0,12 | aucune |

FAIT (contrôle de cohérence) : 1 366 + 4 × 3 (logo) + 108 (entretoises) = **1 486** traits sous 0,15 mm, soit exactement le total de `REGLES_UNIFIEES.md` R18 (490 + 325 + 433 + 238). Les audits attribuaient les 1 486 traits aux empreintes « à 0,12 » : 120 d'entre eux ne sont pas à 0,12.

### 2.2 Carte 001

| Id | État | Règle | Objet | Valeur | Justification chiffrée | Décision | Couvre attendu |
|---|---|---|---|---|---|---|---|
| D-001-04 | décidée | R03 puissance ≥ 1,27 | `+48V` F.Cu **cff5e279** (132,6 ; 127,6)–(132,6 ; 139,1), 11,5 mm (filtre par boîte : TP6 est posé dessus et peut le couper) | 1,00 mm | à 1,27 il manque 0,035 mm contre C14.2 GND_BAT ; 1,00 mm ≈ 2,4 A, fusible T1,6 A | **Q1** | 1 (2 si coupé par TP6) |
| D-001-05 | décidée | R06 | via AUX3 **4b56235b** (147,20 ; 98,50) – R7.2 | 0,800 mm (cuivre 0,450) | aucune position libre dans 2,5 mm ; re-routage seulement | **Q3** | 1 |
| D-001-06 | décidée | R06 | via STR **1f54d28a** (152,70 ; 95,90) – U3.37 (0,850) et C9.2 (0,897) | cuivre ≥ 0,500 | aucune position libre | **Q3** | 2 |
| D-001-07 | décidée | R21 texte cuivre 1,5/0,30 (conseillé) | 5 étiquettes `${VALUE}` TP1–TP5, `BACNAT - 27.11.2026`, `001_Contrôleur_PWM V1` (h 1,4) + TP6/TP7 prévus à 1,4/0,381 | h ≥ 1,0, trait ≥ 0,15 | R21 conseillé ; textes existants en INFO ; aucun minimum JLC du texte cuivre | **A6** | 9 (7 si TP6/TP7 à ≥ 1,5) ; 001 reprise 3 (17.12) : l'étiquette cuivre de TP6 est passée en F.Fab, le nombre attendu au `derogations.json` de la carte 001 passe de 10 à 9 |
| D-001-08 | décidée (DRC) | `courtyards_overlap`, règle J01 `courtyard_clearance min -1.1mm` | 6 paires J2–J8 (pas 2,54 mm, x 126,64) | −1,00 mm | essai : 6 → 0 erreur | « Règles » (J01/J02), 001-A02 | 6 (contrôle drc_copie.py) |
| D-001-09 | décidée (DRC) | `silk_overlap`, règle J02 `silk_clearance min -1.0mm` | contours de sérigraphie J2–J8 | −1,0 mm | essai : 51 → 15 (36 exemptés) ; FINITION 16.12 : 42 avec le Board Setup (`min_silk_clearance` 0,15), tous entre objets de J2–J8 (DRC `audit_JLC`) ; DRC du projet : 0 | idem | 42 (36 avant le Board Setup) |

### 2.3 Carte 002

| Id | État | Règle | Objet | Valeur | Justification chiffrée | Décision | Couvre attendu |
|---|---|---|---|---|---|---|---|
| D-002-04 | décidée | R06 | via OSC1 **95e8b700** (125,10 ; 96,90) – U3.22, U3.23 (non connectées) | 0,627 mm ; cuivre **0,277** | le déplacement casse f9406fcd (−0,66 mm) = re-router le quartz, interdit ; 0,277 ≥ règle TQFP 0,24 (marge 0,037) ; trou–pastille 0,477 | **Q3** | 2 |
| D-002-05 | décidée | R06 | via SPI1_SCK **95c043fb** (134,30 ; 91,80) – U3.38/39/40 (non connectées) | 0,650 mm ; cuivre 0,300 | aucune position dans 3 mm | **Q3** | 3 |
| D-002-06 | décidée | R06 | vias dans le courtyard de U3 (123,3–136,7 ; 85,3–98,7), cuivre ≥ 0,277, hors 95e8b700/95c043fb ; après S2 : **seul le via OSC1 de88887d** (125,70 ; 96,30) reste, avec ses segments 7787ebff / 6af26e5d (note du chef de projet du 002, point 1 : aucun objet OSC1/OSC2 touché) | centre–bord 0,65 ; cuivre **0,30** | avant S2 : 15 paires / 7 vias ; 6 vias déplacés en S2 ; 0,30 ≥ règle TQFP 0,24 ; DRC 0 erreur | **Q3** « vias sous U3 à ≥ 0,277 » + note du chef de projet | **2** (U3.22, U3.23 ; recompté en S2) |
| D-002-07 | décidée | R21 | `BACNAT - 03.12.2026`, `002_Contrôleur_MOTEUR V1` (h 1,4) | h 1,4 | textes du 002 à ne pas modifier | **A6** | 2 |
| D-002-08 | décidée | R21 | étiquettes `${VALUE}` F.Cu des 11 TP (h 1,4, trait 0,381 ; TP14 et TP15 retirés au routage V2 du 17.12.2026, TP7, TP9 et TP11 retirés à la reprise V2 n°2 : 16 → 11) | h 1,4 | même empreinte et traitement que D-004-06 ; le MCP ne change pas la taille d'un texte d'empreinte | **A6** | 11 |

Mise à jour du 16.12.2026 (agent correction 002, étape S2, vers 21:30) : D-002-02 (logo U4, 3 surfaces) et D-002-03 (entretoises 0,10, 24 traits) passées à « décidée » dans `002\derogations.json` (note du chef de projet `002\NOTE_CHEF_DE_PROJET.md` point 3, au titre de Q2) ; D-002-01 : compte 298 confirmé après les 16 TP (325 = 298 + 3 + 24) ; D-002-06 : 0 → **2** (via OSC1 de88887d laissé en place). `pcbcheck_derog.py` fin de S2 (`002\correction_2026-12-16\S2\fin\derog_fin_maj.json`) : 28 violations, 26 couvertes, 0 anomalie, 2 non couvertes = les 2 textes 0,8 mm de 002-A05 (corrigés ensuite dans la même étape).

### 2.4 Carte 003

| Id | État | Règle | Objet | Valeur | Justification chiffrée | Décision | Couvre attendu |
|---|---|---|---|---|---|---|---|
| D-003-04 | décidée | R01 signal ≥ 0,508 | 6 segments F.Cu hors pied du TQFP : B **80777541** (4,24 mm), OSC1 **c1a7a6c5** (2,0), DAC_CS **1127e678** (1,322), **1d1edbb8** (3,2), **54351211** (8,8), **d958b674** (1,131) = 20,693 mm | 0,381 mm (aujourd'hui 0,30) | largeur max sur place 0,397–0,500 ; 0,381 = R02, 3,8 × JLC ; les 4 autres segments à 0,381 (c6ce949a, d618a545, 6944d93f, dc4c3212) sont au pied et non signalés | décision 003 (PROMPT § 3) ; 003-B04 | 6 |
| D-003-05 | décidée | R05 via de signal 0,7/0,3 | 4 vias 1,0/0,5 : IN_OUT **21659f85** (169,2 ; 131,07), CMD_IN **2c6baaf3** (171,5 ; 134,95), CMD_IN **af02c704** (186,2 ; 128,53), CMD_MES **82071a30** (142,0 ; 128,53) | 1,0/0,5 | bornier routé à 1,27 / boucle d'urgence ; ≈ 2,1 A contre 1,5 A | **Q6** ; **A9** | 4 |
| D-003-06 | décidée | R21 | `BACNAT - JJ.MM.AAAA` et `003_Contrôleur_Phares_Aileron[_Urgence] V1` (h 1,4 ; regex qui suit le renommage 003-A10) | h 1,4 | R21 conseillé | **A6** | 2 |

Mise à jour du 16.12.2026 (agent correction 003, fin S1) : D-003-02 (logo U4, 3 surfaces) et D-003-03 (entretoises 0,10, 24 traits) passées à « décidée » dans `003\derogations.json` (note du chef de projet `003\NOTE_CHEF_DE_PROJET.md` point 1, au titre de Q2) ; D-003-01 : compte 406 confirmé après les 7 TP (433 = 406 + 3 + 24) ; D-003-06 : 9 (2 textes + 7 étiquettes `${VALUE}` des TP, entrée mise à jour par la préparation).

### 2.5 Carte 004

| Id | État | Règle | Objet | Valeur | Justification chiffrée | Décision | Couvre attendu |
|---|---|---|---|---|---|---|---|
| D-004-04 | décidée | R01/R02 | 5 segments B.Cu entre les rangées de broches RJ12 : B **abff9094** (153,5 ; 71,5)–(167,1 ; 71,5) et **b95213d6** (152,2 ; 70,2)–(153,5 ; 71,5) sous J9/J11 ; DB0 **9809010e** (116,1→112,1 ; 79,7), **20dc8720** (111,5 ; 79,1→78,7), **f6ba2df5** (111,5 ; 78,7)–(110,5 ; 77,7) sous J1 ; 21,25 mm | 0,40 mm (aujourd'hui 0,508) | largeur max pour 0,30 d'isolation = 2 × (1,27 − 0,76 − 0,30) = 0,42 ; isolations 0,256 → 0,310 (B), 0,286/0,291 → 0,340/0,345 (DB0) ; ≈ 1,2 A | **Q5** (004-A09) | 5 |
| D-004-05 | décidée | R03c bornier | 4 segments 0,508 de bornier de signal : ALARM + **46f6a341** (J4.1, 10,607 mm), PEND + **0de74f12** (F.Cu, J4.2, 3,818), PULSE - **2412f028** (J3.1, 52,4), DIRECTION **960c5d24** (J3.2, 5,374) ; filtre par bornier car 004-A10 déplace PULSE- et DIRECTION | 0,508 mm | quelques mA (ALM 100 mA max, CL86T p. 5) ; 0,508 ≈ 1,5 A | **A4** ; 004-B01 non appliqué | 4 |
| D-004-06 | décidée | R21 | étiquettes `${VALUE}` des 5 TP (h 1,4 prévue par 004-A11) ; titres si repli 1,2/0,25 (004-A12) | h ≥ 1,0, trait ≥ 0,15 | R21 conseillé pour les textes nouveaux | **A6** | 5 (+2 si titres en repli) |

### 2.6 Arbitrages examinés qui ne donnent **pas** de dérogation

- **A1 / Q1** (001, grille 0,30/0,50/1,00) : remplacé par l'élargissement sur place ; seule reste D-001-04.
- **A5** (tolérance 0,01 mm pour 133 segments 0,50 du 001) : caduque, Q1 les passe à 0,508 ; la tolérance de 0,01 mm reste codée dans `regles_unifiees.json` (`tolerance_largeur_mm`).
- **R06 du 004** (Q3) : min 1,046 mm, à garder ≥ 1,0 après les vias 0,7 : pas de dérogation.
- **R06 du 003** : 14 vias déplaçables (plan_3, 0 écart) : pas de dérogation.
- **004-B01/B02/B03** : propositions B non appliquées ; B03 (U04 = 0,35) est appliqué comme règle, pas comme dérogation.
- Points de rapport Q7 (boucle d'urgence, BAC-0501, ALM) : aucune modification de conception, pas de dérogation.

## 3. Résultats sur les cartes (FAITS, 16.12.2026, état **avant** correction)

pcbcheck frais (`pcbcheck.py --rules regles_unifiees.json --card NNN`) sur la copie `derog_test\`, puis `pcbcheck_derog.py --pcb <copie>`. Sorties : `NNN\correction_2026-12-16\derog_test\pcbcheck_frais.json`, `derog_frais.json`, `derog_frais.txt`.

| Carte | Violations pcbcheck | Couvertes | NON couvertes | Détail des couvertes | Anomalies (attendues avant correction) |
|---|---|---|---|---|---|
| 001 | 436 | **11** | **425** | D-001-04 : 1 ; -05 : 1 ; -06 : 2 ; -07 : 7 | D-001-01 0/1 (traits agrégés non couverts : logo + entretoises) ; D-001-07 7/9 |
| 002 | 55 | **22** | **33** | D-002-04 : 2 ; -05 : 3 ; -06 : 15 ; -07 : 2 | D-002-01 0/1 ; D-002-06 15/0 (vias à déplacer par 002-A04) |
| 003 | 103 | **6** | **97** | D-003-05 : 4 ; -06 : 2 | D-003-01 0/1 ; D-003-04 0/6 (segments encore à 0,30) |
| 004 | 106 | **4** | **102** | D-004-05 : 4 | D-004-01 0/1 ; D-004-04 0/5 (encore 0,508) ; D-004-06 0/5 (TP absents) |
| 004, `base_2026-12-16\pcbcheck.json` | 106 | **4** | **102** | identique à la ligne 004 (même fichier, SHA-256 64D0537F…) | identiques |

Les violations non couvertes sont les corrections de la liste A (vias 0,6/0,3 du 004, pistes 0,30 du 001/003, TP absents, textes < 1,0 mm, vias R06 déplaçables) et la violation agrégée des traits (logo + entretoises, § 2.1).

## 4. HYPOTHÈSES

- Le MCP garde l'uuid d'un segment dont il change la largeur (`modify_trace`) : NON VÉRIFIÉ. S'il le recrée, D-003-04, D-004-04 (filtre uuid) couvriront moins que prévu : l'anomalie `nombre_different` le signalera.
- L'empreinte `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` n'a pas de trait à 0,12 (aucune bibliothèque TestPoint dans la liste des traits 0,12 du 001, qui a 5 TP) : `nombre_traits` inchangé attendu sur 002/003. Sur le 004, JP2 (`Jumper:SolderJumper-2…`, qui a des traits 0,12 sur 002/003) l'augmentera.

## 5. RECOMMANDATIONS

1. **Chef de projet** : décider D-00N-02 (logo) et D-00N-03 (entretoises 0,10 mm). Sans décision, la violation agrégée des traits reste NON couverte sur les 4 cartes (code 1). Le mieux est de corriger `00_Mecanic:Spacer_M3x10mm` à 0,15 mm (24 à 36 traits par carte, à la main si le MCP ne sait pas modifier une empreinte) et de passer D-00N-02 en « decidee ».
2. **Agents de correction** : après chaque série, relancer `pcbcheck.py` puis `pcbcheck_derog.py --pcb <fichier de la carte>`. Mettre à jour `nombre_traits` (`derog_inspecte.py --pcb … silk`), les uuid des objets recréés (`derog_inspecte.py --pcb … uuid <préfixe>`) et `nombre_attendu` là où `a_completer` le dit, avec la raison dans `correction.md`.
3. Les étiquettes `${VALUE}` des TP du 002 (16) et du 003 (7) ne sont **pas** couvertes : les poser à ≥ 1,5/0,30 mm (R21), ou ajouter une entrée A6 nommée.
4. D-001-08/09 (J01/J02) se contrôlent par `drc_copie.py` : 0 `courtyards_overlap` et 15 → 0 `silk_overlap` après 001-A07.
