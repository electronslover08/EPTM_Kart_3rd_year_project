# Défauts restants — relecture n° 2 du routage V2 de la carte 004 (verdict : A REPRENDRE)

Source : journal du workflow wf_2343f770-f5c (agent aeb07b26de4add886), extrait le 17.12.2026 à 11:50.

## Mesures du relecteur
J'ai relu seul, sans MCP : aucun outil MCP n'a été appelé, et j'ai seulement lu le schéma de import_svg_logo par ToolSearch. Mon travail est dans COORD\004\routage_v2\relecture_2\ : copie projet_sim, drc, photos, zooms, zooms_F, zooms_B, zooms_silk, analyse.txt, diff_pcb.txt. Le PCB du projet n'a pas changé : SHA-256 664503B6…E3D7, schéma 4731296E…4ABA, 0 *.lck. La copie simulée r2_it4 a bien le SHA CE806DB3…AD39.

Verdict : A REPRENDRE. Le routage lui-même est bon : 0 angle hors 45°, 0 erreur DRC. Ce qui reste, ce sont 6 défauts mineurs que l'on peut corriger (2 sur J10, l'étiquette « B » ambiguë, les textes collés du lot L11 de J2, et deux arrivées de piste hors de l'axe de leur pastille, sur C1.1 et J9.4). Ils sont listés dans « defauts ».

FAITS mesurés sur la copie simulée :
1. angles_pistes : 233 segments ; 0 hors 45° (0 mm), 0 coude aigu, 0 coude hors 45°, 9 segments < 0,3 mm. Le PCB d'origine donne 234 / 0 / 2 / 0 / 13.
2. drc_copie avec le .kicad_dru du projet, canari OUI 44/44 : 0 erreur, 0 non connecté, parité 0. Il reste 29 avertissements, tous déjà présents : 9 silk_over_copper sur F1/F2/D2 (bibliothèque) et 20 silk_overlap sur les contours des LED. ERC : 5 avertissements, inchangés.
3. netcompare : 0 différence (52 / 52 / 165 / 58).
4. pcbcheck : 15 violations, toutes couvertes par pcbcheck_derog (code 0). D-004-01 à 06 sont OK et D-004-04 garde ses 5 uuid.
5. diff_pcb actuel → simulé : segments +39 −49, vias +11 −13, gr_text +10 et 7 déplacés, gr_poly +5, 1 empreinte déplacée (TP3), gouttes régénérées. Le contour Edge.Cuts est le même : les coins arrondis sont conservés. Aucune autre empreinte ne bouge : les corrections du 16.12 sont gardées (vias de 0,7, largeurs, dérogations).
6. Photos 2D et 3D dessus et dessous, et 19 zooms, tous regardés : U2 et le bus A/B, J9/J11 et les TP, le quartz, U3, TX1 et LED, les borniers, J10, le bas de carte, la colonne de vias des LED, et la sérigraphie de J10, J2 et TP A/B. Je n'ai vu aucun angle hors 45°, aucun escalier, aucune arrivée de travers créée par le plan, sauf D5 et D6. Les libellés de borniers ont été vérifiés contre les pastilles :
   - J4.1 = ALARM+ (carré) correspond à « ALM+ », et J4.2 = PEND+ à « PEND+ » ;
   - J3.1 = PULSE- correspond à « PUL- », et J3.2 = DIRECTION à « DIR- » ;
   - J2.1 = VDD correspond à « +5V », et J2.2 = GND à « GND » ;
   - J10.1 = GND correspond à « GND », et J10.2 (vers F1) à « 5V EXT ».
   Tous sont justes. Aucun texte n'est dans le disque de Ø 7 mm des M3 (105/195 ; 65/109) ; le titre B est à 4,5 mm.

