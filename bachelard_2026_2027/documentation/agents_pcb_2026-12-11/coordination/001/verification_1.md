# Vérification indépendante n° 1 — carte 001 (001_Controlleur_PWM) — 16.12.2026

Vérificateur indépendant, **sans MCP** : aucun outil `mcp__kicad__*` appelé, aucun fichier du projet écrit. Toutes les mesures ont été refaites sur les fichiers **enregistrés**. Les copies et les sorties sont dans `COORD\001\correction_2026-12-16\verif_1\`.

Outils utilisés : `kicad-cli` 10.0.8, `drc_copie.py`, `netcompare.py`, `pcbcheck.py`, `pcbcheck_derog.py`, `diff_pcb.py`, `diff_sch.py`, `004_drc_compare.py`, `004_fin_pro_diff.py`. J'ai aussi écrit un script de mesure, `scripts\001_verif1_mesures.py` (lecture seule ; py_compile 0, pyflakes 0, exécuté avec le code 0). Les petits scripts d'appoint sont archivés dans `scripts\001_verif1_*.py` (py_compile 0, pyflakes 0) : `elargit`, `elargit_analyse`, `refs`, `u2`, `svg_png`, `vias_plan`.

**Verdict : `criteres_ok = false`.**
- Les critères 1 à 7 et 9 sont remplis.
- Le critère 8 ne l'est pas, pour une raison de documentation : `correction.md` ne donne aucun statut à 001-A09, 001-A10 et 001-C05.
- Il y a aussi un écart **MAJEUR** de qualité, faisable par le MCP : deux repères de broche 1 contradictoires sur U2.

## 1. FAITS — identité des fichiers contrôlés (critère 7)

| Fichier | SHA-256 mesuré | Taille | Déclaré en fin de FINITION |
|---|---|---|---|
| `001_Controlleur_PWM.kicad_pcb` | `D2C812142DA7F126500142D80343C793311270B5C8B83DC24CA64B05DFD8FCF9` | 1 100 455 o | identique |
| `001_Controlleur_PWM.kicad_sch` | `5F15980C898C83B97DDAB774D037441E7F1A820092FE77ABFF5F7630D24BEB70` | 325 669 o | identique |
| `001_Controlleur_PWM.kicad_pro` | `C4CEE5C13B655CF96C8DB097FFB3D25ACFF65FB0B4CC3417B35995B1780E17F4` | 19 748 o | identique |
| `001_Controlleur_PWM.kicad_dru` | `B4D1774FB6B3FD82F866A5E9FDC21D48A203EFB16A6935636AE23BD0ADE1AE83` | 4 520 o | identique ; comparé octet par octet à `preparation\001_FINAL.kicad_dru` : identique, 0 CR |
| `001\derogations.json` | `0A80B541614995C6A904DE5519C1FD5C2AE5212F6B93F31D6713CFFD5851DA7F` | — | identique |

- **Fichiers `*.lck`** : 0 dans tout le dossier de la carte 001 (`Get-ChildItem -Recurse -Filter *.lck`).
- **Processus KiCad** : aucun.
- **Intégrité du projet** : `drc_copie.py` contrôle les SHA-256 du projet d'origine avant et après le DRC. Les 6 fichiers sont inchangés, aux 2 passages (projet et JLC).

## 2. FAITS — critère par critère

### Critère 1 — netcompare et diff contre la sauvegarde générale

**netcompare** (`netcompare.py --pcb … --sch … --kicad-cli …`) : **0 différence**. Il compte 72 composants, 72 empreintes, 229 pastilles et 71 nets.

**diff_pcb** (`diff_pcb.py --avant <GÉNÉRALE> --apres <projet>`, sortie `verif_1\diff_pcb_generale.txt/.json`).

Résumé par type :

| Type | Avant → après | Détail |
|---|---|---|
| footprint | 69 → 72 | +3, ~27 |
| gr_arc | 0 → 4 | +4 |
| gr_line | 0 → 4 | +4 |
| gr_poly | 0 → 146 | +146 |
| gr_rect | 2 → 1 | −1 |
| gr_text | 8 → 10 | +4 −2 |
| segment | 531 → 534 | +35 −32, 499 largeurs changées |
| via | 118 → 118 | +22 −22 |
| zone | — | 0 modifiée |

En-tête et `setup` : 0 changement. Fins de ligne CRLF conservées (32 076 CRLF, 0 LF seule).

Liste nominative, comparée au plan (`PLAN_MCP.json` + note du chef de projet + lots ARR et FIN) :

- **+3 empreintes** TP6 (132,6 ; 130 ; 0°), TP7 (177,5 ; 119,25 ; 90°) et TP8 (171 ; 90 ; 90°). Elles sont en F.Cu, avec l'empreinte `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm`, sur les nets +48V / +12V / VBUS. **Prévu** : S1-03 et S1-04, contrôle `move_component` 3/3.
- **~27 empreintes**, toutes prévues :
  - 20 champs A07 : C1, C12, C4, C5, C7, C8, R11, R12, R13, R14, R16, R17, R19, R3, R4, R8, Y1, J1, J9 et le 1er « * » de U2 ;
  - U1 et R18 (S3-01-02) ;
  - D1 et C3 (FIN-1) ;
  - C14 (S1-05) ;
  - la valeur de U3 ;
  - le champ Value de J2 masqué (S3-02b).
- **gr_text +4 −2** :
  - « ICSP -> » et « BUS RS-485 » (h 0,8) sont retirés ;
  - « ICSP » (119,5 ; 70,4), « BUS RS-485 » (180,05 ; 107,9 ; 90°) et « BATT/PROG » (119,75 ; 105) sont ajoutés, tous en 1,0 / 0,15 ;
  - E1 « PLEIN GAZ = 2,0 ms » 1,5 / 0,2 est ajouté.
  - `add_board_text` 3/3 et `delete_graphic` 2/2 sont conformes au plan.
- **gr_poly +146** : E2 = 134 polygones B.SilkS, E3 = 12 polygones F.SilkS.
- **Edge.Cuts** : le `gr_rect` 7be2e15e (0,20 mm) est remplacé par 4 `gr_line` + 4 `gr_arc` en 0,15 mm (ARRONDIS).
- **Vias +22 −22** = 19 vias R06 + d5494267 (TP6) + 2 vias GND des coins (ARR-0). Contre le plan : `add_via` **20/20** (position, net, taille et perçage conformes) et `delete_trace` **52/52** (uuid absents du fichier).
- **Segments +35 −32** : `route_trace` **35/35** conformes (net, couche, largeur et extrémités à ±2 µm) ; 32 segments retirés (31 segments + cff5e279).
- **Segments ~499** : seule la largeur change. Contre le plan : `modify_trace` **499/499** conformes.

**Changement non prévu : aucun.**

**Changement prévu mais absent : aucun.** Q4 donnait TP8 en (172,50 ; 90,00) ; il est posé en (171,0 ; 90,0), soit 1,50 mm d'écart. Ce décalage vient du plan, justifié par la simulation (`PLAN_MCP.json` `tp_r28.TP8.deplacement_depuis_audit_mm = 1.5`). R28 est respectée : 3,450 mm (voir le critère 8).

**diff_sch** (`diff_sch.py`, racine) : +9, −0, ~2.
- +3 symboles TP6 « 48V », TP7 « 12V » et TP8 « BUS ».
- +3 `global_label` (+48V, +12V, VBUS).
- +3 textes « raccord : … ».
- ~U3 : Value `PIC18F45K22-IP` → `PIC18F45K22-I/PT`.
- ~rectangle 148de823 : fin 147,32 → 158,75.
- 0 référence en double ; PWR_FLAG 1 → 1 ; #PWR 25 → 25.

Tout est prévu (S1-02). Le schéma est passé de CRLF en LF (17 840 CRLF → 18 137 LF), comme attendu pour les outils de schéma du MCP.

### Critère 2 — ERC

Commande : `kicad-cli sch erc` (lancé par `drc_copie.py`). Résultat : **0 erreur, 1 avertissement**, `lib_symbol_mismatch` sur PWR_FLAG #FLG01 (383,54 ; 48,26).

Le même ERC, lancé sur une **copie** du schéma de la sauvegarde générale (`verif_1\generale_erc.json`), rend exactement le même avertissement. Il existait donc avant les corrections et n'est pas créé par elles.

### Critère 3 — DRC

Commande : `drc_copie.py --projet <projet> --pcb … --sch … --sortie verif_1\drc_projet --nom projet`. Le `.kicad_dru` est celui du projet (`001_FINAL`) avec le Board Setup.

Résultat :
- canari **OUI 118/118** ;
- zones re-remplies, toutes sévérités ;
- **0 erreur, 0 non connecté, parité 0** ;
- **17 avertissements**.

Justification des 17 avertissements :
- **15 `silk_over_copper`** : traits internes d'empreintes (001-C04), à 0,000–0,094 mm des pastilles :
  - F1 ×4, F2 ×4 et F3 ×4 : ce sont des fusibles, interdits de modification ;
  - D3 ×1 ;
  - C6 / F1.1 ×1 ;
  - U1 / F1.2 ×1.

  Aucun outil MCP n'agit sur un `fp_line` (MCP_CAPACITES l. 56). Q2 accepte la sérigraphie de bibliothèque, et JLC rogne ces traits.
- **1 `silk_over_copper`** : 2e « * » de U2 (da4bfd37), à 0,010 mm de R8.2 (GND). Le MCP ne peut pas l'atteindre (voir le critère 10).
- **1 `lib_footprint_mismatch`** : U4, le logo. Mettre à jour depuis la bibliothèque supprimerait les 3 polygones F.Cu du logo (essai FIN-2). Le choix est laissé à Nathanaël.

Remplissage à jour : un DRC **sans** `--refill-zones`, lancé sur la sous-copie (identique au projet, SHA `D2C81214…`), comparé au DRC avec remplissage par `004_drc_compare.py` : 0 violation seulement dans A, 0 seulement dans B, 0 description changée.

### Critère 4 — pcbcheck et pcbcheck_derog

Commande : `pcbcheck.py --pcb … --rules regles_unifiees.json --card 001 --json`. Résultat : **24 violations**.

| Règle pcbcheck | Nombre | Dérogation |
|---|---|---|
| alimentation < 1,27 | 1 | D-001-04 |
| signal < 0,508 | 9 | D-001-10 |
| R06 | 3 | D-001-05, D-001-06 |
| texte cuivre < 1,5 | 10 | D-001-07 |
| traits de sérigraphie | 1 | D-001-01/02/03 |

Commande : `pcbcheck_derog.py --derog 001\derogations.json --pcb …`. Résultat : **24 couvertes, 0 non couverte, code 0**, aucune anomalie.

| Dérogation | Couvertes / attendues |
|---|---|
| D-001-01 | 1/1 (451 traits) |
| D-001-02 | 1/1 |
| D-001-03 | 1/1 (36 traits) |
| D-001-04 | 1/1 |
| D-001-05 | 1/1 |
| D-001-06 | 2/2 |
| D-001-07 | 10/10 |
| D-001-10 | 9/9 |
| D-001-08 (hors pcbcheck) | 6/6 au DRC JLC, tous entre J2 et J8 |
| D-001-09 (hors pcbcheck) | 42/42 au DRC JLC, tous entre J2 et J8 |

Le classement de D-001-08 et D-001-09 a été fait par mon script.

### Critère 5 — DRC JLC

Commande : `drc_copie.py … --dru scripts\audit_JLC.kicad_dru --nom jlc`. Résultat : canari OUI 118/118, 65 violations.

| Type | Nombre | Commentaire |
|---|---|---|
| `courtyards_overlap` | 6 (erreur) | D-001-08 |
| `silk_overlap` | 42 | D-001-09 |
| `silk_over_copper` | 16 | |
| `lib_footprint_mismatch` | 1 | |

**0 violation de cuivre ou de perçage**, 0 non connecté.

### Critère 6 — easter eggs

Il y en a 3, tous en sérigraphie.

| | E1 | E2 | E3 |
|---|---|---|---|
| Contenu | « PLEIN GAZ = 2,0 ms » | « KART A L'ENVERS ? » | damier 8 × 3 |
| Couche | F.SilkS | B.SilkS | F.SilkS |
| Forme | texte 1,5 / 0,20 | 134 polygones pleins, contour 0,15 | 12 polygones, contour 0,15 |
| Boîte (mm) | 151,65–176,35 × 150,39–152,81 | 151,38–176,63 × 150,73–152,48 | 169,25–177,25 × 80,25–83,25 |
| Dimensions | — | hauteur 1,75 mm, trait effectif 0,25 mm (pixel 0,10 + contour 0,15) | carrés de 1,0 mm |
| Distance au cuivre +48V / +48V_IN / +48V_F | 7,522 mm (boîte du texte, par excès) | 7,769 mm | 50,743 mm |

Contrôles faits par `001_verif1_mesures.py` :
- aucune boîte d'easter egg ne coupe la boîte d'un courtyard ;
- aucune pastille de la même face à moins de 3 mm ;
- aucun texte visible de la même face dans la boîte ;
- tous sont à ≥ 3 mm du 48 V.

Avant / après, sur les preuves de S3 : `004_drc_compare.py S3\textes\t1_drc.json` (avant) contre `S3\eggs_apres\eggs_apres_drc.json` donne 0 / 0 / 0, avec 17 = 17. La même comparaison entre `eggs_apres` et mon DRC final donne aussi 0 / 0 / 0. netcompare `eggs_avant` = `eggs_apres` = 0 différence (72 composants).

Rendu indépendant : `kicad-cli pcb export svg --mirror` de B.SilkS (`verif_1\rendus\dessous_miroir.png`). E2 se lit à l'endroit vu de dessous.

### Critère 7 — fichier, remplissage, gouttes, Board Setup

- SHA-256 : voir le § 1. 0 `.lck`.
- Remplissage : DRC avec = sans re-remplissage (voir le critère 3).
- Gouttes : 0 `teardrop` et 0 bloc `teardrops`, dans la sauvegarde générale comme aujourd'hui. Il n'y a donc aucune goutte, ni aucune goutte sans ancrage. Les 22 vias reposés ont l'attribut « libre » (`free`), sans effet électrique.
- Board Setup, lu dans `.kicad_pro` :

| Clé | Valeur |
|---|---|
| `min_hole_clearance` | 0,35 |
| `min_hole_to_hole` | 0,5 |
| `min_text_height` | 1,0 |
| `min_text_thickness` | 0,15 |
| `min_silk_clearance` | 0,15 |
| `silk_line_width` | 0,15 |
| `silk_text_thickness` | 0,15 |
| `min_track_width` | 0,381 |
| `min_copper_edge_clearance` | 0,5 |

`004_fin_pro_diff.py GÉNÉRALE → projet` : exactement ces 8 clés + `net_settings/classes[0]/track_width` 0,3 → 0,508. Rien d'autre.

### Critère 8 — mesures indépendantes

- **Vias (A06)** : les 19 vias R06 du plan sont absents du fichier. Les 20 vias neufs (19 + d5494267) sont aux positions du plan, en 0,7/0,3, sauf les 2 vias VDD en 0,8/0,4. `vias_R06.json` comptait 21 vias en écart ; 19 sont déplacés, et les 2 restants sont AUX3 4b56235b et STR 1f54d28a. pcbcheck R06 = **3** :
  - AUX3 / R7.2 : 0,800 mm ;
  - STR / C9.2 : 0,897 mm ;
  - STR / U3.37 : 0,850 mm.

  Les 3 sont couverts par D-001-05 et D-001-06. **0 non couvert.**
- **Largeurs (Q1)**, histogramme : {0,381 : 9 ; 0,508 : 465 ; 1,00 : 1 ; 1,27 : 59}.
  - Il reste **0 segment à 0,30**, **0 à 0,50** et **0 sous 0,381**.
  - Origine des 341 segments à 0,30 : 327 ont été élargis sur place et 14 ont été recréés à 0,508.
  - Origine des 133 segments à 0,50 : 116 ont été élargis et 17 recréés.
  - Les 56 segments à 1,00 sont passés à 1,27.
- **Segments à 0,381** (liste nominative) :
  - GND 201a4e4f ;
  - RS485_A e51783ac, 573c28ab, 5d6287f6 ;
  - RESET b482fd5c, d1c7547f ;
  - Net-(J3-Pin_1) 23e38237, d4964c4f ;
  - AUX3 b18f7ce4.

  « 0,508 impossible » a été **mesuré** sur une copie (`verif_1\essai_elargi\`) : les 9 segments sont passés à 0,508 dans le fichier de la copie, puis un DRC a été lancé. Chacun crée au moins 1 `clearance` contre un via voisin : 0,2445 à 0,2960 mm pour 0,30 requis, soit 12 violations au total.
- **1,00 mm** : un seul segment, +48V 2c52080c (132,6 ; 139,1)–(132,6 ; 130,0). C'est la moitié basse de cff5e279, coupé au centre de TP6. À 1,27, le même essai donne 0,565 mm contre C14.2 GND_BAT pour 0,60 requis (U11). La moitié haute est à 1,27. Dérogation D-001-04 ; la consigne la numérote D-001-01, c'est une différence de numérotation seulement.
- **TP et R28** : distance du bord de la pastille de 2,2 mm au cuivre nu d'un autre net.

| TP | Net | Valeur | Cuivre nu d'un autre net | Piste sous vernis la plus proche (pour info) |
|---|---|---|---|---|
| TP6 | +48V | 48V | **4,629 mm** (C14.2 GND_BAT) | — |
| TP7 | +12V | 12V | **5,075 mm** (D1.2) | — |
| TP8 | VBUS | BUS | **3,450 mm** (U3.12) | RESET d1c7547f à 0,51 mm |

  Les trois respectent R28 (≥ 2,5 mm). Les étiquettes « 48V », « 12V » et « BUS » sont présentes en cuivre (pcbcheck : 10 textes cuivre) et en sérigraphie (rendu `verif_1\rendus\dessus.png`). Aucun TP n'est sur OSC1 ou OSC2.
- **U3** : Value `PIC18F45K22-I/PT` au PCB et au schéma.
- **A07** : 20/20 champs à la position du plan (±2 µm).
- **A08** :
  - référence U1 en (138,3 ; 114,7) ;
  - « BUS RS-485 » 1,0 / 0,15 à 90° ;
  - champ Value de J2 masqué (`hide`), remplacé par le texte de carte « BATT/PROG » 1,0 / 0,15.
- **C03** : R18 en (146,6 ; 77,85 ; 0°) ; « ICSP » 1,0 / 0,15.
- **FIN-1** : D1 (176,2 ; 114,22) et C3 (156,962 ; 83,212).
- **Règles J01 / J02** : présentes dans le `.kicad_dru`. 0 `courtyards_overlap` et 0 `silk_overlap` au DRC du projet.
- **Contenu du `.kicad_dru`** = `001_FINAL` :
  - U02 = 0,381 ;
  - U04 = 0,35 ;
  - U12 limitée à `A.Layer == 'B.Cu'` ;
  - U13 utilise `memberOfFootprint('U3')` ;
  - U10 et U11 sont en dernier.
- **Classe Default** : 0,508 / 0,30 / 0,7 / 0,3.
- **Textes BACNAT et V1** : les 4 `gr_text` (F.Cu et F.SilkS) sont identiques, sous-arbre par sous-arbre, à la sauvegarde générale.
- **Fusibles** : F1, F2 et F3 sont identiques, sous-arbre par sous-arbre.
- **Quartz** :
  - 16 segments OSC1 et OSC2, mêmes uuid, géométrie identique ;
  - seule la largeur change, de 0,30 à 0,508 (Q1) ;
  - 0 via ;
  - Y1, C1 et C2 n'ont pas bougé.
- **Face B en miroir** : les 43 textes visibles de face B sont tous en miroir. Aucun texte de face F n'est en miroir. Textes de sérigraphie : hauteur minimale 1,0, trait minimal 0,15.
- **Contour** :
  - 4 lignes + 4 arcs, 0 extrémité non appariée, aucun autre objet sur Edge.Cuts ;
  - 114–189 × 69–157, soit **75,00 × 88,00 mm** (avant : `gr_rect` (114 ; 69)–(189 ; 157)) ;
  - trait 0,15 ;
  - arcs de R 5,000 :

| Coin | Trou | Distances trou–bords (x / y) | Centre de l'arc | Écart arc–trou |
|---|---|---|---|---|
| bas-gauche | M3x5 (119 ; 152) | 5 / 5 | (119 ; 152) | **0,000** (concentrique) |
| bas-droit | M3x6 (184 ; 152) | 5 / 5 | (184 ; 152) | **0,000** (concentrique) |
| haut-gauche | M3x3 (119 ; 75) | 5 / 6 | (119 ; 74) | **1,000 mm** (tangent, rayon = min(5 ; 6) = 5, écart rapporté) |
| haut-droit | M3x2 (184 ; 75) | 5 / 6 | (184 ; 74) | **1,000 mm** (tangent, rayon = min(5 ; 6) = 5, écart rapporté) |

  Distance du cuivre au bord (axe du contour) :
  - remplissage : 0,500 (zone GND, F.Cu) ;
  - pastille : 0,85 (F3.1) ;
  - via : 0,95 ;
  - piste : 1,365.

  Le minimum est 0,500 ≥ 0,5, et le DRC ne compte aucun `copper_edge_clearance`.
- **Statuts dans `correction.md`** :
  - présents pour A01–A08, A11, C01–C04 et C06 ;
  - **absents pour 001-A09 (BOM), 001-A10 (fabrication) et 001-C05 (traits 0,12)** : écart V1-02.

### Critère 9 — rien de supprimé, rien d'interdit

- Les **110 fichiers** de la sauvegarde générale (dossier de la carte) existent tous encore : 0 manquant.
- 4 fichiers ont un contenu différent : `.kicad_pcb`, `.kicad_sch`, `.kicad_pro` et `.kicad_dru`. Ils sont tous attendus.
- Le fichier le plus récent de la sauvegarde générale date de 16:09:10. Elle n'a pas été touchée après sa création.
- Hors périmètre : 004_Contrôleur_Direction_PROTO (dernier fichier : 11.12), xxx_modele_pcb (10.12), doc\Devis (10.12) et doc\compte_google_commandes (02.12) sont intacts. 005_Contrôleur_LEDS contient un `~005_Contrôleur_LEDS.kicad_sch.lck` de 11:03 : il est hors de la carte 001, je n'y ai pas touché.
- Aucune modification interdite :
  - fusibles, schéma de puissance, BACNAT et V1 inchangés ;
  - pas de TP sur OSC1 ni OSC2 ;
  - quartz ni déplacé ni re-routé ;
  - brochage RJ12 inchangé : J9 = VBUS/GND/A/B/GND/VBUS et J1 = RESET/VDD/GND/DB0/DB1/NC, d'après pcbcheck.

### Critère 10 — points laissés « à la main »

- **2e « * » de U2** : vraiment impossible par le MCP. J'ai lu `C:\Users\Student\Documents\KiCAD-MCP-Server-stable\python\commands\component.py` : `move_footprint_text` (l. 1532–1597) appelle `_find_footprint_text` (l. 2615–2642), qui rend le **premier** texte dont le contenu vaut « * ». Il n'y a ni paramètre uuid, ni index, ni changement de contenu. Ce point reste à la main.
- **15 traits d'empreintes (001-C04)** : aucun outil sur les `fp_line` (MCP_CAPACITES l. 56). 12 de ces traits sont sur des fusibles, qu'il est interdit de modifier. Impossible par le MCP.
- **`lib_footprint_mismatch` U4** : `edit_component` existe, mais il supprime le logo cuivre (essai FIN-2 annulé). C'est une décision de conception, pas une impossibilité.
- **`lib_symbol_mismatch` #FLG01** : `update_symbol_from_library` existe, mais il ne résout pas ce cas pour PWR_FLAG (MCP_CAPACITES l. 81, mesuré sur une autre carte). Cet outil n'a pas été essayé sur une copie du 001.
- **Vias « libres »** : facultatif, sans effet.

## 3. ÉCARTS

| ID | Gravité | Constat | Correction demandée | Faisable par MCP / exception |
|---|---|---|---|---|
| V1-01 | **MAJEUR** | Le 1er « * » de U2 (650e2abf), repère de broche 1, a été déplacé comme prévu par l'audit en (146,75 ; 94,3 ; 90°). Ce point est **sous le corps** de U2 (Fab 143,90–150,10 × 90,30–95,30), à 2,51 mm de U2.5 (GND) et 3,00 mm de U2.4, loin de la broche 1 (149,72 ; 90,90). Le 2e « * » (da4bfd37) reste, lui, à 1,70 mm de la broche 1. La face B porte donc **deux repères de broche 1 contradictoires** (rendu `verif_1\rendus\dessous_miroir.png`). Risque : MAX485 monté tourné de 180° (HYPOTHÈSE). | `move_footprint_text(reference="U2", field="*", visible=false)`, qui masque le 1er « * », le seul atteignable. Le repère restant (da4bfd37) est le bon. Ensuite : remplissage, `drc_copie.py` (projet + JLC), netcompare, pcbcheck_derog. Variante : reposer le 1er « * » près de la broche 1, dans une zone libre vérifiée par DRC. Le 2e « * » reste à supprimer à la main. | oui |
| V1-02 | MINEUR | `correction.md` ne donne aucun statut à 001-A09 (BOM), 001-A10 (fabrication) ni 001-C05 (traits 0,12) de la liste A/C. Le critère 8 n'est donc pas rempli. | Ajouter au tableau récapitulatif : A09 et A10 « SANS OBJET : décision de Nathanaël du 16.12, 21:55 (pas de Gerber ni de BOM ; implantation seulement) » ; C05 « DÉROGATION D-001-01 (Q2), 451 traits, pcbcheck_derog 1/1 ». | oui (édition de `correction.md`) |
| V1-03 | MINEUR | La référence R17 (B.SilkS), à la position prévue par A07 (150,35 ; 102,8), est à 3,58 mm de ses propres pastilles et à 1,80 mm de celles de C13. Le lecteur peut l'attribuer au mauvais composant. | Rapprocher la référence R17 de R17 (`move_footprint_text`, position libre vérifiée par DRC), ou accepter. | oui |
| V1-04 | MINEUR | Q2 demandait de corriger les 75 avertissements de sérigraphie : il en reste 16 `silk_over_copper`. 15 sont des traits internes d'empreintes (dont 12 sur des fusibles) et 1 est le 2e « * » de U2. | À la main (Pcbnew et bibliothèques), ou accepter (JLC rogne) ; c'est déjà dans `A_FAIRE_A_LA_MAIN.md` § 5. | non (aucun outil sur les `fp_line` ni sur le 2e « * » ; fusibles interdits) |
| V1-05 | MINEUR | `lib_footprint_mismatch` U4 : décision laissée à Nathanaël (garder le logo cuivre ou mettre à jour). | Décision de Nathanaël. | non (l'outil existe, mais il supprime le logo cuivre) |
| V1-06 | MINEUR | `lib_symbol_mismatch` #FLG01, existant au départ. `update_symbol_from_library` n'a pas été essayé sur une copie du 001. | Facultatif : essai sur une copie ; sinon Eeschema « Mettre à jour depuis la librairie ». | non (inefficace selon MCP_CAPACITES l. 81) |
| V1-07 | MINEUR | Quartz : les 16 segments OSC1 et OSC2 ont été élargis sur place, de 0,30 à 0,508 (Q1), sans déplacement ni re-routage. La consigne dit « jamais toucher le routage du quartz » : l'interprétation reste à confirmer. Effet estimé à +0,10 pF environ (HYPOTHÈSE de S2). | Faire confirmer par Nathanaël. Revenir à 0,381 serait faisable par `modify_trace` (0,30 est interdit par U02). | oui |

## 4. HYPOTHÈSES

- H1 : les boîtes de texte de `001_lib.text_box` sont approchées par excès (police KiCad). La distance de E1 au 48 V (7,522 mm) est donc prudente ; la valeur de S3 est 7,622 mm.
- H2 : le risque de montage de V1-01 suppose que le monteur repère la broche 1 sur la sérigraphie. Le « * » sous le corps disparaît une fois le composant posé, mais il est visible avant la pose.
- H3 : la distance du cuivre au bord est mesurée depuis l'axe du trait Edge.Cuts, comme le DRC. Le remplissage est contrôlé par ses sommets et ses arêtes à moins de 3 mm du bord.
- H4 : les courtyards sont comparés par leur boîte englobante. C'est prudent : un « non » est sûr.

## 5. RECOMMANDATIONS

1. Corriger V1-01 par le MCP (1 appel `move_footprint_text … visible=false`), puis refaire les contrôles : `drc_copie.py` (projet + JLC), netcompare, pcbcheck_derog et `pro_board_setup.py --essai`.
2. Compléter `correction.md` (V1-02) pour A09, A10 et C05.
3. Facultatif : V1-03 (référence de R17) ; faire valider V1-07 (largeur des pistes du quartz) par Nathanaël.
4. À la main, en une session KiCad : supprimer le 2e « * » de U2, décider pour U4, et éventuellement corriger les bibliothèques (traits à 0,15).

## 6. Fichiers de preuve (`COORD\001\correction_2026-12-16\verif_1\`)

- `drc_projet\projet_resume.txt/.json`, `projet_drc.json`, `projet_erc.json` ;
- `drc_jlc\jlc_resume.txt`, `jlc_drc.json` ;
- `sans_refill_drc.json`, `compare_refill.json` ;
- `netcompare.json` ;
- `pcbcheck.json`, `derog.json` ;
- `diff_pcb_generale.txt/.json`, `diff_sch_generale.txt/.json` ;
- `pro_diff.txt` ;
- `generale_erc.json` ;
- `mesures.json/.txt` ;
- `essai_elargi\` (copie élargie, `drc.json`, `analyse.txt`) ;
- `refs_ambiguite.txt` ;
- `compare_eggs.json` ;
- `rendus\dessous_miroir.png`, `dessus.png`, `dessous_cu_miroir.png`.
