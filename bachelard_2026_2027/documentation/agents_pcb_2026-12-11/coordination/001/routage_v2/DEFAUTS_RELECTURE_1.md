# Défauts restants — relecture n° 1 du routage V2 de la carte 001 (verdict : A REPRENDRE)

Source : journal du workflow wf_2343f770-f5c (agent a32e790295ef80d93), extrait le 17.12.2026 à 11:50.

## Mesures du relecteur
Relecture n° 1 du routage V2 de la carte 001, faite sans MCP sur la copie simulée du plan (SHA 29FE03E2…ACBF). Verdict : A REPRENDRE. La copie respecte bien les angles (0 hors 45 deg), mais 11 défauts corrigeables restent sur les arrivées de pastilles et les crochets, plus 1 recommandation d'étiquetage (J10).

FAITS (mesures refaites) :
- PCB du projet inchangé : SHA D2C81214…FCF9, aucun *.lck.
- angles_pistes.py : 432 segments ; 0 hors 45 deg ; 0 coude aigu ; 0 coude hors 45 deg ; 17 segments < 0,3 mm.
- Mon script 001_rel1_revue.py :
  - virages : 201 à 45 deg et 1 à 90 deg (DIR en (157,6 ; 87,044)) ;
  - 23 segments < 0,5 mm, dont 3 entre deux coudes : DB1, AUX1 et THR à 0,283 mm, 2e segment depuis une pastille de U3, exception admise ;
  - 2 bouts dépassent du cuivre du via : J7 192ab9db de 0,136 mm, DIR 4a4fda67 de 0,10 mm ;
  - largeurs identiques à celles du 16.12 par net et par couche ;
  - 118 vias, aucun nouveau, 2 déplacés (830205f0, 7d5c12fd).
- drc_copie.py (canari OUI 118/118) : 0 erreur, 0 non connecté, parité 0. 31 avertissements : 16 silk_over_copper, 1 lib_footprint_mismatch, 14 lib_footprint_issues. ERC : 28 avertissements, 0 erreur.
- netcompare : 0 différence (72 composants, 229 pastilles, 71 nets).
- pcbcheck : 24 violations. pcbcheck_derog : 24 couvertes, 0 non couverte, code 0.
- diff_pcb hors pistes : seuls TP3 (+0,25 mm), ICSP, TP6, les 2 textes J10 et les 2 vias ont changé. Contour, coins arrondis M3, zones, textes BACNAT/V1, fusibles et schéma sont conservés.

Libellés vérifiés contre le schéma : J8 AUX4, J7 AUX3, J6 AUX2, J5 AUX1, J4 THR, J3 STR, J2 BATT/PROG, J10 « 48V IN » (1 = GND_BAT, 2 = +48V_IN), et les étiquettes des TP A, B, GND, 12V, BUS, VDD et 48V sont justes.

Accepté après contrôle :
- Le 90 deg de DIR : un chanfrein passerait à moins de 0,3 mm du via GND f0757b3a.
- Les crans de 0,2 mm en sortie du TQFP : le pas de 0,8 mm ne laisse que 0,292 mm d'isolation sans eux.
- Les boucles J7 (49,9 mm), J8 et l'épingle J5 en F.Cu : elles sont imposées par l'ordre croisé des vias J4/J5 et par la topologie de Nathanaël. C'est à lui de dire s'il accepte de changer cette topologie.
- Le contournement GND U3.29 → C4.2 (D-001-10) et le quartz (OSC1 et OSC2 raccourcis).

HYPOTHESES / NON VERIFIE :
- Les corrections proposées sont chiffrées par mon calcul géométrique. Elles n'ont été ni simulées ni passées au DRC.
- Dans la simulation, masquer TP6 avec move_footprint_text visible=false a changé le fp_text « ${VALUE} » en property « Field4 » masquée. Je n'ai pas vérifié que le MCP réel fait la même chose.
- Les arrivées à 45 deg sur les 0603/0805 et les pastilles traversantes carrées (environ 40, tolérées par le plan pour les pastilles ≥ 1 mm) ne sont pas comptées comme défauts. Elles sont conformes à l'interprétation du plan, qui reste à confirmer par le chef de projet.

Fichiers produits (lecture seule du projet) :
- dossier N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\001\routage_v2\relecture_1\ :
  - angles.json, revue.json, pcbcheck.json, pcbcheck_derog.json, netcompare.json, diff_hors_segments.json ;
  - drc\rel1_resume.txt ;
  - photos\001_rel1_*.png (2D et 3D, dessus et dessous) ;
  - zooms\B_*.png, F_*.png, BX_*.png, FX_centre.png (toutes regardées) ;
- script N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\_agents_pcb_2026-12-11\coordination\scripts\001_rel1_revue.py (py_compile et pyflakes OK, exécuté).