Accepté avec justification, à ne pas refaire :
- Le petit décrochement du net A par x 155,1 (bea2a9a2 0,566 / 4e91d15b / 3e568406). Il est imposé : le via A doit rester à x ≤ 154,7 à cause de BUS_12V B.Cu (0,315), et la F.Cu doit garder 0,496 avec le via B 290817fa.
- Le T à 90° au nœud (155,1 ; 79,2) : c'est un T, pas un coude.
- Les deux branches A à 45° l'une de l'autre sur J11.3 : l'encoche commence au bord de la pastille.
- Les décalages de 0,05 mm des vias GND 03ecc214 (D5.1, à cause de RX1 B.Cu y 76,7) et 4c814d5b (U2.5, à cause de DIR B.Cu y 82,3), ainsi que le via D7 en x 145,0 (à cause de ALARM+). Ils sont invisibles et imposés.
- Les boucles d'origine LED_PEND et TX1 (rapports libres 1,010 et 1,115).

Signalé sans le corriger, car c'est le routage d'origine :
- DIR 93e92557 (y 79,1) entre dans U2.2 (y 78,865) avec un décalage de 0,235 mm. Une correction propre demanderait de reprendre 5e71a312 (14,3 mm) ou un segment < 0,5 mm.
- L'écart via GND 12e8fd7f – PEND+ f81e6377 vaut 0,296 mm. Il est conforme seulement parce que U12 (0,25) s'applique à toute la piste, qui touche le courtyard de U3, alors que le via est à 15 mm de U3. Cet écart date du passage des vias de 0,6 à 0,7 mm le 16.12.

HYPOTHÈSES et questions pour Nathanaël, à garder :
- l'écart de symétrie du quartz passe de 2,9 à 5,2 mm (OSC1 14,16 contre OSC2 19,40 mm) ;
- la terminaison R5 en bout de bus (J9 → U2 → J11 → TP4 → R5) ;
- le câblage du CL86T en anode commune, condition du lot L11 ;
- les titres RETOURS / COMMANDE (1,1, alors que les autres titres sont à 1,2) / SORTIE 5V / ENTREE 5V EXT ;
- « Tout droit ! » est à 1,5 mm au-dessus du bloc J10 et à la même taille que son titre : il pourrait être pris pour une consigne de branchement. Je recommande de l'éloigner.

NON VÉRIFIÉ :
- Le placement réel du peigne par import_svg_logo : le schéma de l'outil correspond au plan (filled, strokeWidth, x/y = coin haut-gauche, width) ; le SVG fait 9,5 × 35,1 mm avec une viewBox identique.
- La DRC après les corrections D1 à D6 proposées.

