# Carte 004 : plan de routage v2, révision 2 (relecture 1, points D1 à D8), 17.12.2026

Agent plan de routage v2 de la carte 004. Aucun outil MCP n'a été appelé (schémas lus par ToolSearch seulement). Aucun fichier du projet n'a été modifié ; rien n'a été écrit dans le dossier de la carte. Travail dans `COORD\004\routage_v2\` seulement.

- PCB du projet contrôlé au début, pendant et à la fin : SHA-256 `664503B697A8916FAD44D7BD452B0735DA4C694441ECB0DD5D17FA763803E3D7` (identique à la photo du 16.12 et à la version 1 du plan) ; aucun `.lck`.
- Le schéma ne change pas : aucun TP n'est retiré.
- La version 1 du plan (08:14) est archivée sans modification dans `archive_plan_v1_08h14\` (PLAN .json/.md, plan_mcp).

Fichiers de cette révision :
- `PLAN_ROUTAGE_V2.json` : données complètes (inventaire, chaînes avant/après, opérations, simulation, appels MCP, images).
- `plan_mcp_r2\appels_mcp.json`, `plan_mcp_r2\appels_mcp_liste.md`, `plan_mcp_r2\cadre_borniers.svg`, `plan_mcp_r2\cumul_L1..L11.json`.
- `simulation\r2_it4\` : copie simulée finale (PCB simulé SHA-256 `CE806DB327E1D2B2C7CFD09B66FA778C142A894612900FD3117D3B08133CAD39`). Itérations : `r2_it1` à `r2_it3`.
- `simulation\r2_lots_b\` : état simulé après chaque lot (`controles_par_lot.txt`). `simulation\r2_lots\` = premier ordre des lots, **refusé** (voir § 8).
- `revision_2\` : inventaire, chemins libres, boîtes de textes, segments courts.
- `images\r2_avant\`, `images\r2_final\` : images regardées.

Scripts nouveaux (`COORD\scripts\`, py_compile + pyflakes : 0 message, exécutés) : `004_rv3_libre.py` (chemin octilinéaire libre et objets bloquants), `004_rv3_plan.py`, `004_rv3_simule.py` (ajoute `gr_poly`), `004_rv3_iteration.ps1`, `004_rv3_lots.ps1`, `004_rv3_plan_mcp.py`, `004_rv3_courts.py`, `004_rv3_textes_bbox.py`, `004_rv3_rapport.py`.

## 1. Inventaire avant (FAITS, `angles_pistes.py`)

| Mesure | PCB actuel | PCB d'origine |
|---|---|---|
| segments | 243 | 234 |
| hors 45° | **23 (53,5 mm)** | 0 |
| coudes aigus | 2 | 2 (doublon GND, DIR dans U2.2) |
| coudes hors 45° | 16 | 0 |
| segments < 0,3 mm | 14 | 13 |

## 2. Méthode des détours (D6) — de pastille à pastille, avec obstacles

`004_rv3_libre.py` remplace les « rapports 1,000 » chaîne par chaîne de la version 1 :
- **L_routée** : longueur routée minimale de centre de pastille à centre de pastille (graphe segments + vias, comme `004_rel1_detours.py`).
- **Tronçon** : le chemin routé ne passe par aucune autre pastille du net, ni à moins de 3 mm de route d'une autre pastille (dérivation). Sinon le couple n'est pas jugé, ses tronçons le sont (bus RS485 J9 → U2 → J11 → TP4 → R5 ; quartz Y1 → C1 → U3).
- **L_libre** : plus court chemin octilinéaire **libre**. A* sur grille de 0,05 mm, 2 couches. Le nombre de vias est limité au nombre de vias du chemin routé. Pas de via dans une pastille CMS du net. Via permis seulement si isolation ≥ 0,35 + 0,30 sur les deux faces et R06 ≥ 1,0. Obstacles : cuivre des autres nets gonflé des isolations du `.kicad_dru` (0,30 ; 0,25 dans le courtyard de U3 ; 0,24 aux pastilles de U3 ; NPTH 0,35 ; bord 0,5) + demi-largeur de piste. Tolérance permissive de 0,01 mm : c'est une borne basse.
- Pour chaque tronçon au-dessus de 1,3, les 2 trajets directs à un coude sont listés avec les objets qui les bloquent (uuid) : `revision_2\inventaire\detours_libre_actuel.txt`, `simulation\r2_it4\detours_libre.txt`.

Le tableau de pastille à pastille du relecteur (`004_rel1_detours.py`) est aussi produit : `simulation\r2_it4\detours_pastilles.txt`.

### Tronçons avant / après (rapport L_routée / L_libre ; limite 1,3)

| Net, tronçon | Actuel | Après | Commentaire |
|---|---|---|---|
| A J11.3 → TP4 | 18,00 / 7,99 = **2,253** | 7,944 / 7,99 = 0,994 | D1, R17 |
| OSC1 Y1.1 → C1.1 | 13,22 / 9,21 = **1,436** | 10,00 / 9,21 = 1,086 | R20 (quartz : la règle de longueur est violée) |
| B J9.4 → U2.7 | 17,05 / 12,92 = **1,320** | 13,18 / 12,92 = 1,020 | R18 |
| A J9.3 → U2.6 | 14,18 / 13,30 = 1,066 (1,39 une fois le net B repris) | 9,87 / 9,72 = 1,015 | R08 (4 vias → 2 sur le net A) |
| TX1 U3.44 → U2.4 | 32,61 / 29,24 = 1,115 | inchangé (1,115) | prouvé, voir ci-dessous |
| LED_PEND U3.4 → R13.1 | 30,53 / 30,30 = 1,008 | 30,53 / 30,23 = 1,010 | prouvé, voir ci-dessous |
| DIR R8.1 → U2.2 | — | 22,88 / 18,72 = 1,222 | ≤ 1,3 |
| BUS_12V J9.1 → J9.6 / J11.1 → J11.6 | 1,072 / 1,022 | inchangés | d'origine, ≤ 1,3 |
| DIR U2.2 → U2.3 | 2,27 / 1,36 = 1,672 | inchangé | artefact de mesure : liaison de 1,10 mm (3a7bc704, d'origine) entre deux pastilles voisines, au bord des pastilles ; la mesure centre-bout gonfle le rapport |

**Preuves pour les détours gardés (D5)** :
- **LED_PEND** (boucle autour du coin haut-gauche de U3) : le chemin libre le plus court avec 2 vias mesure 30,23 mm. Il fait le même tour par la gauche que la piste routée (30,53, rapport 1,010). Aucun chemin plus court n'existe sans déplacer du cuivre d'autres nets.
  - Trajets directs F.Cu bloqués par : LED_ALARM F.Cu 724addb2 (y 72,1, isolation −0,508) ; pastilles U3.1, U3.2, U3.3 (−0,529) ; RX1 238cb1dd ; LED_CCW c199b929 ; DIR 550ca90b.
  - En B.Cu, les horizontales PEND+ 2c04424a (y 72,5, nouvel uuid de R14) et ALARM+ (y 70,2) barrent la route ; il faut passer par leur extrémité gauche.
- **TX1** : chemin libre avec 2 vias de 29,24 mm, rapport 1,115 ≤ 1,3. Trajets directs bloqués par :
  - pastille R9.1 (LED_PULSE) −0,853 ;
  - LED_PULSE a2cfeff3 / 8c1869b1 / f2d48416 ;
  - LED_CW 2dff78c3 ;
  - pastilles D5.2 et D4.1 ;
  - via LED_CCW d2c51a32 et sa piste c783b438 ;
  - GND 25c32295.
- **Chaînes B.Cu de via à via** : LED_PEND 2,19 et TX1 2,06. Ce sont les mêmes boucles d'origine, couvertes par les preuves ci-dessus.

Les couples **non jugés**, parce qu'ils passent par une autre pastille du net :
- A R5.2 → U2.6 (30,79) ;
- A J11.3 → J9.3 (24,69, via U2.6) ;
- B J11.4 → U2.7 (via J9.4) ;
- OSC1 Y1.1 → U3.30 (via C1.1) ;
- DIR R8.1 → U2.3 (via U2.2).

## 3. Règles appliquées

- Directions 0, 45, 90 et 135° seulement ; virages de 45°.
- Aucun angle aigu ; aucun nouveau segment de moins de 0,5 mm.
- Arrivée dans l'axe de la pastille.
- Mêmes couche et largeur (0,508 ; 1,27 pour BUS_12V_F) ; aucun nouveau segment à 0,40 : D-004-04 reste intacte, avec ses 5 uuid.
- Aucun via neuf : 11 vias recréés pour 13 retirés. Le net A perd 2 vias (72e3d98e, 6e0ba236 → 1 via neuf ; 1a768093 retiré).
- Chaque via déplacé est posé sur l'axe d'une de ses pistes.
- Isolations : celles du `.kicad_dru` du projet, et R06 ≥ 1,0.
- Quartz : corrigé uniquement parce que la règle de longueur est violée (1,436). La correction est minimale : même nombre de vias, longueur plus courte.

## 4. Chaînes reprises (avant → après)

R01 et R03–R07, R11–R16 sont repris de la version 1 sans changement (relus). Les isolations sont données dans `simulation\r2_it4\mesures.json`.

| ID | Zone | Avant | Après | Isolation min. / R06 |
|---|---|---|---|---|
| R01 | D7.1 → via GND | via 70b990d3 hors axe | via (145,0 ; 71,0), horizontale y 71,0 | 0,339 / 3,95 |
| R02 (D8) | D5.1 → via a1a3c2f8 | via (144,8 ; 75,75), bcf87501 à 1,58° | via **(144,75 ; 75,75)**, aligné sur D6 (12e8fd7f). D7 (145,0) est imposé (ALARM+ e7ea41fe) | RX1 B.Cu 0,346 / 2,391 |
| R03 | C4.2 → via 9e4243f7 | 2e6715b7 à 1,68° | horizontale y 69,25 | — |
| R04 | C1.2 → via 8ab14d7b | 0e889f97 à 44,33° | via (132,45 ; 86,15) sur l'axe 45° | 0,315 / 2,86 |
| R05 | U3.29 → C3.2 | 2 segments hors 45° | verticale puis 45° | 0,317 ; U3.30 0,271 (U13 0,24) |
| R06 | doublon GND ad125e02 | coude « aigu » | retiré | — |
| R07 | U2.5 → via 4c814d5b | 52e66c3c à 1,51° | horizontale y 81,35 | — |
| **R08** (D5) | net A J9.3 → U2.6 | 9 segments (dont 7 hors 45° et 2 de moins de 0,3 mm) ; aller à gauche jusqu'à x 148,65 puis retour : 14,18 mm, 3 vias | B.Cu : verticale depuis le centre de J9.3, puis 45° **parallèle à la diagonale du net B (1,39 mm)** ; via (154,7 ; 77,6) ; F.Cu qui contourne le via B par la droite (x 155,1) puis arrive en horizontale dans l'axe de U2.6 : 9,87 mm, 1 via. e6af9468 et le via 1a768093 sont retirés | via–BUS_12V 0,315 / R06 1,246 |
| **R09** | via A d28986a0, traversée de BUS_12V | (158,65 ; 79,25), 2 segments hors 45° | via (158,6 ; 79,2) sur l'axe ; une seule F.Cu horizontale y 79,2 depuis le nœud (155,1 ; 79,2) | 0,315 / 2,10 |
| R10 | — | — | remplacée par R18 | — |
| R11–R12 | DIR | 2 segments hors 45° ; coude aigu dans U2.2 | comme la v1 | 0,346 |
| R13 | TX1 | via f89f6c28 hors axe | via (134,65 ; 82,05) sur la diagonale | D3.1 0,321 / 1,164 |
| R14–R15 | PEND+, LED_PEND | vias hors axe | sur les axes d'origine | 0,279 et 0,266 (U12 0,25) / **1,003** et 1,502 |
| R16 | TP3 | liaison 5,5 mm ; « 12V » dans les libellés de J3 | (172,35 ; 102,0) ; liaison verticale de 4,0 mm | — |
| **R17** (D1) | A J11.3 → TP4 | T à 90° (1e66ee78 / 270ae20b) ; 0c608a91 sous R5 jusqu'à TP4, puis retour de 2,5 mm | B.Cu (170,06 ; 72,77) → (170,06 ; 78,96) → (171,3 ; 80,2) (simulation du relecteur, refaite) | TP5.1 1,106 |
| **R18** (D5) | B J9.4 → U2.7 | décrochement d'origine de 0,3 mm entre deux coudes (edd1ba91) ; via 55278bab sous le niveau de U2.7 puis crochet F.Cu : 17,05 mm | une seule diagonale x + y = 221,785, au milieu de J9.5 et J9.6 ; verticale x 149,6 ; diagonale vers le via **(154,0 ; 78,865) sur l'axe de U2.7** ; F.Cu horizontale de 1,276 : 13,18 mm | J9.5 / J9.6 0,333 ; vertical x 149,6 0,306 (même géométrie que l'origine 80e48681) / R06 1,142 |
| **R20** (D5, quartz) | OSC1 Y1.1 → C1.1 | via d3d03fa0 2 mm sous Y1 ; B.Cu qui passe sous C1.1, remonte en diagonale vers le via 67540de8, puis revient en F.Cu (aller-retour) : 13,22 mm | via (128,1 ; 94,0), 0,15 mm sous Y1.1 ; B.Cu verticale x 128,1 ; via (128,1 ; 87,0) ; F.Cu verticale de 1,3 mm dans C1.1 : 10,00 mm. Même nombre de vias (2). OSC2 n'est pas touché | C3.2 0,961 / 1,311 |

**Quartz (HYPOTHÈSE)** : Y1.1 → U3.30 passe de 16,47 à 14,16 mm ; OSC2 (Y1.2 → U3.31) reste à 19,40 mm. L'écart de symétrie passe ainsi de 2,9 à 5,2 mm. Pour un quartz HS de quelques MHz, un tel écart de longueur (quelques dixièmes de pF) est sans effet. La symétrie ne peut être rétablie qu'en reprenant OSC2, ce qui sort de la correction minimale.

**D1, terminaison (HYPOTHÈSE du relecteur, maintenue)** : R5.2 → U2.6 passe de 25,49 à 30,79 mm. Le chemin devient J9 → U2 → J11 → TP4 → R5, ce qui met la terminaison au bout du bus : c'est la topologie RS485 normale. À faire valider par Nathanaël.

### Segments de moins de 0,5 mm après simulation : 16, tous d'origine

Classement fait par `004_rv3_courts.py`, fichier `revision_2\courts_r2_it4.json`.

| Classe | Nombre | Segments | Commentaire |
|---|---|---|---|
| dans la pastille | 5 | 88bcad20, f2d48416, b1b7d818, 8adbffb2, a1f06a13 | — |
| arrivée sur pastille | 6 | f57cca4b (J11.6), 41d656c6 (D2.1), 65761468 (U5.1), 4fa8b268 (C3.1), 94ee0aaa (C6.1), d6d37b17 (R7.1) | — |
| arrivée sur via GND | 2 | 0c15a876, 811a5f14 | — |
| entre deux coudes | 3 | voir ci-dessous | — |

Les 3 segments entre deux coudes :
- **d2c3b694** LED_ALARM : premier coude à 0,35 mm de la pastille fine U3.5 du TQFP (exception de la règle).
- **5f0133da** VDD : sous le corps de U3, à 1,55 mm de U3.27, invisible après montage. RECOMMANDATION : le laisser (route d'origine).
- **20dc8720** DB0 : segment à 0,40 sous J1, couvert par la dérogation D-004-04 (uuid nommé, à ne pas recréer).

Le décrochement d'origine edd1ba91 du net B (0,30 mm) est supprimé par R18.

## 5. Borniers (D2, D4) : fonctions tirées du schéma

FAITS :
- J2 se trouve dans le bloc « Connexions au driver » sous « ALIM ». Nets : VDD (J2.1, +5V) et GND. C'est une **SORTIE** du 5 V de la carte vers le CL86T, pas une entrée.
- J3 (PULSE-, DIRECTION) se trouve sous « Gestion Moteur ».
- J4 (ALARM+, PEND+) se trouve sous « Entrée Données » : ce sont les retours du driver vers le PIC.
- J10 (GND, 5V EXT) est près de la note « 5V alim : pin 8 weidmuller du controlleur sur le kart / GND : pin1 ».

Textes (F.SilkS, `add_board_text`) :

| ID | Texte | Position | Taille | Rôle |
|---|---|---|---|---|
| T01 | DRIVER CL86T | (183,6 ; 67,6) | 1,2 / 0,2 | en-tête du peigne |
| T02 | RETOURS | (183,15 ; 70,2) | 1,2 / 0,2 | J4 : ALM+ / PEND+ venant du driver. Il remplace « SORTIES », qui contredisait « SORTIE 5V » |
| T03 | COMMANDE | (183,7 ; 81,9) | **1,1** / 0,2 | J3. Mesure DRC : à 1,2, le texte mord sur le peigne et sur le cadre de J3 (0,12 < 0,15) |
| T04 | **SORTIE 5V** | (183,65 ; 93,5) | 1,2 / 0,2 | J2 (D2) : dit le sens. Sous l'en-tête DRIVER CL86T et dans son bloc du peigne. « 5V VERS CL86T » (13 caractères) ne tient pas dans les 9,5 mm du bloc |
| T05 | **ENTREE 5V EXT** | (112,0 ; 92,5) | 1,2 / 0,2 | J10, opposé à SORTIE 5V |
| T06 | VERS WEIDMULLER KART | (112,0 ; 94,2) | 1,0 / 0,15 | D4 : d'où vient le câble |
| T09 | PIN1=GND  PIN8=+5V | (112,0 ; 95,65) | 1,0 / 0,15 | D4 : broches du Weidmüller (note du schéma) ; plus de « WEID. » ni de « p8 » isolé |

**Peigne de sérigraphie (D2, D3)**, lot L10 :
- 5 polygones pleins F.SilkS, avec un cœur de 0,10 mm et un contour de 0,15 mm, soit un trait visible de 0,25 mm.
- Une barre verticale en x 178,7, de y 68,95 à 104,05.
- 4 traits horizontaux en y 69,0 / 79,95 / 91,65 / 104,0, de x 178,65 à 188,15.

Effet du peigne :
- Chaque bornier est encadré : la barre à gauche, un trait en haut et en bas, le corps du bornier à droite.
- L'en-tête « DRIVER CL86T » coiffe les trois blocs.
- La barre passe entre « 12V » (TP3, bord à environ 178,2) et « +5V » de J2 : séparation franche (D3).
- Elle sépare aussi les étiquettes GND, A et B des TP1, TP4 et TP5 des libellés de J3 et J4.
- Le MCP n'a pas d'outil de trait : le peigne passe par `import_svg_logo(filled=true, strokeWidth=0.15)` du fichier `plan_mcp_r2\cadre_borniers.svg` (9,5 × 35,1 mm, coin haut-gauche (178,65 ; 68,95)), suivi de `reload_board`.

**Lot conditionnel L11** (HYPOTHÈSE : câblage anode commune du CL86T, manuel p. 9 fig. 3, à confirmer par Nathanaël) :
- « ALM- » en (183,15 ; 97,75) et « PEND- » en (183,15 ; 99,05), sur deux lignes : 9,75 mm sur une ligne, cela ne tient pas.
- « PUL+ DIR+ » en (183,15 ; 102,85) : bas du texte à 103,43, sous le bord de la piste VDD 1eb29a6d (103,565). D7 est réglé.
- GND (a3643244 F.Cu, b320d5e8 F.SilkS) passe de y 96,42 à 96,1 ; +5V (b35dfc31 F.Cu, e22da2b6 F.SilkS) passe de 101,5 à 101,2.
- Le champ « J2 » ne bouge plus (F01 de la v1 est abandonné).

## 6. Sérigraphie

- M01 : « Tout droit ! » c35bd8ec passe en (108,0 ; 89,6).
- M02 / M03 : titre d'identification e434a957 (B.Cu) et c85b35d0 (B.SilkS) passent en (174,8 ; 106,5), hors du disque de la tête de vis M3x4. Le miroir est conservé.
- BACNAT n'est pas touché.

## 7. Points de test

- Aucun TP n'est retiré : les 5 sont requis (GND, VDD, 12 V, A, B). TP3 est déplacé (R16).
- TP4 est maintenant atteint par J11.3 en B.Cu, sur 7,94 mm (vertical puis 45°), puis relié à R5.2 par la F.Cu de 2,5 mm.
- TP5 garde sa liaison de 3,3 mm.

## 8. Simulation sur copie (FAITS, `simulation\r2_it4\`)

| Contrôle | Résultat |
|---|---|
| angles_pistes | 233 segments ; **0 hors 45°, 0 coude aigu, 0 coude hors 45°** ; 9 < 0,3 mm et 16 < 0,5 mm, tous d'origine et justifiés au § 4 |
| drc_copie (dru du projet ; canari OUI 44/44) | **0 erreur, 0 non connecté, parité 0** ; 29 avertissements, les mêmes qu'avant (`004_drc_compare` : 0 seulement avant, 0 seulement après, 0 changé). Ce sont 9 `silk_over_copper` (F1/F2/D2, bibliothèque) et 20 `silk_overlap` (contours des LED), connus et à faire à la main |
| audit_JLC (canari 44/44) | 0 cuivre / perçage ; 29 avertissements de sérigraphie, les mêmes |
| netcompare | 0 différence (52 / 52 / 165 / 58) |
| pcbcheck | 15 violations ; pcbcheck_derog : **code 0, 0 non couverte** (D-004-04 garde ses 5 uuid) |
| ERC | 5 avertissements, inchangés |
| marge d'isolation minimale des nouveaux segments | 0,006 mm (R18 x 149,6 contre J9.5 : 0,306, même géométrie que l'origine) |
| R06 minimum | 1,003 (R14, inchangé depuis la v1) |
| diff_pcb (actuel → simulé) | segment 243 → 233 (+39 −49) ; via 46 → 44 (+11 −13) ; gr_text 29 → 39 (+10, ~7) ; gr_poly 0 → 5 ; footprint ~1 (TP3) ; gouttes régénérées sur la copie |
| SHA-256 du PCB du projet avant et après chaque itération | identique |

Itérations :
- r2_it1 : 3 nouveaux `silk_overlap` (PIN1… contre l'étiquette de J10 ; peigne contre COMMANDE et contre SORTIE 5V). Le chemin libre de A J9.3 → U2.6 tombe à 9,72, ce qui donne un rapport de 1,39 : d'où la nouvelle R08.
- r2_it2 et r2_it3 : COMMANDE frôle le peigne et le cadre de J3.
- r2_it4 : 0 nouvel avertissement.

**Contrôle après chaque lot** (`simulation\r2_lots_b\controles_par_lot.txt`) : 0 erreur et 0 non connecté à chaque lot. Valeurs attendues d'`angles_pistes` (hors 45° / coudes aigus / coudes hors 45° / segments < 0,3) et du DRC :

| Lot | angles_pistes | DRC |
|---|---|---|
| L1 | 20 / 2 / 16 / 14 | 29 |
| L2 | 16 / 1 / 15 / 13 | 29 |
| L3 | 16 / 1 / 15 / 13 | 29 |
| L4 | 10 / 1 / 8 / 11 | **30** : +1 `track_dangling` sur e6af9468, attendu, retiré en L5 |
| L5 | 8 / 1 / 8 / 11 | 29 |
| L6 | 6 / 0 / 6 / 10 | 29 |
| L7 | 4 / 0 / 4 / 10 | 29 |
| L8 | 0 / 0 / 0 / 10 | 29 |
| L9 à L11 | 0 / 0 / 0 / 9 | 29 |

Premier ordre essayé (A avant B, `simulation\r2_lots\`) : 11 erreurs en L3 et L4 (court-circuit A/B avec l'ancien crochet B da7639d2 et le via 55278bab). Le net B passe donc **avant** le net A.

## 9. Plan d'appels MCP (agent d'exécution, sous le jeton)

La liste complète est dans `plan_mcp_r2\appels_mcp_liste.md` et `appels_mcp.json`. Elle compte **134 appels d'écriture** (127 sans L11), plus 11 `modify_trace` conditionnels : un après chaque `add_via`, si la taille rendue est 0,6.

Avant L1 :
1. Vérifier qu'il n'y a aucun `.lck` et que le SHA vaut `664503B6…E3D7`.
2. Écrire dans `JETON_MCP.txt`.
3. Faire la sauvegarde de série `_sauvegarde_2026-12-16_avant_routage_v2\`.
4. Appeler `open_project`, puis `get_backend_state`.

| Lot | Contenu | Appels |
|---|---|---|
| L1 | R01–R03 (GND D7, D5 avec via aligné, C4) | 10 + 2 |
| L2 | R04–R07 | 11 + 1 |
| L3 | R18 (net B) | 14 + 1 |
| L4 | R08 (net A) + pont provisoire F.Cu (155,1 ; 79,2)–(156,8 ; 79,2) | 20 + 1 |
| L5 | retrait du pont (uuid rendu en L4) et de e6af9468 ; R09 ; R17 | 12 + 1 |
| L6 | R11–R12 (DIR) | 10 |
| L7 | R13 (TX1) + R16 (TP3) | 12 + 1 |
| L8 | R14–R15 | 14 + 2 |
| L9 | R20 (quartz) | 12 + 2 |
| L10 | M01–M03, T01–T06/T09, `import_svg_logo` + `reload_board` | 12 |
| L11 | conditionnel J2 | 7 |

**Après chaque lot** :
- `diff_pcb.py` : seulement les uuid du lot ;
- `drc_copie.py` : 0 non connecté et les avertissements du tableau du § 8 ;
- `angles_pistes.py` : les valeurs du § 8.

**Fin** :
1. `refill_zones`, `save_board` (sans argument), `close_project(save=false)`.
2. `pro_board_setup.py`, car `import_svg_logo` réécrit les fichiers.
3. Gouttes et remplissage sur une copie, puis `Copy-Item`.
4. Contrôles finaux du § 8.

## 10. Risques

- `route_trace` arrondit au nm : les extrémités doivent tomber exactement (contrôle par le DRC, `track_dangling`).
- `import_svg_logo` :
  - la correspondance entre la viewBox et `width` et la position n'est pas vérifiée : comparer les coins avec `plan_operations.json` (cadre) à 0,01 mm près, sinon `delete_graphic` ;
  - le fichier passe en LF ;
  - le `.kicad_pro` peut être réécrit (restaurer avec `pro_board_setup.py`).
- Les nouveaux vias n'ont pas de goutte (`free yes`) : ils rejoignent la liste à la main V1-05.
- Marges serrées : R06 1,003 (R14) ; R18 0,306 contre J9.5 ; via A (154,7 ; 77,6) 0,315 contre BUS_12V. Il faut saisir les coordonnées exactes.
- Le nœud A (155,1 ; 79,2) a 3 branches : la verticale, l'horizontale vers d28986a0 et la diagonale vers U2.6.
- « PIN8=+5V » est à environ 0,4 mm du haut de « 5V EXT » (DRC ≥ 0,15, conforme).

## 11. Questions pour Nathanaël

1. J2 : le +5V va-t-il sur PUL+ et DIR+, et le GND sur ALM- et PEND- ? Si oui, faire le lot L11.
2. D1 : accepte-t-il la terminaison R5 en bout de bus (J9 → U2 → J11 → TP4 → R5) ?
3. Titres : « RETOURS » (J4), « COMMANDE » (J3), « SORTIE 5V » (J2), « ENTREE 5V EXT » (J10) lui conviennent-ils ?

## 12. Images (regardées)

- `images\r2_avant\` : `avant_AB_U2`, `avant_U2droite`, `avant_QUARTZ`, `avant_silk_borniers`, `avant_silk_J10`.
- `images\r2_final\` :
  - zooms : `apres_carte`, `apres_AB_U2`, `apres_U2droite`, `apres_QUARTZ`, `apres_U3`, `apres_TX1_LED`, `apres_silk_borniers`, `apres_silk_J10` ;
  - photos : `004_sim_r2_vue_PCB_dessus/dessous`, `004_sim_r2_3D_dessus/dessous`.
- Itérations : `images\r2_it3\`.
- Les zooms « sans remplissage » (`vues\r2_it4_sans_remplissage.kicad_pcb`) montrent les pistes.
