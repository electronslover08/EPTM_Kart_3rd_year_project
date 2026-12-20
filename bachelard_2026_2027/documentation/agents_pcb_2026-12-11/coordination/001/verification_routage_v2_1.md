# Carte 001 - Vérification indépendante n° 1 du routage V2 - 17.12.2026

Vérificateur : Sonnet (high), SANS MCP, lecture seule. Travail dans `COORD\001\routage_v2\verif_1\` (copies, scripts `v1_*.py` py_compile 0, pyflakes : imports inutilisés seulement, exécutés pour de vrai). Aucun fichier du projet modifié ; aucun `*.lck` dans la carte 001 (les `.lck` existants sont ceux de 005, 006 et 999, ouverts par Nathanaël).

**VERDICT : critères_ok = FALSE.** Le routage (critères 1, 2, 3, 4, 7, 8) est conforme. Deux critères ne sont pas remplis : (5) borniers et (6) sérigraphie. Aucun n'est un défaut électrique ; ce sont des défauts de lisibilité / de périmètre.

Fichier contrôlé : `001_Controlleur_PWM.kicad_pcb`, SHA-256 `2B0F38B414CDD2D4BD130B5ECBF88F9CF98BB3679E156FAC614FA7CA74D33992` (1 066 627 o), identique avant et après les rendus et identique à la copie contrôlée. `.kicad_pro` `C4CEE5C1…17F4`, `.kicad_sch` `5F15980C…EB70`, `.kicad_dru` `B4D1774F…AE83` : identiques à la sauvegarde `_sauvegarde_2026-12-16_avant_routage_v2` (PCB de cette sauvegarde = `D2C81214…FCF9`, soit bien l'état de fin du 16.12).

## FAITS (mesurés par moi)

### (1) Angles, coudes, segments courts : OK
- `angles_pistes.py` (tolérance 0,5 deg) sur le fichier du projet : 422 segments, 0 hors 45 deg, 0 coude aigu, 0 coude hors 45 deg, 13 segments < 0,3 mm, 0 arc.
- Mon contrôle indépendant `v1_routage.py` à tolérance 0,01 deg : 0 / 0 / 0 également. Même mesure sur l'avant-V2 : 192 hors 45, 17 aigus, 189 coudes hors 45 ; sur l'origine : 169 / 17 / 174.
- Coudes à 90 deg : 14 au total, dont 12 sont à l'intérieur d'une pastille (centre de pastille : invisibles) ; 2 seulement sont visibles : DIR (157,6 ; 87,044) et VDD (144,175 ; 110,315), exactement ceux justifiés dans le plan (D8c et D9). Aucun autre.
- Segments < 0,5 mm : 20. Classés : 3 entre deux coudes à 0,283 mm, 2e segment depuis une pastille fine du TQFP U3 (DB1, AUX1, THR) = exception admise (>= 0,2 mm) ; les 17 autres ont une extrémité dans une pastille ou sous le cuivre d'un via (0,1 à 0,43 mm, un seul coude réel). Aucun segment < 0,5 mm entre deux coudes visibles hors TQFP.
- Quartz : l'origine avait OSC1 avec 4 segments hors 45 deg (écarts 13,2 / 3,3 / 4,0 deg) et OSC2 avec 4 (5,9 / 7,0 / 21,4 deg). La correction est donc justifiée. Après : OSC1 5 segments, 18,5 mm (21,2 avant) ; OSC2 4 segments, 9,7 mm (10,3 avant) ; largeur 0,508 conservée ; pas de via ajouté.

### (2) Détours : OK avec réserve
- Longueur par net (avant V2 -> après) : aucun net n'est allongé de plus de 0,7 mm (+12V_LOC +0,7 ; Net-(J6) +0,4 ; TX1 +0,3 ; +12V, DIR, VBUS +0,2) ; GND -17,7 mm, VDD -5,1 mm, OSC1 -2,7 mm, +48V -1,0 mm. Longueur totale 1368,2 -> 1339,0 mm. Aucun détour n'a été ajouté.
- Mon ratio par chaîne (longueur / octilinéaire à vol d'oiseau entre extrémités de chaîne) est une mesure grossière : 6 chaînes dépassent 1,3 (J7 2,87 ; J8 2,16 ; RS485_A 1,50 ; GND 1,49 ; VDD 1,41 ; J5 F.Cu 1,32).
- Les boucles J7 (49,8 mm pour 17,4 mm à vol d'oiseau) et J8 (40,6 mm pour 18,8 mm) contournent tout le bloc des embases : c'est la topologie d'origine de Nathanaël (longueur de ces nets 62,8 / 48,3 mm avant, 62,5 / 48,0 mm après). Le plan les justifie par un plus court chemin libre de 49,2 et 36,3 mm (A*). HYPOTHESE : je n'ai pas recalculé ce A* ; je constate seulement qu'elles sont conservées, raccourcies de 0,3 mm et alignées (deux rails parallèles réguliers sur le rendu, B_4).
- RECOMMANDATION : si Nathanaël juge ces deux boucles trop longues à l'œil, c'est une décision de topologie à lui poser, pas un défaut du V2.

### (3) Netlist, ERC, DRC : OK
- `netcompare.py` : 0 différence (72 composants, 229 pastilles, 71 nets).
- `drc_copie.py` projet (règles du projet, canari OUI 117/117, refill, parité) : 17 avertissements (16 `silk_over_copper` = 15 traits d'empreintes F1/F2/F3/D3/C6/U1 + le 2e « * » de U2 ; 1 `lib_footprint_mismatch` U4), **0 erreur, 0 non connecté, parité 0**. ERC : 0 erreur, 1 avertissement (`lib_symbol_mismatch` #FLG01). Aucun texte de carte n'apparaît dans les `silk_over_copper`.
- `drc_copie.py` avec `audit_JLC.kicad_dru` : 65 (6 `courtyards_overlap`, 42 `silk_overlap`, 16 `silk_over_copper`, 1 `lib_footprint_mismatch`), 0 non connecté, 0 violation de cuivre ou de perçage. Les 6 `courtyards_overlap` sont D-001-08 (inchangées).
- `pcbcheck.py --card 001` : 24 violations ; `pcbcheck_derog.py` : 24 couvertes, **0 non couverte**, aucune anomalie (code 0). R06 : 3 vias à moins de 1,0 mm d'une pastille d'un autre net (min 0,8 mm), couverts par D-001-05 / D-001-06 comme avant.
- Isolation 48 V : aucune erreur DRC (règle U11 0,60 mm).

### (4) Corrections du 16.12 conservées : OK
- `diff_pcb.py` sauvegarde avant V2 -> projet, JSON complet : au total 292 ajouts, 403 retraits, 4 modifications, 0 changement d'uuid seul. Seuls changent : segments (534 -> 422), vias (118 -> 117), 2 empreintes (TP3 (122,25 ; 79,25) -> (122,25 ; 79,5) ; TP8 (171 ; 90) -> (171 ; 90,3)), 2 textes de carte ajoutés (« BATTERIE 48 V », « [ 0V | +48V ] ») et 2 déplacés (« ICSP », « PLEIN GAZ = 2,0 ms »). Aucun changement de `setup`, `layers`, zones, contour (4 lignes + 4 arcs concentriques aux M3), autres textes, autres empreintes.
- Largeurs : histogramme 0,508 : 373 / 0,381 : 9 / 1,27 : 39 / 1,0 : 1 ; l'ensemble des largeurs de chaque net est identique à l'avant-V2 (0 net plus fin). Vias : 0,7/0,3 : 105 ; 0,8/0,4 : 10 ; 1,0/0,5 : 2 (identique à l'avant, les vias déplacés gardent leur diamètre et perçage). Aucun net de pastille changé.
- Vias : 6 déplacés (AUX4, GND x3, Net-(J7-Pin_1), RS485_B), 1 supprimé (GND 144,493 ; 108,552), 0 ajouté ; conforme au tableau de `correction.md`.
- `diff_sch` : le `.kicad_sch` est identique octet pour octet à la sauvegarde avant V2 ; contre la sauvegarde générale, seules les modifications du 16.12 apparaissent (TP6-TP8, U3 Value, 3 labels, 3 notes). 8 TP présents, TP requis OK.
- Board Setup : `.kicad_pro` identique (SHA) à celui de la fin du 16.12. Gouttes : 0 zone teardrop avant et après (`legacy_teardrops no`). Aucune empreinte JP sur la carte 001.
- Textes BACNAT - 27.11.2026 et 001_Contrôleur_PWM V1 inchangés (position, taille) ; fusibles F1-F3 et schéma de puissance inchangés.

### (7) Fichier = enregistré, remplissage à jour : OK
- Copie du projet passée au `kicad-cli pcb drc --refill-zones --save-board` (sur COPIE) : fichier résultant **octet pour octet identique** au projet (SHA `2B0F38B4…`) : le remplissage est à jour. 0 `*.lck` dans la carte 001.

### (8) Visuel : routage OK
Rendus dans `verif_1\photos\` (`001_v2v1_vue_PCB_dessus/dessous.png`, `001_v2v1_3D_dessus/dessous.png`) et zooms dans `verif_1\photos\zooms\` (B_1 à B_4, T_1 à T_4), tous regardés. Le routage est propre partout : 0/45/90 deg, coudes à 135 deg, faisceaux parallèles réguliers (U1 côté J4-J6, U3, RS485 vers J9, boucles J7/J8 en deux rails), sorties de pastilles nettes, aucun angle aigu, aucun zigzag. Les 14 sorties de pastilles imparfaites restantes (rapport `sorties.json` : DECALE 6, DEBORDE 2, HORS_AXE 5, COURTE 1 ; décalages de 0,25 à 0,6 mm, débords de 0,07 et 0,09 mm) sont toutes dans le cuivre de la pastille et déjà justifiées dans le plan (pistes 1,27 mm de C14 / U5, TP3, U2, U3.1).

## ECARTS (critères non remplis)

### (5) Borniers : NON REMPLI
- J10 (seul bornier à vis) : OK. Titre « BATTERIE 48 V » et ligne « [ 0V | +48V ] » en 1,5 / 0,25 à droite du corps, hors pastilles ; pastille 1 carrée = GND_BAT = 0V, pastille 2 = +48V_IN = +48 V, cohérent avec le schéma. Réserve : la ligne « [ 0V | +48V ] » est à 8 à 15 mm des vis et n'est reliée à elles que par l'ordre ; les « 0V » / « +48V » d'origine (1,2 / 0,18) restent dans le corps du bornier, cachés après montage.
- J2 à J8 (embases 3 broches du récepteur) : un nom sous forme de `Value` (AUX4, AUX3, AUX2, AUX1, THR, STR, BATT/PROG) mais aucune fonction explicite (volant, accélérateur, phares, avant/arrière, aileron, arrêt d'urgence), aucun libellé par broche (signal / VDD / GND). J9 (RJ12) : « BUS RS-485 » seulement, pas de libellé par contact. J1 (RJ12 ICSP) : « ICSP » seulement. Le plan V2 a décidé de ne traiter que J10 et a posé la question à Nathanaël ; l'exigence « on peut très facilement se tromper sans schéma » n'est donc pas satisfaite sur ces connecteurs. RECOMMANDATION : étiquette de fonction + libellé par broche (au moins sur le côté libre des embases, polarité 5 V / GND), ou réponse de Nathanaël aux questions du plan § 12.

### (6) Sérigraphie : NON REMPLI
- TP6 : deux « 48V » superposés / collés (cuivre F.Cu en (136,5 ; 130,0) et sérigraphie F.SilkS en (135,0 ; 132,1)) ; la seconde étiquette touche la première et mord sur le disque rempli de C14 : lisibilité dégradée (D-R9-1, non corrigé par l'exécutant parce que le MCP ne sait pas le faire ; correction à la main dans `A_FAIRE_A_LA_MAIN.md`, texte de sérigraphie à placer en (136,5 ; 130,0)). Visible sur les rendus 2D et 3D.
- Tête de vis M3 haut-droit (184 ; 75), disque de 3,5 mm de rayon : le « 1 » de « 001_Contrôleur_PWM V1 » entre dans le disque (distance bord du texte - centre du trou 2,4 mm, estimée) ; coupé par la rondelle sur le rendu 3D. Texte à ne pas déplacer (consigne) : SIGNALE.
- Marges faibles (estimées, largeur de texte 0,9 x hauteur par caractère) : étiquette « VDD » de TP3 à 3,8 mm du centre du M3 haut-gauche (marge 0,3 mm, le fond de l'étiquette cuivre touche la rondelle sur le rendu) ; « BUS RS-485 » à 3,8 mm du M3 (184 ; 114) (marge 0,3 mm) ; « ICSP » 4,2 mm (marge 0,7 mm). Les autres textes sont hors des disques (ex. « PLEIN GAZ = 2,0 ms », « BATTERIE 48 V » OK).
- Aucun texte de carte sur une pastille (DRC) ; tailles >= 1,0 / 0,15 (J10 1,5 / 0,25), aucun recouvrement texte-texte de carte.

## HYPOTHESES / LIMITES
- Largeur des textes estimée (pas de mesure de rendu pixel par pixel) ; la distance aux têtes de vis M3 est donc à ±0,3 mm.
- Le plus court chemin libre des boucles J7/J8 n'est pas recalculé ; ratio de chaîne = indicateur seulement.
- ERC et DRC lancés par `kicad-cli` 10.0.8 (le MCP n'est pas utilisé).

## RECOMMANDATIONS
1. Corriger à la main TP6 (2 minutes) : sérigraphie « 48V » sur le texte cuivre ; puis refaire remplissage et DRC.
2. Décider de l'étiquetage de J1-J9 (fonction + brochage) : critère 5 de la passe 2, avec la réponse de Nathanaël sur les fonctions.
3. Pas de nouvelle passe de routage nécessaire : le routage V2 est accepté (critères 1, 2, 3, 4, 7, 8).

Fichiers : `verif_1\angles.json`, `routage.json`, `netcompare.json`, `pcbcheck.json/.txt`, `pcbcheck_derog.json`, `diff_pcb_vs_avant.json/.txt`, `diff_pcb_vs_origine.json/.txt`, `diff_sch_vs_origine.json`, `drc_projet\`, `drc_jlc\`, `refill\`, `textes.txt`, `m3_textes.txt`, `coudes90.txt`, `photos\`.
