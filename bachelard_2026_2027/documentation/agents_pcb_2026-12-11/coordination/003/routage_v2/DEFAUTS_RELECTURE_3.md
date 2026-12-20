# Défauts restants — relecture n° 3 du routage V2 de la carte 003 (verdict : A REPRENDRE)

Source : journal du workflow wf_2343f770-f5c (agent ae81b4e00ebe9f39b), extrait le 17.12.2026 à 11:50.

## Mesures du relecteur
Verdict : à reprendre. Le routage est bon, mais la référence Q6 touche un via neuf posé par le plan, et JP1 n'a pas de repère de position (voir les défauts). Les deux se corrigent par le MCP. Si la référence Q6 est déplacée, et si l'on pose EXT/BUS sur JP1 (ou si Nathanaël décide de ne pas le faire), je peux donner « OK ».

FAITS (relecture n° 3, lecture seule, sans MCP)
- **Fichiers témoins**
  - PCB du projet : SHA-256 B8BC585E…66EA, identique au début et à la fin, 0 fichier .lck.
  - Copie simulée tour5_projet : FC4E8978…94B6, inchangée par mes outils.
- **Angles (angles_pistes.py)**
  - 442 segments. Hors 45° : 0 (0,0 mm). Coudes aigus : 0. Coudes hors 45° : 0. Même résultat avec une tolérance de 0,01° au lieu de 0,5°.
  - Il reste 5 segments < 0,3 mm, tous VDD d'origine : 548a8522, 661c7935, ec5bbf03, f164e607, f42c61a9.
- **DRC (drc_copie.py, règles du projet)**
  - Le canari confirme que le .kicad_dru est chargé (67/67).
  - 0 erreur, 0 non connecté, parité 0.
  - 12 avertissements : 11 silk_over_copper de bibliothèque et 1 lib_footprint_mismatch.
  - ERC : 0 erreur, 11 avertissements.
- **netcompare** : 0 différence (73 composants, 73 empreintes, 252 pastilles, 86 nets).
- **pcbcheck** : 20 violations. **pcbcheck_derog** : 20 couvertes par D-003-01 à 06, 0 non couverte, code 0.
- **Différence avec le PCB actuel (003_rel3_positions.py)** : 22 segments en plus, 24 en moins ; 9 vias en plus, 10 en moins. Tous les objets neufs sont à 0, 45, 90 ou 135° et font la largeur d'origine, 0,508. Le plus court mesure 0,566 mm (TX1).

Zones reprises (zooms regardés un par un)
- **DB1** : B droit de J1.5 (112 ; 89,2) jusqu'au via 49771008 (121,1 ; 89,2), puis F à 45°, parallèle à /MCLR. Le crochet a disparu et le tracé est plus propre que celui d'origine.
- **DB0** : rapport 1,505. L'aller-retour d'environ 1,7 mm est le même qu'à l'origine : DB0 doit croiser /MCLR, et le passage entre les diagonales /MCLR et DB1 ne fait que 0,48 mm. Justifié.
- **CMD_REL_URGENCE** : même topologie qu'à l'origine (vias 284e9262, 0ee2a5d7, e3e851f5, 5a86f14d), avec le via déplacé de 0,075 mm. Le VDD qui passe à x = 129,2 jusqu'à y = 95,2 empêche de monter tout droit. Justifié.
- **TX1** : deux petits pas à 45° de 0,566 mm de part et d'autre du via (137,2 ; 87,6). La solution sans pas, via en (137,2 ; 87,2), laisserait environ 0,08 mm entre la diagonale et la pastille de U3 au-dessus. Le via en (137,6 ; 87,2) serait à 0,7 mm de la pastille de U1 (R06 demande 1,0). Acceptable.
- **RX1, DIR, GND U3.29, GND de la rangée Q** : droits ou à 45°. Les vias RX1 et TX1 sont alignés sur x = 137,2.
- **TP7** : en (144,8 ; 94,0), relié par 2,395 mm en T sur b72c79c5. Les références R8 et D1 sont dégagées.
- **Face B** : le plan GND_BOT est d'un seul tenant. L'îlot sous J6/J7 existait déjà sur le PCB actuel.
- **Corrections du 16.12** : coins arrondis, largeurs et dérogations conservés, aucune perdue.

Borniers, contrôlés contre la netlist exportée par kicad-cli (relecture_3\netlist.xml)
- **J4 « ALIM PHARES »** : + = V_IN (K4.3 / K5.5), − = GND_IN. Exact.
- **J5 « → PHARES »** : + = V_OUT (commun K4.4), − = GND_OUT (K4.9). Exact.
- **J2 « POT. AILERON »** : GND / MES (CMD_MES, K2.3) / 5V. Exact.
- **J3 « CARTE AILERON »** : GND / MES (CTRL_MES, commun K2.4) / 5V. Exact.
  - Le « 5V » de J2 et J3 est le net Net-(J2-Pin_3), qui relie seulement J2.3 à J3.3. La question Q1 reste ouverte.
