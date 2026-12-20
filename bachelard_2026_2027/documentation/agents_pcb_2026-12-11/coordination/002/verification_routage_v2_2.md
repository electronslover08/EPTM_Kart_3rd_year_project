# Carte 002 : vérification indépendante n° 2 du routage V2 (17.12.2026, après la reprise n° 2)

Vérificateur : agent Sonnet (high), **sans MCP**, lecture seule. Copies et sorties dans `COORD\002\routage_v2\verif_2\` (`projet\` = copie figée des 5 fichiers + `fp-lib-table`, `sym-lib-table`, 4 `lib_*`, `controles\`, `refill_test\`, `photos\`, `diff_*`, `mesures_verif2*`, `chaines_v2.*`). Nouveau script : `COORD\scripts\002_verif_rv2_2_chaines.py` (py_compile 0, pyflakes 0, exécuté). Le projet n'a pas été écrit : SHA du PCB relu à la fin = identique.

## Verdict
**criteres_ok = false**, pour un seul point, mineur et esthétique : critère 6, deux paires de textes de sérigraphie à moins de 0,30 mm (seuil « collé » du script du workflow) : « 5VB » / « 12V » (TP13 / TP3) 0,279 mm, créée par la V2 et non corrigée par la reprise ; « JP2 » / « BUS RS-485 » 0,29 mm, d'avant. Elles ne se touchent pas (DRC `silk_overlap` 0, minimum 0,15 mm respecté) : ce n'est pas un défaut de fabrication. Tout le reste est conforme, y compris l'écart bloquant de la vérification n° 1 (TP7 / TP11 / TP9 retirés).

## FAITS (avec source)

### Identité du fichier (critère 7)
- PCB projet : SHA-256 `9013B824871BA20EF76C66D68BAD831B335057522444B8302DFE8C08F6F20754` (1 268 794 o, 13:07:25) = valeur annoncée par la reprise n° 2 (`reprise_2\final\sha256_pcb.txt`). `.kicad_pro` `AB1C369D…C82A`, `.kicad_sch` `02C27FFA…BB1A`, `Relais.kicad_sch` `C08E7C5C…16BA9` (= sauvegarde générale), `.kicad_dru` `2386A195…36FB` : tous égaux à l'annonce, identiques avant et après mes contrôles (`controles\sha_debut.txt`).
- **Remplissage à jour** : `kicad-cli pcb drc --refill-zones --save-board` sur une copie (`refill_test\`) rend un fichier **identique octet pour octet** (même SHA) ; 9 violations, 0 non connecté.
- `pro_board_setup.py --essai` sur la copie du `.kicad_pro` : « Rien à changer : toutes les valeurs sont déjà aux cibles » (Board Setup 0,381 / 0,35 / 0,5 / 1,0 / 0,15 conservé).
- `*.lck` : 0 sous `Conceptions électroniques\002_Contrôleur_MOTEUR` ; 0 dans tout `Inf-Z_PROJET` à ma recherche. `JETON_MCP.txt` : ligne 002 « jeton libre ».
- Aucun dossier `lib_*` parasite dans `Conceptions électroniques\` (liste relue). Dossier parasite signalé et non supprimé : `COORD\002\routage_v2\simulation\002_ContrÃ´leur_MOTEUR\` (D10).

### Critère 1 : angles (OK)
- `angles_pistes.py` sur le fichier du projet (`controles\ctl\angles.txt`) : **434 segments, 0 hors 45° (0,0 mm), 0 coude aigu, 0 coude hors 45°**, 42 segments < 0,3 mm, 0 arc.
- Recalcul indépendant (`002_verif_rv2_1.py`, `mesures_verif2.txt`) : écart maximal à 0/45/90/135° de **tous** les segments = 5e-12° (0 segment au-dessus de 0,001°) ; 180 coudes, 0 aigu, 0 à 90°. Le « 1 autre » est un artefact de mesure d'angle intérieur d'un nœud (GND 138,863 ; 107,562), aucun segment n'est hors grille.
- Segments < 0,5 mm entre deux nœuds de degré 2 (sans pastille ni via) : 7, **tous examinés avec leurs voisins** (directions lues dans le fichier) : 6 sont des nœuds alignés (un seul virage réel : VDD 7b475177 135→135→90, VDD bdf3fd62 45→45→90, VDD c772c4bf 135→0→0, VDD c97c6462 45→90→90, A 1f1e3247 45→0→0, TX1 3d836096 90→135→135) ; **1 est un vrai chanfrein de deux virages de 45°** : OSC1 32fd6e8a (131,6 ; 95,4)→(131,3 ; 95,1), 0,424 mm, 90°→45°→0°. Ce dernier est le quartz d'origine, **non touché** (diff : aucun objet OSC1/OSC2 en dehors des gouttes régénérées) ; justifié : coin à 90° fait de deux virages de 45° (règle du chef de projet), décision Q3 « ne jamais re-router le quartz », NOTE_CHEF_DE_PROJET.
- `courts.txt` : 69 segments < 0,5 mm (63 sorties de pastille/via, 4 alignés, 2 crochets : OSC1 32fd6e8a, 881c2b0b B 0,100 mm d'origine).
- Largeurs : seulement 0,508 (299) et 1,27 (135) ; aucun net n'a changé de largeur (diff contre l'avant-V2).

### Critère 2 : détours (OK avec réserve documentée)
- **Aucun détour ajouté** : longueur de cuivre par net contre l'original (sauvegarde générale, 0 hors 45° déjà) : +1,35 VDD, +1,10 DIR, +1,09 TX1, +1,62 PCB_ADC, +0,88 CMD_REL_DIR_MAN_RC, +0,65 PCB_OUT, +0,56 DB0, +0,48 CMD_REL_MAN_RC, −0,15 SPI1_SCK, et **+5,00 RX1 = la liaison de TP16** (4,90 mm) ; total +23,4 mm contre l'original (les 14 vias déplacés pour R06 et les liaisons de TP). Contre l'avant-V2 : 1 130,09 → 1 067,07 mm.
- Chaînes posées par la V2 (85 segments, tous encore présents ; `chaines_v2.txt`, longueur / arbre octilinéaire des extrémités libres) : 36 chaînes ; **rapport ≤ 1,30 pour 32 d'entre elles** (BUS_12V, BUS_12V_F, BUS_5V, A, B, GND, CTRL_MES, LOC_5V, PCB_ADC, DIR 1,09, RX1 1,17, DB0 1,18, PCB_OUT 1,21, TX1 1,23, VDD 1,03 à 1,00…). Au-dessus de 1,30 : CMD_REL_DIR_MAN_RC 2,13 (6,28 mm contre 2,95) et VDD 2,06 (5,45 mm contre 2,65), **dus à un passage obligé par un via déplacé** (B.Cu sous le TQFP) : ce n'est pas un détour mais un changement de couche ; SPI1_SCK 1,41 (11,27 mm, 11,42 à l'origine, via 95c043fb imposé par D-002-05) ; VDD 1,376 (4,50 mm contre 3,27, 2 segments) ; CMD_OUT 1,307 (6,12 mm contre 4,68, B.Cu d'origine). Les extrémités « libres » incluent des jonctions avec le routage d'origine : le rapport est une borne haute.
- Rapports par net (pastilles, `004_verifrv2_detours.py` contre l'original) : DIR 2,25, PCB_OUT 1,80, TX1 1,63 ne viennent **pas** de la V2 (mêmes valeurs à l'origine : DIR 2,24 ; longueurs +1 mm seulement). HYPOTHÈSE (NON VÉRIFIÉE par un essai de reroutage) : DIR passe sous le TQFP en B.Cu parce que le F.Cu est saturé autour de U3 ; la distance « libre » ignore le boîtier. Aucune liaison de TP n'est un détour.
- **Liaisons de TP** (cuivre du TP au premier nœud de degré ≥ 3) : TP2 2,19 ; TP3 0 ; TP4 0 ; TP5 4,35 ; TP6 1,30 ; TP8 3,99 ; TP10 0 ; TP13 2,26 ; TP16 4,90 ; TP1/TP12 0 : **toutes ≤ 5 mm**. **TP7, TP9, TP11 sont retirés** (schéma + PCB, diff). 11 TP restent.

### Critère 3 : contrôles automatiques (OK)
- `netcompare.py` : **0 différence** (61 composants, 206 pastilles, 73 nets).
- ERC (`drc_copie.py`, projet complet avec ses tables de bibliothèques) : **0 erreur, 7 avertissements** (lib_symbol_mismatch 6 : JP2, #FLG01, #FLG02, D3, D5, D6 ; multiple_net_names 1 : VDD / +5V), les mêmes qu'avant.
- DRC projet (`.kicad_dru` du projet, **canari OUI 78/78**, refill, parité) : **0 erreur, 0 non connecté, parité 0, 9 avertissements** = `silk_over_copper` de bibliothèque : F1 ×4 (pastille 1 Net-(J10-Pin_2), 0,090–0,094 mm), F2 ×4 (pastille 1 BUS_12V), D2 ×1 (pastille 1 BUS_12V_F), traits d'empreintes, justifiés. `silk_overlap` 0, `courtyards_overlap` 0, 0 `track_angle`.
- `audit_JLC.kicad_dru` : canari OUI, **0 violation cuivre/perçage**, mêmes 9 avertissements, 0 non connecté.
- `pcbcheck.py --rules regles_unifiees.json --card 002` : contour 74,00 × 82,00 fermé {4 droites, 4 arcs} ; 434 pistes (0,508 : 299 ; 1,27 : 135), 0 piste < 508 µm ; vias 78 tous 0,7/0,3 ; trous 143 (78 + 55 + 10) ; **21 violations** (R06 : 7 vias à moins de 1,00 mm d'une pastille d'un autre net, min 0,627 mm ; 13 textes cuivre < 1,5 mm ; 1 groupe de traits de sérigraphie < 0,15 mm). `pcbcheck_derog.py` (`002\derogations.json`, 8 dérogations décidées) : **21 couvertes, 0 non couverte, code 0** (D-002-01 1, 02 1, 03 1, 04 2, 05 3, 06 2, 07 2, **08 11 = 11 TP restants**).
- Points de test requis : GND (TP1, TP12), VDD (TP2), BUS_12V_F (TP3), A (TP4), B (TP5) présents ; 11 TP : TP1-TP6, TP8, TP10, TP12, TP13, TP16.

### Critère 4 : corrections du 16.12 conservées (OK)
- `diff_pcb` contre la sauvegarde générale, contre `_sauvegarde_2026-12-16_avant_routage_v2` et contre `_avant_reprise_v2_2` (fichiers `diff_pcb_vs_*.txt/json`). Reprise n° 2 seule : footprint −3 (TP7, TP9, TP11), segment −5, gouttes +3 −4 ; rien d'autre.
- Contre la générale : arrondis concentriques **conservés** (gr_rect remplacé par 4 gr_line + 4 gr_arc R5 Edge.Cuts ; aucun objet Edge.Cuts dans les diffs de la V2 ni de la reprise) ; 5 gr_poly de la finition ; vias 78 tous 0,7/0,3 ; largeurs 0,508/1,27 ; U3 valeur « PIC18F45K22-I/PT » ; JP2 valeur TERM_RS485 ; textes **BACNAT et V1 : aucun diff** (non déplacés) ; **aucun objet OSC1/OSC2** (segment, via, Y1, C1, C2) modifié (seules les gouttes OSC1/OSC2 sont régénérées) ; « <- ICSP » et « BUS RS-485 » repositionnés au 16.12 (textes lisibles 1,0/0,15) ; JP1 non touché ; Board Setup conservé (voir critère 7).
- Observation hors périmètre V2 (déjà acté par la fabrication du 16.12) : les trous M3 du haut sont en y 76 pour des arcs de centre y 75 (écart 1,000 mm), ceux du bas (105 ; 147) et (169 ; 147) sont concentriques exacts. Non modifié par la V2.
- `diff_sch` : contre l'avant-reprise −3 symboles (TP7, TP9, TP11) et −3 global_label (CMD_MES, LOC_5V, CMD_REL_DIR_MAN_RC) ; contre l'avant-V2 −5 symboles (+ TP14, TP15) et −5 global_label (+ BUS_12V, DIR) ; contre la générale +13 symboles dont 11 TP et 2 #PWR GND, +9 global_label, U3 valeur ; `Relais.kicad_sch` : **0 différence** dans les trois comparaisons. Notes du schéma non touchées. (`.kicad_sch` en fins de ligne LF, anodin.)

### Critère 5 : borniers (OK, 1 question)
Positions et nets lus dans le PCB ; sens lus dans les textes de `Relais.kicad_sch` et placés par coordonnées (« Commande POT Moteur » x 25 / « GND ENTREE MES 5V » x 30 → J2 ; « GND MES SORTIE 5V » x 73 → J3 ; « Commande Avant Arrière » + « IN entrée / OUT entrée » x 108 → J4 ; « IN sortie / OUT sortie » x 152 → J5) et du texte du schéma racine (« 5V alim : pin 8 weidmuller du contrôleur sur le kart ; GND : pin 1 »).

| Bornier | Titre (1,2 / 0,2) | Libellés (1,0 / 0,15, y 140,15) | Pastilles → net | Verdict |
|---|---|---|---|---|
| J4 | INV AV/AR | IN / OUT | 1 CMD_IN, 2 CMD_OUT | exact (« entrée » Avant/Arrière) |
| J5 | CTRL SENS | IN / OUT | 1 CTRL_IN, 2 CTRL_OUT | exact (« sortie » Avant/Arrière) |
| J2 | PÉDALE | GND / MES / 5V PÉD. | 1 GND, 2 CMD_MES, 3 Net-(J2-Pin_3) | exact (POT Moteur entrée) |
| J3 | CTRL ACCÉL. | GND / MES / 5V CTRL | 1 GND, 2 CTRL_MES, 3 Net-(J2-Pin_3) | exact (POT Moteur sortie) |
| J10 | ALIM 5V (1,0 / 0,15) | 0V (pastille 1 GND) / +5V (pastille 2) | Net-(J10-Pin_2) = 5 V via F1 | exact |
- Net-(J2-Pin_3) ne relie que J2.3 et J3.3 (lu dans les pastilles du PCB) : c'est un passage du 5 V du contrôleur vers la pédale ; les deux libellés « 5V PÉD. » / « 5V CTRL » sont cohérents avec cela, mais « CTRL = contrôleur BAC-0501 » et « INV = inverseur avant/arrière » sont **déduits**, NON VÉRIFIÉS : question pour Nathanaël (déjà posée).
- Lisibilité : tailles ≥ 1,0 / 0,15 ; libellés au-dessus du corps de chaque bornier (zoom `zoom_Z1_borniers_bas.png`), 0 texte sur pastille. « J10 ALIM 5V » est serré entre le bornier J10 et F1 (≈ 0,3 mm), à 1,0/0,15 (titres des autres : 1,2/0,2, valeur « conseillée » seulement).
- Observation visuelle : des pistes diagonales passent sous « AV/AR », « OUT » (J4) et « J3 » ; la sérigraphie reste lisible (imprimée sur le vernis), mais le contraste est moindre.

### Critère 6 : sérigraphie (NON rempli à la lettre : 2 paires < 0,30 mm)
- `002_rv2_silk.py` (`controles\ctl\silk.txt`) : **0 texte sous une tête de vis** (disque de 3,5 mm de rayon autour des 4 trous M3 de 3,2 mm : (105 ; 76), (169 ; 76), (105 ; 147), (169 ; 147)), **0 texte sur pastille**, **2 paires collées** : TP13 « 5VB » / TP3 « 12V » **0,279 mm** (TP3 et TP13 déplacés par la V2 ; la reprise a constaté qu'elle ne peut pas décaler l'étiquette `${VALUE}`) ; JP2 / « BUS RS-485 » 0,29 mm (d'avant). Aucune ne se touche.
- Textes BACNAT et V1 : non déplacés et loin des têtes de vis (zoom `zoom_Z7_RX_V1.png` : l'étiquette RX de TP16 est à environ 0,7 mm sous « V1 », sans contact).
- Correction possible par le MCP sans rien casser : décaler TP3 (162,4 ; 121,33) de 0,1 mm dans le sens qui éloigne « 12V » de « 5VB » (la liaison de TP3 est un segment de 0,62 mm à 45°, à recréer) ; déplacer « BUS RS-485 » (gr_text) de 0,1 mm. Les deux sont cosmétiques.

### Critère 8 : visuel (photos et zooms regardés un par un)
Photos `verif_2\photos\002_v2__vue_PCB_dessus.png`, `..._dessous.png`, `..._3D_dessus.png`, `..._3D_dessous.png` (photos_pcb.py sur le fichier figé, SHA avant/après identique). Zooms que j'ai découpés : `zoom_Z1_borniers_bas`, `Z2_J10_F1_gauche`, `Z3_haut_droite`, `Z4_centre_U3`, `Z5_relais_droite`, `Z6_relais_gauche`, `Z7_RX_V1` ; comparé à `verif_1\photos` (état avant la reprise).
- Dessus : routage **uniquement 0 / 45 / 90 / 135°**, coins nets, pistes parallèles alignées et régulières (CTRL_OUT/PCB_OUT, GND/VDD, A/B vers J9/J11, BUS_12V vers F2/D2, MC/TP8, 5VB/12V/TP3 en diagonale propre), arrivées dans l'axe des pastilles, pas de crochet visible, pas de liaison longue vers J2 ni sous U3 (TP7/TP11/TP9 retirés ; « 5VL » n'apparaît plus). Quartz (Y1, C1, C2) propre et inchangé.
- Dessous : plan GND B.Cu plein, **sans île de cuivre** ; liaisons B.Cu courtes (vias R06, boucle d'origine DIR/RX1 sous U3), rien de la liaison de 15,8 mm de RE1.
- 3D dessus : borniers lisibles ; « J10 ALIM 5V » partiellement dans l'ombre du bornier (« J » peu lisible), HYPOTHÈSE d'artefact de rendu ; « 5VB » et « 12V » côte à côte (voir critère 6). Zones blanches (vides de remplissage F.Cu) près de J4/K4 identiques à la vérification n° 1 (d'avant la reprise), sans signalement DRC.

## HYPOTHÈSES
- H1 : les boucles B.Cu de DIR / PCB_OUT / TX1 (ratio net > 1,3) viennent de la saturation du F.Cu sous/autour de U3, non créées par la V2 ; NON VÉRIFIÉ par reroutage.
- H2 : l'ombre sur « J10 » en 3D est un artefact du rendu.
- H3 : « 5V PÉD. » / « 5V CTRL » désignent le 5 V fourni par le contrôleur du kart et renvoyé à la pédale (net partagé J2.3–J3.3).

## ÉCARTS
1. **Critère 6** : « 5VB » / « 12V » 0,279 mm et « JP2 » / « BUS RS-485 » 0,29 mm (< 0,30 mm). Cosmétique, hors défaut de fabrication ; correction proposée ci-dessus.
2. « J10 ALIM 5V » à 0,3 mm de J10 et de F1 : respecte 0,15 mm, imprimable ; en 1,0/0,15 plutôt que 1,2/0,2.
3. Rapports longueur/MST de DIR, PCB_OUT, TX1 > 1,3 : routage d'origine, justification par H1 non prouvée.
4. 9 avertissements `silk_over_copper` de bibliothèque (F1, F2, D2) et 6 `lib_symbol_mismatch` : d'avant, justifiés.
5. Libellés « 5V PÉD. » / « 5V CTRL » et noms « CTRL », « INV » : à confirmer par Nathanaël.
6. Dossier parasite `simulation\002_ContrÃ´leur_MOTEUR\` toujours présent (D10, non supprimé).

## RECOMMANDATIONS
- Si Nathanaël veut un 0 strict sur la sérigraphie : un petit passage MCP (TP3 + 0,1 mm ; « BUS RS-485 » + 0,1 mm), puis `pro_board_setup.py --essai`, gouttes/remplissage sur copie, et ce contrôle refait (SHA du PCB changerait). Sinon, accepter les deux écarts (ils respectent min_silk_clearance 0,15 mm).
- Aucune autre correction n'est nécessaire pour le routage : 0 hors 45°, 0 aigu, DRC/JLC/netcompare/ERC propres, 21/21 violations couvertes.