## Défauts
- D1 (sérigraphie J10, créé par le plan, corrigible). Le texte « PIN1=GND  PIN8=+5V » (gr_text e44cea96, F.SilkS, (112,0 ; 95,65), 1,0/0,15) est collé au libellé vertical « 5V EXT » de J10 (texte 'GND\n\n\n5V EXT', ancre (119,5 ; 101,6)). FAIT, mesuré sur s_J10_TXT.png à 100 px/mm : le bas de « +5V » est vers y 96,15 et le haut du « T » de EXT vers y 96,6, soit environ 0,45 mm entre les deux. La fin de « PIN8=+5V » (x de 118,9 à 120,1) est juste au-dessus du libellé vertical, et l'ensemble se lit « +5V EXT » en équerre. À FAIRE : remonter T05 / T06 / T09 de 0,6 mm (y 91,9 / 93,6 / 95,05). « Tout droit ! » (c35bd8ec, bas à 90,25) reste alors à environ 0,9 mm de « ENTREE 5V EXT ». Autre solution : aligner T09 à gauche pour que « +5V » ne surplombe plus x 119,5. Contrôle DRC silk_overlap à refaire.
- D2 (libellé J10, corrigible). « VERS WEIDMULLER KART » (16e5693a, sous « ENTREE 5V EXT ») contredit le sens du câble. FAIT, note du schéma : « 5V alim : pin 8 weidmuller du controlleur sur le kart / GND : pin1 » ; J10 est donc une ENTRÉE qui vient du Weidmüller. « VERS » se lit comme une sortie. À FAIRE : écrire « DU WEIDMULLER KART » (18 caractères, plus court, même place et même taille 1,0/0,15), ou « DEPUIS WEIDMULLER KART » si la largeur le permet (DRC).
- D3 (étiquette de TP ambiguë, présente avant le plan, corrigible par move_footprint_text). Le champ valeur « B » de TP5 (TP5.1 B en (167,6 ; 77,6)) est placé en (171,5 ; 77,6), 1,4 mm. Il est à 3,9 mm de TP5, mais juste au-dessus de TP4 (A, (171,3 ; 80,2)), à 2,6 mm, et dans la même colonne que les cercles de TP4 et TP1. Le « A » de TP4 est à droite de TP4, en (175,2 ; 80,2). On peut donc croire que « B » désigne TP4 (vu sur s_TP_AB.png et sur la 3D). À FAIRE : déplacer le champ « B » vers (169,7 ; 77,6). Il est alors à 2,1 mm de TP5 et à 3,0 mm de TP4, avec environ 0,3 mm du bord de TP5 (168,7) et environ 0,7 mm au-dessus de l'anneau de TP4 (79,1). Contrôle U08 ≥ 0,15.
- D4 (lot conditionnel L11 de J2, textes collés, à corriger avant de soumettre L11). FAIT, mesuré sur s_J2_TXT.png :
- « GND » (b320d5e8 / a3643244, bas vers 96,9) et « ALM- » (a1fc1eb5, haut vers 97,15) sont à environ 0,25 mm ;
- « ALM- » et « PEND- » (5bf3d377) sont aussi à environ 0,25 mm ;
- le « P » de « PUL+ DIR+ » (bca8c725, à gauche vers 179,05) est à environ 0,25 mm de la barre du peigne (bord droit 178,825, gr_poly 1adf87bc).
Cela tombe sous la règle « aucun texte collé ». À FAIRE (proposition), dans le seul bloc J2 :
- GND et +5V (texte cuivre et sérigraphie) à 1,2/0,2, centres 96,1 et 101,2 ;
- ALM- en y 97,85 et PEND- en y 99,45 (1,0/0,15), ce qui donne des écarts d'environ 0,45 mm ;
- PUL+ DIR+ décalé de +0,3 mm en x (centre 183,45), pour avoir ≥ 0,5 mm avec la barre.
Puis refaire le DRC et un rendu. L11 reste suspendu à la réponse de Nathanaël.
- D5 (quartz, segment neuf hors de l'axe de la pastille, corrigible). OSC1 26ea4255 F.Cu (128,1 ; 87,0)-(128,1 ; 88,3) entre dans C1.1, centré en (128,263 ; 88,300) sur une pastille de 1,175 de large, avec un décalage de 0,163 mm (004_rel1_analyse : « droite à 0,163 du centre »). Cela va contre « arrivée dans l'axe de la pastille ». À FAIRE : décaler toute la descente OSC1 en x 128,263 : via 77e46e5d en (128,263 ; 87,0), via bded8393 en (128,263 ; 94,0), segments 26ea4255, 07982f04 (B.Cu) et 78f851df. L'arrivée sur Y1.1, pastille de 7,875 mm centrée en x 128,062, reste perpendiculaire (0,2 mm du centre sur 7,9 mm). Il faut ensuite contrôler par le DRC les isolations : U3 (bas des pastilles à 85,75), C3.2, VDD ab71f70f de 1,27 en y 90,1, OSC2 c6aa822b.
- D6 (mineur, segment neuf, à corriger si l'on vise « parfait »). B 2f89e742 B.Cu (151,555 ; 70,23)-(149,6 ; 72,185) part de J9.4, centré en (152,19 ; 70,23), sur une diagonale x + y = 221,785. Sa droite passe à 0,449 mm du centre de la pastille : la piste touche la pastille par son flanc bas-gauche. Ce passage entre J9.5 et J9.6 est imposé (0,333 / 0,333). À FAIRE : ajouter un court tronçon horizontal (152,19 ; 70,23)-(151,555 ; 70,23), de 0,635 mm et presque entièrement dans la pastille, pour que la piste parte du centre. Même couche, largeur 0,508.