## Défauts
- D1 - Net-(J8-Pin_1), B.Cu, arrivée sur J8.1 (126,64 ; 87,38). La verticale 636dae70, x = 125,8 entre y = 84,10 et 86,54, longe le bord gauche de la pastille de 1,7 mm et arrive dans son coin supérieur gauche, à 0,84 mm de l'axe. Elle est suivie de dbc94bc4, dans le cuivre de la pastille. Le défaut vient de l'origine et n'a pas été repris. À faire : prolonger la diagonale 6fde6616 (x - y = 41,7) jusqu'à (126,64 ; 84,94), puis descendre en verticale x = 126,64 jusqu'au centre de J8.1, et supprimer 636dae70 et dbc94bc4. Isolations calculées : 0,48 mm avec la diagonale J7 (x - y = 43,1), comme aujourd'hui ; 0,95 mm avec la verticale J7 x = 128,1.
- D2 - Net-(J7-Pin_1), B.Cu, U1.6 (133,35 ; 103,965). L'horizontale 8399741f est en y = 104,2 : elle est décalée de 0,235 mm par rapport à l'axe de la pastille et dépasse de 0,19 mm sous son bord (cran visible). À faire : déplacer le via 13a40136 de (131,3 ; 104,2) à (131,485 ; 103,965). Ce point est à la fois sur l'axe de U1.6 et sur la diagonale F.Cu 79504020 (x + y = 235,45). Refaire l'horizontale B.Cu en y = 103,965, prolonger 79504020 et supprimer ea7565eb (0,05 mm). R06 calculé : 1,28 mm de U1.5 et de U1.7, 1,35 mm de R14.1. Le via J8 voisin passe de 0,56 à 0,62 mm.
- D3 - Net-(J3-Pin_1), B.Cu, U1.2 (133,35 ; 109,045). L'horizontale f11b4d87 est en y = 109,3, soit 0,255 mm hors de l'axe (cran visible). À faire : tracer l'horizontale en y = 109,045 de U1.2 jusqu'à (131,555 ; 109,045), puis la diagonale x + y = 240,6 jusqu'au centre de R9.1 (130,6 ; 110,0). Supprimer f11b4d87 et 35391283 ; garder d4964c4f (0,381 mm, D-001-10).
- D4 - RS485_B, coude en V autour du via dbaf4cb2 (181,0 ; 101,6). La verticale 537cab38 (x = 181,6) part à 45 deg vers la gauche jusqu'au via (0a57ae29), puis repart à 45 deg vers la droite jusqu'à R4.2 (968a362e) : demi-tour de 90 deg au via et arrivée en biais sur R4.2. Le défaut vient de l'origine. À faire : déplacer le via sur l'intersection des axes, en (181,6 ; 101,6). Ce n'est pas un via de dérogation R06 (R06 : 1,14 mm de R5.2). Ensuite : prolonger 537cab38 jusqu'au via ; prolonger la F.Cu 7096b363 jusqu'à x = 181,6 ; tracer la diagonale (181,6 ; 101,6)-(182,8 ; 102,8) puis la verticale jusqu'au centre de R4.2 (182,8 ; 103,8) ; supprimer 0a57ae29 et 968a362e. Isolation calculée avec R5.2 : 0,74 mm.
- D5 - Puissance, la piste de 1,27 mm déborde de 0,24 mm hors des pastilles, alignée sur U5 et non sur C14 ni D3. GND_BAT, B.Cu : 09535ab0 et 68a9f40a en y = 137,22 dépassent sous D3.2 (bord bas 137,61) et hors de C14.2. +48V, B.Cu : 3c0d7847 en y = 142,3 dépasse au-dessus de D3.1 (bord haut 141,91). +48V, F.Cu : 9ef7c2a7 en y = 142,3 dépasse sous C14.1 (bord bas 142,7). Les crochets 5dcf47f8, 630650ad, e287f524 et 053a5df8 s'ajoutent. À faire : GND_BAT B.Cu en une seule horizontale y = 136,90 de C14.2 à D3.2 (passe par U5.2, décalage de 0,32 mm, tout dans le cuivre). +48V F.Cu de C14.1 à U5.1 en y = 142,0. +48V B.Cu de U5.1 à D3.1 en y = 142,6. Ces trois positions sont calculées sans débordement ; contrôler ensuite l'isolation de 0,60 mm du 48 V au DRC.
- D6 - +48V_F, B.Cu, de F3.2 à D2.1. L'horizontale 49b8cff9 est en y = 125,3, décalée de 0,3 mm de F3.2, et finit par une marche à 45 deg (ec4eaf1d) dans le coin de D2.1. À faire : une seule horizontale y = 125,0 (axe de F3.2 et de b7439ffe) jusqu'à la barre D2.1-D2.3 (94d82b3e, x = 126), en jonction en T sur le même net et à la même largeur de 1,27 mm. D2.2 (+48V) reste à 2,4 mm.
- D7 - +12V_LOC, B.Cu, sortie de U6.1 (127,25 ; 117,0 ; pastille 1,5 x 2,5 verticale). La diagonale 477a4cc3 sort de la pastille par le coin, en biais. À faire : verticale de U6.1 jusqu'à y = 118,75, puis 45 deg jusqu'à (128,11 ; 119,612), puis l'horizontale d42af216 existante. Isolations calculées : 1,0 mm de U6.2 et 0,87 mm de D2.3.
- D8 - SOIC U1/U2, arrivées à 45 deg en bout de pastille, contraires à la règle du plan lui-même (« TQFP/SOIC = grand axe »). Pistes concernées : U1.13 33f42201, U1.15 b18cadbb, U1.16 db3bed8f, U1.17 9cb08485, U1.18 6da2f87a, U1.5 cb886056, U1.4 60d4f48b (origine), U2.7 b8ef0135, U2.5 8d99f9b2, fourche M1 U1.8 44271897 et U1.10 45672cce. Cas plus grave : U1.20 VDD b45609a9, dont la diagonale (142,846 ; 110,315)-(144,836 ; 112,305) sort par le flanc bas de la pastille. À faire : une sortie dans l'axe d'au moins 0,5 mm hors de la pastille avant le 45 deg. La place a été vérifiée pour U1.13 à U1.16 (l'isolation avec U1.14 passe de 0,35 à environ 0,9 mm) et pour U2.7 (sortie jusqu'à 145,3, 45 deg puis la verticale x = 145,8, à 0,54 mm de U2.8). Pour U1.20, sortir par le bout extérieur (143,675) avant de descendre sous C7.2, ou justifier.
- D9 - Arrivées perpendiculaires au grand axe, non justifiées dans le plan. RX1 : 8f62ecb6 arrive en horizontale y = 88,457 sur le flanc de U3.1 (TQFP), alors que l'origine était déjà de côté. VDD : 3e83cffb arrive en verticale depuis le via 631d9a6e sur le flanc de U2.8. Mon calcul, non exhaustif, ne trouve pas mieux : DIR en y = 87,044 et U3.44 bloquent RX1 ; C5.2 bloque le via de U2.8 à moins de 1,0 mm (R06). À faire : chercher une sortie dans l'axe, sinon ajouter une justification chiffrée dans le plan, comme pour le coude à 90 deg de DIR.
- D10 - Arrivées décalées sur des pastilles rondes. VBUS, F.Cu : la diagonale 70a8ba6d (depuis J9.1) arrive au bord haut de F2.2 (173,6 ; 100,6), décalée de 0,77 mm de l'axe ; à faire : la diagonale x + y = 274,2 qui passe par le centre de F2.2 jusqu'à (176,93 ; 97,27), puis une verticale jusqu'à J9.1. VDD, F.Cu : bc9daffd part de J1.2 en y = 78,5, à 0,27 mm du centre (origine) ; à faire : horizontale en y = 78,23.
- D11 - Régularité des boucles J7/J8 (B.Cu). Leur écart est de 1,0 mm en haut (y 81,25 et 82,25) et sur le côté gauche, mais de 1,2 mm en bas (56280f8f en y = 106,7 et c4227794 en y = 105,5). L'extrémité 192ab9db (0,495 mm) dépasse de 0,136 mm hors du cuivre du via 34dd3037 (petit crochet). À faire : bas de J7 en y = 106,5 (écart 1,0) avec un bout à 45 deg sous le cuivre du via.
- D12 - Bornier J10 (recommandation). Le libellé est juste : schéma « J10 : 2 = +48 V batterie, 1 = GND_BAT », pastille 1 GND_BAT en x = 125,7 et pastille 2 +48V_IN en x = 130,78, donc « [ 0V | +48V ] » dans l'ordre des vis. Mais en 3D, le titre et la polarité (1,2 mm) sont plus petits que « PLEIN GAZ = 2,0 ms » (1,5 mm), qui commence environ 2 mm plus loin sur la même ligne : on peut lire « BATTERIE 48 V PLEIN GAZ… » d'un trait. Le repère rond de sérigraphie en (140,0 ; 149,4) touche presque le titre. Les « 0V » et « +48V » d'origine sont cachés par le corps vert une fois monté (vu en 3D). À faire : passer « BATTERIE 48 V » et la polarité en au moins 1,5 / 0,25 et les séparer davantage de « PLEIN GAZ ». Pour le 48 V, Nathanaël demande « très visible ».