- **J6 « BP / BP »** : K6.3 et K6.10, contacts repos (NF). **J7 « KART / KART »** : K6.4 et K6.9, communs. Cohérent avec la réponse de Nathanaël, sans polarité.
- **J10 « ALIM 5V EXT. »** : 0V = GND, +5V = F1 puis LOC_5V. Exact.
- Textes en 1,2 / 0,18 (libellés) et 1,2 / 0,2 (titres). Tous lisibles sur la 3D (ombres des relais seulement).

Images (dans COORD\003\routage_v2\relecture_3\)
- photos\rel3_* : photos 2D et 3D de la copie simulée ;
- photos_origine\, photos_actuel\ : vues 2D de comparaison ;
- zooms\ : z01 à z12, plus 3D_borniers_g et 3D_borniers_d ;
- zooms2\ : z13 à z18 (masque et sérigraphie).

Scripts neufs (py_compile et pyflakes OK, exécutés)
- `COORD\scripts\003_rel3_positions.py`
- `COORD\scripts\003_rel3_net.py`
- `COORD\scripts\003_rel3_rogne.py`

HYPOTHÈSES
- Brochage du V23079 : bobine 1/12, communs 4/9, repos 3/10, travail 5/8, déduit de la netlist et du rendu. Les symboles n'ont pas de nom de broche. NON VÉRIFIÉ sur la fiche technique ; la conclusion sur J6/J7 n'en dépend pas.
- La boîte du texte Q6 est calculée pour la police KiCad de 1,0 mm et recoupée sur le zoom à 120 px/mm.

RECOMMANDATIONS
- Ajouter au lot L8 un move_footprint_text pour la référence Q6, et deux add_board_text EXT/BUS près de JP1 (à faire valider), puis resimuler.
- Refaire le zoom autour de (176,75 ; 118,56) et de JP1, et corriger la détection de 003_rel1_textes.

## Défauts
- D1 (BLOQUANT, causé par le plan) : la référence Q6 (texte e3aef201, 1,0/0,15, rotation 270°, position calculée (176,37 ; 119,70), haut du texte à y = 118,82-118,85) chevauche le nouveau via GND 802b2d10 en (176,75 ; 118,5625). Le cuivre du via descend jusqu'à y = 118,91 : recouvrement d'environ 0,06 à 0,09 mm, et le texte n'est qu'à environ 0,13 mm du perçage (le perçage s'arrête à y = 118,71). L'ancien via 8fe205ae, en (176,951 ; 117,864), laissait 0,64 mm. Vu sur relecture_3\zooms2\z13_Q6_via.png (le « 6 » touche le via). Le contrôle 003_rel1_textes du plan annonce « vias 0 » : il ne détecte pas ce cas. Correction : ajouter au lot L8 un move_footprint_text de la référence Q6, au moins 0,35 mm vers le bas (y ≥ 120,05, par exemple (176,37 ; 120,10) ; la pastille la plus proche à gauche s'arrête à x = 175,25), ou passer la référence du côté droit, comme Q7. Ensuite refaire le zoom, mesurer un écart ≥ 0,2 mm au via et à la pastille, et corriger le seuil de 003_rel1_textes (boîte englobante du texte contre le diamètre du via, pas contre le seul perçage). Les vias neufs de Q4 (132,75), Q2 (145,25) et Q7 (188,25) ont été vérifiés : aucun texte au contact.
- D2 (sérigraphie : risque d'erreur de montage, corrigeable) : JP1 (barrette de 3 broches, choix de l'alimentation) n'a aucun repère de position. D'après la netlist : JP1.1 = LOC_5V (J10 « ALIM 5V EXT. » par F1), JP1.2 = VDD, JP1.3 = BUS_5V (U5.3). Le texte « BUS RS-485 » (5742789c, déplacé par le plan en (156,5 ; 95,5)) est juste au-dessus de JP1.1, en (154,33 ; 99,6). Il laisse croire que la position haute (1-2) prend le bus, alors que 1-2 = 5V EXT. Correction proposée : poser « EXT » (1,0/0,15) à côté de JP1.1, vers (157,0 ; 99,6), et « BUS » à côté de JP1.3, vers (157,0 ; 104,7), du côté droit, sur cuivre seulement et hors pastille, puis vérifier au rendu. Sinon, demander à Nathanaël si « BUS RS-485 » doit rester à cet endroit.
- N1 (mineur, pour la cohérence des libellés) : J3 porte « CARTE AILERON » alors que J5 porte « → PHARES ». J3.2 (CTRL_MES) est le commun de K2 qui envoie la mesure vers la carte de l'aileron. « → CARTE AILERON » ferait environ 15,5 mm pour 15,4 mm de bornier, et il reste de la place jusqu'à x = 167,68. Facultatif : le libellé actuel n'est pas faux.
- N2 (mineur) : le titre « ALIM PHARES » (85a370bc) est centré en x = 113,0, alors que le centre de J4 est à x = 114,28. Il commence 1,9 mm à gauche du contour de J4. En le centrant à 114,28, il resterait 1,84 mm avant « → PHARES ». C'est esthétique et facultatif.
