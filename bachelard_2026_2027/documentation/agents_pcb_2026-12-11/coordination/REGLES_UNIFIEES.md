# Règles unifiées des cartes 001 à 004 — 2026-12-16

Fabricant : **JLCPCB**. Carte type : FR-4 2 couches, 1,6 mm, cuivre extérieur 1 oz (35 µm).

## Sources

**FAITS**. Chaque valeur JLC ci-dessous a été lue le 16.12.2026 sur la page citée (HTML brut, citation exacte), puis **re-vérifiée par un second agent indépendant** : 302 valeurs relevées, 302 « CONFIRMÉ », 0 « FAUX ». Le relevé complet (valeur, condition, URL, citation) est dans `COORD\jlc_releve_verifie_2026-12-16.json`.

| Code | Page |
|---|---|
| [CAP] | https://jlcpcb.com/capabilities/pcb-capabilities |
| [ORD] | https://jlcpcb.com/help/article/instructions-for-ordering (mis à jour le 10.11.2026) |
| [PAN] | https://jlcpcb.com/help/article/pcb-panelization (10.11.2026) |
| [DD] | https://jlcpcb.com/help/article/different-design-in-your-pcb-files (16.11.2026) |
| [XTRA] | https://jlcpcb.com/help/article/in-what-cases-will-there-be-charged-extra (10.11.2026) |
| [VCUT] | https://jlcpcb.com/blog/v-cut-panelization-standards (blog officiel) |
| [MB] | https://jlcpcb.com/blog/mouse-bite-panelization-guide (blog officiel) |
| [CHAR] | https://jlcpcb.com/blog/character-design-specifications (blog officiel) |
| [K9] | https://jlcpcb.com/help/article/how-to-generate-gerber-and-drill-files-in-kicad-9 (KiCad 9.0.4, mis à jour le 10.11.2026 ; **aucun article KiCad 10** : l'URL `…-kicad-10` renvoie 404) |
| [QUOTE] | https://cart.jlcpcb.com/quote (page en JavaScript, rendue en partie) |
| [KDOC] | https://docs.kicad.org/10.0/en/pcbnew/pcbnew.html#custom-design-rules (KiCad 10.0.8) |
| [IPC] | IPC-2221 via sources secondaires : https://www.advancedpcb.com/en-us/tools/trace-width-calculator/ et https://www.digikey.com/en/resources/conversion-calculators/conversion-calculator-pcb-trace-width (k = 0,048 externe, b = 0,44, c = 0,725). Texte IPC original : **NON VÉRIFIÉ** (norme payante). |

