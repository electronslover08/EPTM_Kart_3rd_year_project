# Vérification indépendante n° 2 du routage V2 — carte 003 (17.12.2026)

Verdict : **criteres_ok = true**. Les 4 défauts de `DEFAUTS_RELECTURE_3.md` sont traités (D1 et D2 corrigés, N2 appliqué, N1 facultatif non appliqué) et tous les contrôles passent. Aucun écart à corriger en reprise. Restent des réserves de libellé et des questions pour Nathanaël, listées plus bas.

Méthode : sans MCP, lecture seule. Travail dans `COORD\003\routage_v2\verif_2\` : `ctrl\` (logs, DRC, JSON), `photos\`, `zooms\`, `diff_vs_*.txt/json`, `netlist.xml`, `zones.json`.
Script de contrôle : `COORD\scripts\003_rv5_controles_complets.ps1` (existant, lecture seule). Aucun script neuf dans COORD. Aide de calcul dans le scratchpad : `vis.py`, `nl.py`, `nl2.py` (hors projet).

## FAITS — fichier contrôlé
- PCB du projet : SHA-256 `380E69E9AEA134C5A747BA4325636DB65FDE9BA0041160B8A7E3E73A9A60732C` (1 576 457 o). Identique au début et à la fin de la vérification, et identique à celui annoncé dans `correction.md` (section REPRISE n° 2). `photos_pcb.py` a aussi relevé « SHA IDENTIQUE ».
- Contre `_sauvegarde_2026-12-16_avant_reprise_v2_2` (PCB `7FE987A7…`) : les 10 autres fichiers du projet (`.kicad_sch`, `Relais.kicad_sch`, `.kicad_pro`, `.kicad_dru`, `.kicad_prl`, `fp-lib-table`, `sym-lib-table`, `.dsn`, `_drc_violations.json`, `ERC.rpt`) sont identiques octet par octet. Même résultat contre `_sauvegarde_2026-12-16_avant_routage_v2`. Seul le `.kicad_pcb` diffère.
- 0 fichier `*.lck` dans le dossier de la carte.
- `.kicad_pro` : `pro_board_setup.py --essai` sur une copie : « Rien à changer : toutes les valeurs sont déjà aux cibles ». Board Setup conservé.

## Critères
| # | Critère | Résultat | OK |
|---|---|---|---|
| 1 | `angles_pistes.py` | 442 segments ; hors 45° : **0** (0,0 mm) ; coudes aigus : **0** ; coudes hors 45° : **0**. Les 22 segments neufs de la V2 sont à 0, ±45, ±90, 180° exactement (calcul propre sur le diff) et à 0,508 mm. Le plus court est 0,566 mm (TX1), donc aucun segment neuf < 0,5 mm. Les 5 segments < 0,3 mm sont des fragments VDD d'origine, hors V2. | OUI |
| 2 | Détours (`003_rv3_ratios.py`, 13 chaînes) | Max 1,505 (DB0). Les 12 autres : DIR 1,156, CMD_REL_URGENCE 1,136, TX1 1,101, les 9 autres 1,000. Seule DB0 dépasse 1,3, justifiée : l'aller-retour d'environ 1,7 mm vers le via existait à l'origine (1,445) ; DB0 doit croiser /MCLR et passer entre deux diagonales (0,48 mm de passage). Zooms z05/z09 regardés : un pas à 45° entre deux vias, aucun crochet. | OUI |
| 3 | netcompare / ERC / DRC / JLC / pcbcheck | netcompare : **0** différence (73 composants, 73 empreintes, 252 pastilles, 86 nets). ERC : 0 erreur, 11 avertissements. DRC règles du projet (refill, parité, canari OUI 67/67) : **0 erreur, 0 non connecté, parité 0**, 12 avertissements (11 `silk_over_copper` U08 sur F1, F2, D2, U4, tous de bibliothèque ou d'origine ; 1 `lib_footprint_mismatch` sur C7). DRC sans refill : identique (0 nouveau, 0 disparu). audit_JLC (canari OUI) : 12 avertissements, **0 cuivre/perçage**. pcbcheck : 20 violations, pcbcheck_derog : **20 couvertes, 0 non couverte**, code 0 (D-003-01 à 06). | OUI |
| 4 | Corrections du 16.12 conservées | Contre la sauvegarde générale (`diff_vs_generale.txt`) : footprint +7 (TP1 à TP7), gr_arc +4 (coins arrondis), gr_poly +133, vias +14/−15, segments ~60 largeurs, gouttes régénérées : mêmes totaux que la vérification n° 1, rien de perdu. Contre `avant_routage_v2` : seul le périmètre V2 change (segments +22/−24, vias +9/−10, textes, 12 références, gouttes). Contre `avant_reprise_v2_2` : texte +2 (EXT, BUS), texte ~1 (ALIM PHARES), empreinte ~1 (réf. Q6), rien d'autre. Largeurs 0,508/0,381/1,27 et 4 vias ≠ 0,7/0,3 (D-003-05) couverts. 9 vias neufs tous 0,7/0,3. Schémas inchangés (hash identiques). | OUI |
| 5 | Borniers | Voir tableau ci-dessous. Titre de fonction et libellé par borne, exacts contre la netlist. Textes 1,2 mm / 0,18 (libellés) et 1,2 / 0,2 (titres), au-dessus du corps du bornier, hors pastilles. | OUI (réserves) |
| 6 | Sérigraphie | Aucun texte sur une pastille ni collé selon le DRC (pas d'avertissement `silk_overlap`, ni sur EXT/BUS, ni sur les titres). Aucun texte à moins de 3,6 mm d'un M3 (calcul `vis.py` sur les 33 `gr_text` autour des 4 entretoises, centrées en (105 ; 76), (199,3 ; 76), (105 ; 147), (199,3 ; 147)), sauf les textes BACNAT / V1 du haut (signalés, voir plus bas). Q6 : voir D1. | OUI |
| 7 | SHA, .lck, remplissage | SHA identique avant/après, 0 .lck, DRC avec et sans `--refill-zones` identiques : le remplissage et les gouttes sont à jour. | OUI |
| 8 | Visuel | 4 photos de `photos\` et 10 zooms de `zooms\` regardés un par un. Routage propre et esthétique partout où il a été touché. | OUI |
| + | Défauts du relecteur n° 3 | D1 corrigé, D2 corrigé, N2 appliqué, N1 non appliqué (facultatif). | OUI |

### Les 4 défauts de `DEFAUTS_RELECTURE_3.md`
- **D1 (Q6 contre le via GND 5bc4d47a) : CORRIGÉ.** La référence Q6 est maintenant en (176,37 ; 120,10) (diff : `property[Reference]/at` 0 → 0,4 mm en x relatif). Le cuivre du via descend jusqu'à y = 118,91. Sur le zoom `z01_Q6_via.png`, le haut du « 6 » est à y ≈ 119,3 : écart d'environ 0,4 mm. Rien ne touche. Pastille D7.2 à gauche à plus de 0,6 mm. Aucun nouvel avertissement DRC.
- **D2 (JP1 sans repère) : CORRIGÉ.** « EXT » (151,3 ; 99,6) et « BUS » (151,3 ; 104,68), F.SilkS 1,0/0,15, à gauche de JP1.1 et JP1.3. Netlist : JP1.1 = LOC_5V (F1.2, alimentation externe), JP1.2 = VDD, JP1.3 = BUS_5V (U5.3). Donc cavalier 1-2 = EXT, 2-3 = BUS : cohérent. Zoom `z02_JP1.png` : EXT en face de la pastille carrée, BUS en face de la 3e, hors pastille, environ 0,4 à 0,5 mm du trait gauche de JP1 (DRC propre).
- **N2 (centrer « ALIM PHARES ») : APPLIQUÉ.** x = 114,28 = centre de J4. Zoom `z03_bornes_gauche.png`.
- **N1 (« → CARTE AILERON ») : non appliqué, facultatif, le libellé actuel n'est pas faux.

### Borniers contre la netlist (`verif_2\netlist.xml`, kicad-cli)
| Bornier | Titre | Libellés | Netlist | OK |
|---|---|---|---|---|
| J4 | ALIM PHARES | + / − | 1 = V_IN (K4.3, K5.5), 2 = GND_IN (K4.10, K5.8) | oui |
| J5 | → PHARES | + / − | 1 = V_OUT (K4.4), 2 = GND_OUT (K4.9) | oui |
| J2 | POT. AILERON | GND / MES / 5V | 1 = GND, 2 = CMD_MES (K2.3), 3 = Net-(J2-Pin_3) | oui |
| J3 | CARTE AILERON | GND / MES / 5V | 1 = GND, 2 = CTRL_MES (K2.4), 3 = Net-(J2-Pin_3) | oui |
| J6 | BOUCLE URGENCE (titre commun J6/J7) | BP / BP | 1 = IN_IN (K6.3), 2 = OUT_IN (K6.10) | oui |
| J7 | BOUCLE URGENCE (titre commun J6/J7) | KART / KART | 1 = IN_OUT (K6.4), 2 = OUT_OUT (K6.9) | oui |
| J10 | ALIM 5V EXT. | 0V / +5V | 1 = GND, 2 = Net-(J10-Pin_2) (F1.1, puis F1.2 = LOC_5V) | oui |

Conforme à la réponse de Nathanaël (17.12, 08:50) : J6 et J7 ne reçoivent que les câbles du bouton d'arrêt d'urgence, sans alimentation ni autre signal. Le titre n'est pas mot pour mot celui de la note (« du type », donc non imposé).

## Réserves et questions (non bloquantes, aucune n'est un défaut de routage)
- **J6/J7 : lisibilité du libellé.** « BP » est une abréviation (bouton poussoir) et le titre dit « BOUCLE URGENCE », pas « bouton coup-de-poing ». « BOUTON » (environ 6,5 mm) ne tient pas dans le pas de 5,08 mm. Q2bis reste ouverte. Les deux « BP » (et les deux « KART ») sont identiques : rien n'indique que J6.1 est apparié à J7.1 (K6 pôle 3-4) et J6.2 à J7.2 (pôle 10-9). HYPOTHÈSE : les deux pôles sont équivalents dans la boucle, donc sans conséquence ; à confirmer par Nathanaël.
- **« KART KART » sur J7** : environ 0,44 mm entre les mots, lisible mais serré (zoom z04).
- **« 5V » de J2/J3** : net isolé Net-(J2-Pin_3) qui relie seulement J2.3 à J3.3 (question Q1 ouverte).
- **Pistes sous les textes** : des pistes passent sous « ALIM », « → PHARES », « BP », « KART » et « BOUCLE URGENCE ». Elles sont sous le masque, la sérigraphie reste lisible. Plus net sur la photo 3D que sur la vue 2D.
- **« BUS RS-485 »** (156,5 ; 95,5) reste au-dessus de JP1, avec EXT/BUS posés en dessous : question de Nathanaël toujours ouverte (hors défaut).
- **TP7** porte la valeur « DAC » et le net PCB_ADC (K2.5, TP7, U1.8). U1 = MCP4921 (DAC) : cohérent avec le schéma.
- **BACNAT / V1** (haut de carte, 003_Contrôleur… V1 finit à environ 3,4 mm du centre de M3 (199,3 ; 76)) : texte BACNAT/V1 des cartes 001/002, signalé, non modifié.
- **R7 et R18** à 0,1-0,2 mm de vias d'origine : non déplacées, remarque facultative déjà notée.

## HYPOTHÈSES
- Les boîtes de texte de `vis.py` et des mesures d'écart (0,9 × hauteur par caractère) sont approchées ; l'écart de Q6 est confirmé par le zoom et par l'absence d'avertissement DRC.
- Brochage du V23079 (communs 4/9, repos 3/10) déduit de la netlist : NON VÉRIFIÉ sur la fiche technique ; la conclusion sur J6/J7 n'en dépend pas.

## RECOMMANDATIONS
1. Régénérer les sorties de fabrication (Gerber, implantation) depuis le PCB `380E69E9…` seulement si Nathanaël en veut : celles du 16.12 sont périmées (faites sur `B8BC585E`). Nathanaël a dit ne pas en avoir besoin.
2. Poser à Nathanaël : Q1 (« 5V » de J2/J3), Q2bis (« BP » assez clair ?), « KART KART » à espacer ?, « BUS RS-485 » à conserver au-dessus de JP1 ? (voir ci-dessus).
3. Facultatif : N1 (« → CARTE AILERON »).