**Mesures** : `COORD\NNN\base_2026-12-16\` — `pcbcheck.json` (script indépendant, géométrie validée contre l'IPC-D-356 de KiCad à 0,002 mm près), `drc_JLC.json` (DRC KiCad 10.0.8 avec `scripts\audit_JLC.kicad_dru`), `drc_UNIFIE.json` (DRC avec `scripts\audit_UNIFIE.kicad_dru`), `drc.json` (règles actuelles du projet). Zones re-remplies, toutes sévérités. Le rapport DRC de KiCad plafonne à 199 violations par type : « ≥ 199 » signifie « au moins ».

## 1. Tableau des règles unifiées

Légende : ✓ conforme · ✗ non conforme (chiffre) · ⚠ à justifier. « Écart JLC » = la règle unifiée est-elle plus fine que le minimum JLC ? (plus fine = BLOQUANT).

| N° | Règle unifiée | Origine | Minimum JLC (source) | Écart JLC | 001 | 002 | 003 | 004 |
|---|---|---|---|---|---|---|---|---|
| R01 | Piste de signal ≥ 0,508 mm (20 mil), tolérance 0,01 mm (0,50 accepté) | Consigne v2 §4 ét. 1 (règle 20 mil de l'école) | piste 0,10 mm, 1–2 couches 1 oz [CAP] | non (×5) | ✗ 341 seg. à 0,30 | ✓ | ✗ 64 seg. à 0,30 | ✓ |
| R02 | Minimum absolu 0,381 mm, **seulement** au pied du TQFP U3 (courtyard + 0,5 mm) | Consigne | 0,10 mm [CAP] | non | ✗ 341 seg. (877 mm, 32 nets), dont 44 au pied | ✓ | ✗ 64 seg. (333 mm, 10 nets), dont 11 au pied | ✓ |
| R03 | Puissance ≥ 1,27 mm (50 mil) : nets ≥ 12 V (`+12V*`, `BUS_12V*`, `VBUS`, `+48V*`, `GND_BAT`, charge LED `V_IN/V_OUT/GND_IN/GND_OUT/PCB_*`) et tout segment qui arrive sur une pastille de bornier (`00_Connector:SCREW_*`). VDD/GND logiques : R01. | Consigne ; périmètre précisé par le chef de projet (voir Q2) | 0,10 mm [CAP] ; IPC-2221 : 1,0 mm externe 35 µm, ΔT 10 °C → 2,4 A (calcul § 4) | non | ✗ 57 seg. à 1,00 mm (+48V, +48V_F, +48V_IN, GND_BAT, +12V, +12V_LOC, VBUS) | ✓ | ✓ | ✗ 4 seg. à 0,508 sur J3/J4 (PULSE-, DIRECTION, ALARM+, PEND+) |
| R04 | Classe Default (`.kicad_pro`) ≥ 0,508 mm et règle `.kicad_dru` `track_width min 0.381mm` : le DRC doit **signaler** toute piste < 0,381 | Consigne | — | — | ✗ Default 0,30 ; min_track_width 0,2 | ✗ idem | ✗ idem | ✗ Default 0,20 ; pas de `.kicad_dru` |
| R05 | Vias signaux et GND = 0,7/0,3 mm ; vias d'alim 0,8/0,4 (VDD) et 1,0/0,5 (≥ 12 V) conservés | Décision du 11.12 | via 0,15/0,25 mm ; Ø via ≥ trou + 0,10 (0,15 préféré) [CAP] ; pas de surcoût si trou ≥ 0,3 mm [QUOTE] | non | ✓ 106 × 0,7/0,3 ; 10 × 0,8/0,4 ; 2 × 1,0/0,5 | ✓ 78 × 0,7/0,3 | ⚠ 57 × 0,7/0,3 ; 11 × 1,0/0,5 dont 4 sur `IN_OUT`, `CMD_IN` (×2), `CMD_MES` | ✗ 45 × 0,6/0,3 |
| R06 | Centre de via ≥ 1,0 mm du bord de toute pastille d'un **autre net** ; aucun via dans une pastille | Consigne | trou de via – piste 0,20 mm [CAP] | non (plus strict) | ✗ 21 vias (25 paires), min 0,758 mm | ✗ 25 vias (45 paires), min 0,627 mm | ✗ 14 vias (24 paires), min 0,691 mm | ✓ min 1,046 mm |
| R07 | Isolation par défaut 0,30 mm | `.kicad_dru` 002/003 | piste–piste 0,10 ; pastille–piste 0,10 ; CMS–CMS 0,15 [CAP] | non | ✓ | ✓ | ✓ | ✗ 16 couples < 0,30 (classe Default 0,20) |
| R08 | Pied du TQFP U3 : pastilles 0,24 mm ; pistes 0,25 mm | `.kicad_dru` 002/003 | CMS–CMS 0,15 ; 0,10 [CAP] | non | ✓ | ✓ | ✓ | ✓ |
| R09 | 48 V (001, classe `Alim_48V`) et `Charge_LED` (003) ≥ 0,60 mm | IPC-2221 B2 31–150 V (commentaires `.kicad_dru` 001/003) | 0,10 [CAP] | non | ✓ | — | ✓ | — |
| R10 | Classe `Alim_1A` ≥ 0,40 mm | Classes 001–003 | 0,10 [CAP] | non | ✓ | ✓ | ✓ | — (classe absente) |
| R11 | Trou – cuivre (autre net) ≥ 0,30 mm | Chef de projet : arrondi au-dessus de JLC | trou de via–piste 0,20 ; **PTH–piste 0,28 min, 0,35 recommandé** ; NPTH–piste 0,20 [CAP] | non | ✓ 0 violation | ✓ | ✓ | ✓ |
| R12 | Trou – trou ≥ 0,50 mm | Chef de projet | vias 0,20 ; **pastilles 0,45** [CAP] | non | ✓ 0 violation | ✓ | ✓ | ✓ |
| R13 | Cuivre – bord ≥ 0,50 mm | `.kicad_dru` | bord fraisé 0,20 ; **bord V-cut 0,40** (≥ 1,0 recommandé depuis l'axe) [CAP] [VCUT] | non | ✓ | ✓ | ✓ | ✓ |
| R14 | Anneau de via ≥ 0,20 mm | Conséquence de R05 | ≥ 0,05 (déduit de « Ø = trou + 0,1 ») [CAP] | non | ✓ 0,20 | ✓ | ✓ | ✗ 0,15 (45 vias) |
| R15 | Anneau PTH ≥ 0,25 mm | = JLC recommandé | 0,18 min, **0,25 recommandé** [CAP] | non | ✓ min 0,25 (U6.1) | ✓ | ✓ | ✓ |
| R16 | Perçage PTH ≥ 0,5 mm ; NPTH ≥ 0,5 mm | JLC | PTH 0,15–6,3 (≥ 0,5 recommandé) ; NPTH ≥ 0,50 [CAP] | non | ✓ PTH min 0,76 ; NPTH 3,2/3,25 | ✓ | ✓ | ✓ |
| R17 | Texte de sérigraphie : hauteur ≥ 1,0 mm, trait ≥ 0,15 mm (rapport 1:6 préféré) | JLC | 1,0 mm / 0,15 mm ; « Characters height less than 40 mil (1.0mm) will be unidentifiable » [CAP] [ORD] | non | ✗ 2 textes h < 1,0 + 1 trait 0,125 | ✗ 2 (h 0,8) | ✗ 3 (h 0,8) | ✗ 6 (h 0,9) |
| R18 | Trait de sérigraphie ≥ 0,15 mm | JLC | ≥ 0,15 mm [CAP] | non | ✗ 490 / 507 traits < 0,15 (empreintes KiCad standard à 0,12) | ✗ 325 / 335 | ✗ 433 / 443 | ✗ 238 / 248 |
| R19 | Sérigraphie ≥ 0,15 mm des pastilles (0,25 recommandé), aucun texte sur une pastille | JLC | 0,15 mm [CAP] ; la sérigraphie sur cuivre nu est retirée d'office [CHAR] | non | ✗ 42 (silk_over_copper à 0,15) + 51 sérigraphie–sérigraphie | ✗ 9 | ✗ 12 + 3 | ✗ 9 |
| R20 | Textes : `NNN_<Nom> V1` et `BACNAT - JJ.MM.AAAA`, en cuivre **et** sérigraphie superposés ; face B en miroir | Consigne + 11.12 | texte cuivre : **NON TROUVÉ** chez JLC (au moins la piste min 0,10 mm, déduction) | — | ✓ `001_Contrôleur_PWM V1`, `BACNAT - 27.11.2026` (F.Cu + F.SilkS, écart 0 mm) | ✓ `002_Contrôleur_MOTEUR V1`, `BACNAT - 03.12.2026` | ✓ (nom à changer après renommage, étape 4) | ✗ `V1.0 NATBAC` + `11.12.2026` (B.Cu + B.SilkS, miroir ✓) ; pas de `004_Contrôleur_Direction V1` |
| R21 | Texte cuivre : hauteur ≥ 1,5 mm, trait ≥ 0,30 mm | Valeurs par défaut des 4 `.kicad_pro` | NON TROUVÉ [CAP] | — | voir audit | voir audit | voir audit | voir audit |
| R22 | Points de test : empreinte `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm` (pastille ronde Ø 2,2, trou 1,0 → anneau 0,6), étiquette `${VALUE}` en cuivre + sérigraphie ; jeu minimal GND, VDD, 12 V bus, A, B ; jamais OSC1/OSC2 | Consigne | anneau ≥ 0,25 [CAP] ✓ | non | ✗ 5 TP (GND × 2, VDD, RS485_A, RS485_B) ; manquent +12 V et +48 V (demandés) | ✗ 0 TP | ✗ 0 TP | ✗ 0 TP |
| R23 | Terminaison RS-485 : maître 001 = R5 120 Ω permanente ; chaque esclave = 120 Ω en série avec JP2 `Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm` (pont de soudure ouvert) | Consigne | — | — | à vérifier (audit) | ✓ JP2 SolderJumper (`/TERM_B`–`B`) | ✓ idem | ✗ R5 120 Ω directement entre A et B (terminaison permanente) |
| R24 | Brochage RJ12 identique : bus J9/J11 1 = 12 V, 2 = GND, 3 = A, 4 = B, 5 = GND, 6 = 12 V ; programmation J1 1 = RESET, 2 = VDD, 3 = GND, 4 = DB0, 5 = DB1, 6 = NC | Mesure | — | — | ✓ (J9 : VBUS / RS485_A / RS485_B) | ✓ J9, J11 | ✓ J9, J11 | ✓ J9, J11 |
| R25 | Faces : 002, 003, 004 tout en F.Cu ; 001 double face | Consigne | — | — | ✓ F 28 / B 41 | ✓ F 50 | ✓ F 66 | ✓ F 46 |
| R26 | Contour : un seul contour fermé sur Edge.Cuts (trait 0,15 mm conseillé) | [ORD] [K9] | « retaining only one dedicated outline layer » [ORD] | — | ✓ rectangle 75 × 88 | ✓ 74 × 82 | ✓ 104,3 × 82 | ✓ 100 × 54 |
| R27 | Empilage : 2 couches cuivre, 1,6 mm | Consigne | épaisseurs 0,4–2,0 dont 1,6 ; tolérance ± 10 % [CAP] | non | ✓ | ✓ | ✓ | ✓ |

Remarque R24 (§ 6.4 de la consigne) : avec ce brochage, un câble plat serti dans le même sens aux deux bouts relie 1↔6, 2↔5, **3↔4** : le 12 V et le GND restent justes (brochage symétrique), mais **A et B sont permutés**. Analyse détaillée dans l'audit du 001.

## 2. Règles actuelles des projets confrontées aux minimums JLC

Les `.kicad_dru` et `.kicad_pro` ont été réglés pour Eurocircuits (historique). « Plus fine que JLC » = **BLOQUANT** au niveau de la règle (le DRC du projet laisserait passer un défaut que JLC ne sait pas fabriquer), même si les cartes actuelles sont conformes.

| Règle actuelle (où) | Valeur | Minimum JLC (source) | Verdict règle | Cartes mesurées |
|---|---|---|---|---|
| `Trou-cuivre 0,25 mm` (`.kicad_dru` 001/002/003) ; `min_hole_clearance` (`.kicad_pro` 4 cartes) | 0,25 | PTH–piste 0,28 (0,35 rec.) [CAP] | **BLOQUANT** (plus fine) | 0 violation à 0,30 sur les 4 cartes |
| `min_hole_to_hole` (`.kicad_pro` 4 cartes) | 0,25 | pastilles 0,45 [CAP] | **BLOQUANT** | 0 violation à 0,50 |
| `min_text_height` (`.kicad_pro` 4 cartes) | 0,8 | 1,0 [CAP] | **BLOQUANT** | 2 / 2 / 3 / 6 textes < 1,0 |
| `min_text_thickness` (`.kicad_pro` 4 cartes) | 0,08 | 0,15 [CAP] | **BLOQUANT** | 1 / 0 / 0 / 0 |
| `min_silk_clearance` (`.kicad_pro` 4 cartes) | 0,0 | pastille–sérigraphie 0,15 [CAP] | **BLOQUANT** | 42 / 9 / 12 / 9 à 0,15 |
| défaut `silk_line_width` (`.kicad_pro` 4 cartes) | 0,10 | 0,15 [CAP] | **BLOQUANT** | voir R18 |
| `min_track_width` (`.kicad_pro`) | 0,2 | 0,10 | conforme JLC ; ne respecte pas R04 | — |
| `min_clearance` (`.kicad_pro`) ; classes | 0,2 (001) / 0,0 (autres) ; classes ≥ 0,20 | 0,10 | conforme (les classes imposent ≥ 0,20) | — |
| `min_via_diameter` / `min_through_hole_diameter` / `min_via_annular_width` | 0,5–0,7 / 0,3 / 0,1–0,175 | 0,25 / 0,15 / 0,05 | conforme | — |
| `Cuivre-bord 0,5 mm` (`.kicad_dru`) ; `min_copper_edge_clearance` 0,5 | 0,5 | 0,20 fraisé ; 0,40 V-cut | conforme | 0 violation |
| `Eurocircuits : anneau des vias 0,175 mm` | 0,175 | 0,05 | conforme (texte « Eurocircuits » à mettre à jour) | — |
| Isolations TQFP 0,24 / 0,25 ; 48 V 0,6 ; Charge LED 0,6 | — | 0,10 / 0,15 | conforme | 0 violation |
| 004 : **aucun `.kicad_dru`** ; classe Default 0,20 / 0,20, via 0,6/0,3 | — | — | conforme JLC ; ne respecte pas R04, R05, R07 | voir tableau 1 |

Fichier `.kicad_dru` proposé (validé par DRC sur copie, aucune erreur de syntaxe) : `COORD\scripts\audit_UNIFIE.kicad_dru` (règles U01–U13). Il n'est **pas** copié dans les projets (MCP absent, consigne étape 0).

## 3. Règles de panneau JLC (pour l'étape 5 bis)

| N° | Paramètre | Valeur JLC (source) |
|---|---|---|
| P01 | V-cut : lignes droites horizontales/verticales qui **traversent tout le panneau** | [PAN] [VCUT] |
| P02 | V-cut : panneau 70 × 70 mm min, 475 × 475 mm max ; écart entre cartes 0 ; angle 25° ; 2 lignes parallèles ≥ 2 mm (3 recommandé) ; 25 lignes max par axe | [CAP] [PAN] |
| P03 | V-cut : cuivre ≥ 0,4 mm du bord (≥ 1,0 recommandé depuis l'axe) ; pas de V-cut sur bord en arc | [CAP] [VCUT] |
| P04 | Fraisage + mouse bites : écart entre cartes 1,6 ou 2 mm (≥ 2 mm conseillé) ; trous 0,5–0,8 mm, distance 0,2–0,3 mm [CAP] (blog : 5 à 8 trous de 0,60, bord à bord 0,35–0,4) ; languette ≥ 4 mm (≥ 5 mm avec mouse bites) | [CAP] [MB] |
| P05 | Rails : ≥ 3 mm (5 mm pour assemblage SMT JLC) ; FAQ : 5 à 8 mm conseillés | [CAP] |
| P06 | Pas de taille minimale de panneau pour mouse bites (contrairement au V-cut) ; taille max carte 2 couches 670 × 600 mm (1020 × 600 étendu) | [CAP] https://jlcpcb.com/help/article/pcb-dimensions |
| P07 | **Designs différents** : chaque partie séparable dont pistes/sérigraphie/masque diffèrent = un design ; supplément dès plus d'un design (montant **NON TROUVÉ**, calculateur dynamique) ; **10 designs max** en « Panel by Customer », 5 max en « Single PCB » | [DD] [XTRA] [ORD] [PAN] |
| P08 | Prix spécial des cartes ≤ 102 × 102 mm **perdu** si la carte est panneautée | [XTRA] |
| P09 | Panneau > 200 × 250 mm : quantité non garantie (livraison des bonnes cartes et remboursement du reste) | [ORD] |
| P10 | « Panel by JLCPCB » : un seul design dupliqué, V-cut, formes rectangulaires ou rondes | [QUOTE] https://jlcpcb.com/help/article/how-do-i-order-a-panel |

## 4. Calcul IPC-2221 (justification de R03 et R05)

Légende : I = courant admissible (A) ; ΔT = échauffement (°C) ; A = section de cuivre (mil²) ; k = 0,048 (couche externe) ; 1 oz = 1,378 mil d'épaisseur ; t = épaisseur de métallisation du fût de via ; d = diamètre du trou fini.

1. I = k · ΔT^0,44 · A^0,725 [IPC]
2. Piste : A = largeur (mil) · 1,378. Via : A = π · t · (d + t) (source secondaire NextPCB, https://www.nextpcb.com/pcb-via-current-calculator).

Résultats (ΔT = 10 °C, ΔT^0,44 = 2,754) :
- Piste 1,00 mm = 39,37 mil → A = 54,3 mil² → **I ≈ 2,4 A**. Piste 1,27 mm = 50 mil → A = 68,9 mil² → **I ≈ 2,8 A**. Piste 0,508 mm → A = 27,6 mil² → **I ≈ 1,5 A**.
- Via 0,7/0,3 : d = 0,3 mm = 11,8 mil ; t = 18 µm = 0,709 mil (moyenne JLC [CAP]) → A = π · 0,709 · 12,5 = 27,9 mil² → **I ≈ 1,5 A** par via. Via 1,0/0,5 : d = 19,7 mil → A = 45,4 mil² → **I ≈ 2,1 A**. Via 0,8/0,4 → **≈ 1,8 A**. Piste 0,30 mm → **≈ 1,0 A** ; 0,381 mm → **≈ 1,2 A**.

Conclusion (RECOMMANDATION) : R03 (1,27 mm) est une règle d'uniformité et de robustesse mécanique, pas une nécessité thermique pour des courants ≤ 1,6 A (fusible F2 du 001). Un via 0,7/0,3 suffit au-dessous de ~1,5 A ; pour le bus 12 V (fusible T1,6 A) on garde 1,0/0,5 ou 2 vias 0,7/0,3 en parallèle.

## 5. Export Gerber (pour l'étape 5, non exécutée le 16.12)

D'après [K9] (KiCad 9.0.4 ; pas d'article KiCad 10, libellés à vérifier dans KiCad 10) : couches F.Cu, B.Cu, F.Mask, B.Mask, F.Silkscreen, B.Silkscreen, Edge.Cuts (pâte seulement pour pochoir/assemblage) ; « Check zone fills before plotting », « Use Protel filename extensions », « Use extended X2 format », « Include netlist attributes » cochés ; Drill marks None, Scaling 1:1, Plot mode Filled, format 4.6 mm ; perçage Excellon, mm, format décimal, origine absolue, « Use alternate drill mode for oval holes », **PTH et NPTH dans deux fichiers séparés** ; un seul .zip (≤ 100 Mo, noms sans caractères spéciaux). Les articles KiCad 6–8 demandent aussi « Subtract soldermask from silkscreen » et une carte de perçage (optionnelle, « highly recommended »). Commandes `kicad-cli pcb export gerbers` / `drill` : `--help` à lire avant usage (non utilisées ce jour).

## 6. Avis de l'advisor (agent Fable indépendant, 16.12) et arbitrages du chef de projet

L'advisor n'a rien trouvé de BLOQUANT. Arbitrages retenus (ils priment sur le tableau 1 en cas de divergence) :

| N° | Remarque de l'advisor | Arbitrage |
|---|---|---|
| A1 | Le 001 suit une autre grille (0,30 / 0,50 / 1,00 mm) : R01–R03 touchent 398 segments sur 531 (75 %). Non demandé au §5. | Classe **A, gravité MINEUR, statut « dérogation 001 proposée, décision de Nathanaël » (Q1)**. 0,30 mm = 3 × le minimum JLC, ≈ 1,0 A à ΔT 10 °C. L'audit 001 chiffre ce qui s'élargit sur place. Priorité aux 31 segments VDD/GND et aux 71 segments `Net-(J3…J8-Pin_1)` (courant à chiffrer). |
| A2 | Pied du TQFP : exemption sans limite de longueur dans `pcbcheck.py`. | **Corrigé** : exempté seulement si les deux extrémités sont dans la boîte, ou une seule et segment ≤ 3 mm. Nouveau compte au pied : 001 = 37, 003 = 7 (au lieu de 44 et 11). |
| A3 | Priorités du `.kicad_dru` : les exceptions TQFP passaient avant 48 V / Alim_1A. | **Corrigé** dans `audit_UNIFIE.kicad_dru` (U10/U11 en dernier). DRC relancé : résultats inchangés. HYPOTHÈSE restante : `intersectsCourtyard('U3')` ne filtre pas la face (pastilles B.Cu sous U3 du 001) — à vérifier par l'audit 001. |
| A4 | R03 mal bornée. | R03a : nets ≥ 12 V + `BUS_5V`/`LOC_5V` à 1,27 mm ; R03b : VDD/GND ≥ 0,508 ; R03c : bornier de puissance 1,27, **bornier de signal ≥ 0,508 (élargissement = classe B)** : les 4 segments du 004 (PULSE-, DIRECTION, ALARM+, PEND+, quelques mA) passent en B. 001 : 1,00 → 1,27 mm = 2,39 → 2,84 A ; classé comme A1 (dérogation proposée). |
| A5 | Tolérance 0,01 mm. | Gardée comme **dérogation nommée** pour les 133 segments à 0,50 mm du 001 (−1,6 %, 12 fois moins que la tolérance JLC ± 20 %). Toute piste nouvelle = 0,508 exact. |
| A6 | R21 contredisait le script ; les textes cuivre existants sont « gardés ». | R21 = valeur **conseillée** pour les textes nouveaux (1,5 / 0,30). Les textes existants < 1,5 mm (001 : 7 ; 002 : 2 ; 003 : 2) sont listés en INFO, non modifiés. |
| A7 | R06 : 60 vias (21 + 25 + 14) à déplacer, non demandé explicitement par carte. | Classe A (règle écrite dans la consigne, « mesure les 4 cartes »), gravité MINEUR ; chaque audit donne le coût par via. 002 : expliquer le minimum 0,627 mm (0,277 mm cuivre–cuivre). |
| A8 | R11 sous le recommandé JLC (0,35). | Chaque audit compte les violations à 0,35 mm ; si 0 partout, R11 passe à 0,35. |
| A9 | R05 sur le 003 : 4 vias 1,0/0,5 sur nets de bornier routés à 1,27. | Gardés (exception écrite) ; l'audit 003 confirme. |
| A10 | Sérigraphie : option JLC « haute précision » (trait 0,10 / hauteur 0,8). | Alternative chiffrable à présenter (Q). Traits 0,12 mm des empreintes de bibliothèque : classe C probable. |
| A11 | « Pas de surcoût si trou ≥ 0,3 » [QUOTE]. | Citation relevée et confirmée, mais page rendue en partie : confiance moyenne. |
| A12 | Règles manquantes. | **R28** point de test 48 V : après le fusible (`+48V_F` ou `+48V`), bord du TP à ≥ 2,5 mm de tout cuivre nu d'un autre net, pas de TP GND voisin. Sur le 001 le TP « 12 V bus » vise `VBUS` ou `+12V`. **R29** masque : pont ≥ 0,10 mm [CAP] (un article d'aide dit 0,2 mm en 1–2 couches : contradiction, option à noter à la commande) ; vias couverts ou non = option de commande. **R30** trous de fixation NPTH 3,2 : zone libre pour tête de vis M3 à mesurer. Finition, couleur : options de commande (`panneau\ADMISSIBILITE.md`). |
