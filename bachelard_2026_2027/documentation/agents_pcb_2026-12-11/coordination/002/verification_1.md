# Vérification indépendante n° 1 — carte 002_Contrôleur_MOTEUR — 16.12.2026 (après FINITION)

Vérificateur sans MCP : aucun outil `mcp__kicad__*` appelé (j'ai seulement lu les descriptions de 8 outils par ToolSearch, pour le critère 10). Aucun fichier du projet modifié. Toutes les mesures ont été refaites sur une **copie** du projet enregistré : `COORD\002\correction_2026-12-16\verif_1\projet\` (32 fichiers, 2 302 545 o, 0 SHA-256 différent de la source). Copie de la sauvegarde GÉNÉRALE : `verif_1\generale\`. Nouveau script, en lecture seule : `COORD\scripts\002_verif1_mesures.py` (py_compile 0, pyflakes 0, exécution code 0, sortie `verif_1\mesures_verif1.json`).

## Conclusion

**Les critères 1 à 9 sont remplis.** Il reste **2 écarts MINEURS**, aucun BLOQUANT ni MAJEUR :
- **V1-01** (documentaire) : `correction.md` ne donne aucun statut propre à 002-A08 (BOM), 002-A09 (fabrication) et 002-C02 (traits 0,12, couverts par D-002-01).
- **V1-02** (critère 10) : pour 002-C01 et D-002-03, `correction.md` dit « aucun outil ». C'est inexact : il existe un chemin, que personne n'a essayé.

Fichier contrôlé = fichier enregistré : PCB `8C527973E1098567D0AF586B400FEBC9DE12DF24F65B3563F1DE53556C9A1C2C` (1 323 379 o), `.kicad_pro` `AB1C369D2DE6EC7B3FF7CAD1089663155F638D146825E294B52193E65EB7C82A`. Ce sont les SHA déclarés en fin de FINITION. Je les ai relus au début et à la fin du contrôle.

## FAITS (commande → chiffre)

Notations : `py` = `C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe` ; `S` = `COORD\scripts` ; `V` = `COORD\002\correction_2026-12-16\verif_1` ; `KC` = `kicad-cli.exe` 10.0.8.

### Critère 1 — netcompare et diff limités aux changements prévus : REMPLI
- `py S\netcompare.py --pcb V\projet\…kicad_pcb --sch V\projet\…kicad_sch --kicad-cli KC --json V\netcompare.json` : **0 différence** (66 composants, 66 empreintes, 211 pastilles, 73 nets).
- `py S\diff_pcb.py --avant <GÉNÉRALE>.kicad_pcb --apres V\projet\….kicad_pcb` (`V\diff_pcb_generale.txt/.json`) : footprint 50 → 66 (+16 ~7), gr_arc +4, gr_line +4, gr_poly +5, gr_rect −1, gr_text +4 −2 ~2, segment 459 → 473 (+55 −41), via 78 → 78 (+22 −22), zone_goutte 120 → 124 (+23 −19 ~1). Aucune autre différence : pas de réglage `setup`, pas de zone hors gouttes, pas de net.
- Liste nominative, chaque ligne rapprochée d'une correction prévue :
  - **+16 empreintes TP1–TP16** → 002-A03 ;
  - **~U3** (Value `PIC18F45K22-IP` → `PIC18F45K22-I/PT`) → 002-A06 ;
  - **~6 champs Référence** (D1 −1,82 → −1,90 ; D2 2,95 → 3,01 ; JP2 −1,80 → −1,86 ; U2 3,4559 → 3,51 ; Q4 −2,40 → −2,47 ; K5 −8,50 → −8,38) et **~2 « ENTRÉE »** (y 138,50 → 138,52) → FIN-1, conséquence de `min_silk_clearance` 0,15 (002-A01/A02) ;
  - **22 vias + 40 segments recréés** → 002-A04 ;
  - **15 segments de liaison des TP et 1 segment retiré** (3c05353f, sous TP10) → 002-A03. Total : 40 + 15 = 55 ajouts, 40 + 1 = 41 retraits ;
  - **−2 / +2 gr_text** `<- ICSP` (25505b7b) et `BUS RS-485` (af052ee4) → 002-A05 ;
  - **+2 gr_text EE1/EE2 et +5 gr_poly EE3** → 002-A10 ;
  - **−1 gr_rect Edge.Cuts, +4 gr_line, +4 gr_arc** → ARR-1/2 ;
  - **zone_goutte +23 −19 ~1** → FIN-2 (exception b).
- `py S\diff_sch.py` sur la racine (`V\diff_sch_racine.json`) : +33 −0 ~1, soit +16 TP, +2 #PWR GND, +14 global_label, +1 lib_symbol `TestPoint_EPTM:TP` et ~U3 (Value). Aucune référence en double ; le seul nom de projet trouvé est `002_Contrôleur_MOTEUR`, sur 69 instances. Sur `Relais.kicad_sch` : 0/0/0, fichier identique octet pour octet.
- Changements non prévus : **0**. Changements prévus mais absents : **0** pour la phase CORRECTION. A08 et A09 relèvent de l'étape 5, la fabrication (voir V1-01).

### Critère 2 — ERC : REMPLI
- `drc_copie.py` (ERC kicad-cli dans la sous-copie) : **0 erreur, 7 avertissements**. Ce sont 6 `lib_symbol_mismatch` (D3, D5, D6 sur `Device:D` ; #FLG01, #FLG02 sur `power:PWR_FLAG` ; JP2 sur `Jumper:SolderJumper_2_Open`) et 1 `multiple_net_names` (VDD/+5V, voulu, cf. audit § 7 « INFO sans correction »).
- Sauvegarde GÉNÉRALE (`V\drc_generale\`) : les mêmes 7 avertissements (6 + 1). Ils existaient avant les corrections ; les TP ajoutés n'en créent aucun.

### Critère 3 — DRC (drc_copie.py) : REMPLI
- `py S\drc_copie.py --projet V\projet --pcb … --sch … --sortie V\drc_projet --nom projet --kicad-cli KC` : canari **OUI 78/78**, `--refill-zones`, `--all-track-errors`, parité, toutes sévérités. Résultat : **0 erreur, 0 non connecté, 0 parité, 9 avertissements**. Les 9 sont des `silk_over_copper` de la règle U08 : F1 ×4 et F2 ×4 à 0,090–0,094 mm, D2 ×1 à 0,090 mm. Ce sont des traits de bibliothèque (002-C01, audit § 7), absents de tout objet modifié ; JLC rogne la sérigraphie sur le cuivre nu.

### Critère 4 — pcbcheck et dérogations : REMPLI
- `py S\pcbcheck.py --pcb … --rules S\regles_unifiees.json --card 002 --json V\pcbcheck.json` : **26 violations** = 7 R06 + 18 textes cuivre < 1,5 + 1 traits.
- `py S\pcbcheck_derog.py --pcbcheck V\pcbcheck.json --derog COORD\002\derogations.json --pcb …` : **26 couvertes, 0 non couverte, code 0**. Compte par dérogation, chacun égal au nombre attendu : D-002-01 1 (298 traits), D-002-02 1 (3), D-002-03 1 (24), **D-002-04 2, D-002-05 3, D-002-06 2**, D-002-07 2, D-002-08 16.

### Critère 5 — DRC JLC : REMPLI
- `drc_copie.py --dru S\audit_JLC.kicad_dru` (`V\drc_jlc\`) : canari OUI 78/78, les 9 mêmes avertissements, **0 violation cuivre ou perçage**, 0 non connecté, parité 0.

### Critère 6 — easter eggs : REMPLI
- Preuves avant/après revérifiées par `py S\004_drc_compare.py --a S2\eggs_avant\eggs_avant_drc.json --b S2\eggs_apres\eggs_apres_drc.json` : 9 → 9, **0 seulement avant, 0 seulement après, 0 description changée**. Même résultat pour le JLC. netcompare avant et après : 0 et 0 (66/66/211/73). PCB avant 1 298 219 o, après 1 300 983 o (= fin de S2).
- 3 easter eggs, tous en **F.SilkS** :
  - **EE1** « 1,165 V - 3,245 V » : h 1,0, trait 0,18 ;
  - **EE2** « 4096 pas » : h 1,2, trait 0,20 ;
  - **EE3** kart : 5 `gr_poly` pleins, trait 0,15, boîte (107,25–113,25 ; 129,25–134,75) = 6,00 × 5,50 mm.
- Voisinage (`002_verif1_mesures.py`, boîtes de texte estimées à 0,8 × h par caractère) :
  - EE1 : à 1,02 mm du texte BACNAT, 2,18 mm de l'étiquette de TP14, 1,51 mm du bord ;
  - EE2 : à 1,70 mm du courtyard de TP12, 2,20 mm de sa pastille ;
  - EE3 : à 1,40 mm du courtyard de K4, 1,65 mm de ses pastilles.
- Aucun easter egg n'est sur une pastille, sous un courtyard ou sur un texte requis. La carte n'a **aucun net 48 V** (0 net contenant « 48 » ; audit : 12 V maximum).

### Critère 7 — état du fichier : REMPLI
- SHA-256 relus = SHA déclarés en fin de FINITION (PCB, `.kicad_pro`, `.kicad_sch` `FB56FFD1…5064`, Relais `C08E7C5C…6BA9`, `.kicad_dru` `2386A195…36FB`, fp-lib-table `FDB3008F…0BB6`, sym-lib-table `D8D9DFCC…1355`). **0 `.lck`** dans le projet ; aucun processus KiCad ; JETON « LIBRE ».
- **Remplissage à jour** :
  - DRC sans `--refill-zones` (`V\sans_refill\`) comparé au DRC avec : 0/0/0 ;
  - test plus fort : `KC pcb drc --refill-zones --save-board` sur une **copie** (`V\resave\`) rend un fichier **identique octet pour octet** (SHA `8C527973…1C2C`, `diff_pcb` 0/0/0). Remplissage et gouttes sont donc exactement ceux que KiCad régénère.
- **Gouttes** : 124. Ancrage mesuré par mon script : 108 sur pastille, 5 sur via, 11 sur jonction de pistes (gouttes `td_ontrackend`, VDD) ; **0 goutte sans ancrage**.
- **Board Setup** (`.kicad_pro`) : min_hole_clearance **0,35**, min_hole_to_hole **0,5**, min_text_height **1,0**, min_text_thickness **0,15**, min_silk_clearance **0,15**, silk_line_width **0,15**, silk_text_thickness **0,15**, min_track_width 0,381, min_copper_edge_clearance 0,5.
- `004_fin_pro_diff.py` GÉNÉRALE → actuel : ces 8 clés + `classes[0]/track_width` 0,3 → 0,508, rien d'autre.

### Critère 8 — mesures indépendantes par correction : REMPLI (avec V1-01)
- **Vias du plan** (`plan_donnees.json`, 23 + 2) : les **22 vias à déplacer le sont tous**, 22/22. L'ancien uuid est absent, un seul via du même net se trouve à la position du plan (± 0,0015 mm), en 0,7/0,3, `free yes`. Les 3 vias à laisser **sont en place** : de88887d (125,7 ; 96,3), 95e8b700 (125,1 ; 96,9) et 95c043fb (134,3 ; 91,8). En tout 78 vias, tous en 0,7/0,3. R06 : 7, min 0,627 mm, **0 non couverte**. D-002-04/05/06 = 2/3/2.
- **OSC1/OSC2** : 32 objets dans la GÉNÉRALE (4 vias, 22 segments, 6 zones de goutte) et 32 dans le fichier actuel, **identiques au caractère près** (0 seulement d'un côté). Les pastilles OSC sont identiques. `diff_pcb` : 0 objet OSC. Aucun TP sur OSC1/OSC2.
- **16 TP** : 16/16 conformes au plan de préparation (position, rotation, empreinte, net de la pastille). TP3 BUS_12V_F (162,4 ; 120,08) 90° ; TP13 écrit −90 = 270 ; TP1 et TP12 en variante `_GND`. Étiquettes `${VALUE}` : 32 (16 F.Cu + 16 F.SilkS), 1,4/0,381, couvertes par D-002-08.
- **Plan GND B.Cu** : `py S\002_iles_copie.py` sur ma copie (îles gardées, copie seulement) donne **1 polygone, 5 013,413 mm²**, 0 île. La GÉNÉRALE donne aussi 1 polygone (5 217,601 mm²). En F.Cu, 53 polygones avec îles gardées contre 47 dans la GÉNÉRALE : le projet les retire (mode 0), ils ne sont donc pas fabriqués.
- **Textes A05** : `<- ICSP` (117,932 ; 91,8) et `BUS RS-485` (155,5 ; 95,5), **1,0/0,15**. La plus petite sérigraphie de carte est 1,0/0,15.
- **U3** = `PIC18F45K22-I/PT` dans le PCB et le schéma.
- **Notes du schéma** : 0 texte changé (`diff_sch`). Textes **BACNAT - 03.12.2026** et **002_Contrôleur_MOTEUR V1** (4 objets, F.Cu + F.SilkS) identiques à la GÉNÉRALE. **JP1** identique à la GÉNÉRALE (nœud complet). Aucun 4e relais, aucun chemin d'arrêt d'urgence. RJ12 J9/J11 : 1/6 BUS_12V, 2/5 GND, 3 A, 4 B, inchangés.
- **`.kicad_dru`** = `002_FINAL` = `UNIFIE_2026-12-16` (SHA `2386A195…36FB`, les trois identiques), canari OUI.
- **Classe Default** : 0,508 / 0,30 / via 0,7 / 0,3.
- **Tables** : `TestPoint_EPTM` en `${KIPRJMOD}/lib_TestPoint/…` dans `fp-lib-table` et `sym-lib-table`. Les 3 fichiers de `lib_TestPoint` sont identiques à ceux du 001 (92D9FFF7, 88217419, 8C181051).
- **Contour** : 8 objets Edge.Cuts (4 gr_line et 4 gr_arc), **trait 0,15 ×8**, 0 extrémité non appariée, boîte (100 ; 70)–(174 ; 152) = **74,00 × 82,00 mm**, comme la GÉNÉRALE.

| Coin | Trou | dx / dy | Rayon | Centre de l'arc | Écart au trou |
|---|---|---|---|---|---|
| HG | M3x1 (105 ; 76) | 5,0 / 6,0 | 5,000 | (105 ; 75) | **1,000** (tangent, rayon = min) |
| HD | M3x2 (169 ; 76) | 5,0 / 6,0 | 5,000 | (169 ; 75) | **1,000** |
| BG | M3x3 (105 ; 147) | 5,0 / 5,0 | 5,000 | (105 ; 147) | 0,000 |
| BD | M3x4 (169 ; 147) | 5,0 / 5,0 | 5,000 | (169 ; 147) | 0,000 |

- **Cuivre au bord** (distance au contour réel, lignes et arcs) : remplissage **0,5005 mm** (GND B.Cu), piste 1,246, via 1,15, pastille ≥ 1,55 (cercle circonscrit). DRC : 0 `copper_edge_clearance` pour une règle de 0,5.
- **Statuts dans `correction.md`** : A01, A02, A03, A04, A05, A06, A10, C01, C03, D-002-03, gouttes, `lib_symbol_mismatch`, ARR, FIN ont tous un statut avec une mesure avant → après. A08, A09 et C02 n'en ont pas → V1-01.

### Critère 9 — rien supprimé, rien d'interdit : REMPLI
- Les 283 fichiers de la sauvegarde GÉNÉRALE (récursif) existent tous dans le projet (**0 absent**). Les sauvegardes de série `_sauvegarde_2026-12-16_avant_*` (6 dossiers) sont présentes.
- Interdits contrôlés : 0 objet OSC, JP1, notes, BACNAT/V1, RJ12, pas de 4e relais. `_drc_violations.json` du projet inchangé (432 o, 10.12).
- Hors périmètre : `004_Contrôleur_Direction_PROTO` (dernière modification 11.12), `xxx_modele_pcb` (10.12), `005_Contrôleur_LEDS` (16.12 11:03, un `.lck` d'Eeschema laissé par une session de Nathanaël, antérieure à la correction, hors carte 002).

### Critère 10 — points laissés À LA MAIN
| Point | Vraiment impossible ? | Verdict |
|---|---|---|
| 20 vias libres sans goutte | `add_via` (net, position, viaType) et `modify_trace` (layer, net, width) : aucun paramètre free/teardrops (schémas relus). L'exception b a été appliquée : 2/22 vias ont reçu une goutte. C'est l'état d'origine : 2/78 vias avaient une goutte dans la GÉNÉRALE. | justifié |
| 002-C01 (9 silk_over_copper de bibliothèque) | Aucun outil sur les `fp_line`. **Mais** un chemin existe : éditer la bibliothèque `.kicad_mod` en texte (fichiers hors de la règle MCP), puis recharger l'empreinte par `edit_component(footprint)` / `replace_component` (outil essayé au 003 sur C7 : avertissement retiré, mais gouttes et `pintype` perdus), puis l'exception b. Non essayé. | **V1-02** |
| D-002-03 (24 traits 0,10 des entretoises) | Même chemin que 002-C01. La bibliothèque est commune aux 4 cartes ; la note du chef de projet (§ 3) le laisse à la main. | V1-02 (décision du chef de projet à confirmer) |
| 6 `lib_symbol_mismatch` | `update_symbol_from_library` essayé (003, sonde 004) : ERC inchangé, effet de bord sur `exclude_from_sim`. | justifié |
| 002-C03 TX1 | Limite géométrique (310 positions refusées), pas une limite d'outil. | justifié |
| Option « −1,0 mm en haut » | Faisable par le MCP, mais c'est une décision de Nathanaël, non une correction demandée. | justifié |

## HYPOTHÈSES
- H1 : les boîtes de texte des easter eggs sont estimées (0,8 × h par caractère + trait). La largeur réelle d'EE1 peut aller jusqu'à environ 17 mm (audit § 8), ce qui ne change pas les marges (≥ 1 mm). NON VÉRIFIÉ au rendu.
- H2 : la répartition des ancrages de gouttes (5 via / 108 pastille / 11 jonction) dépend de la tolérance de mon script (0,02 mm). La FINITION en compte 3 sur via et 12 piste-piste : l'écart vient de la classification (une goutte près d'un via et d'une pastille). Le total sans ancrage est 0 dans les deux cas.
- H3 : la route de V1-02 aurait des effets de bord (gouttes et `pintype` des pastilles rechargées, mesurés au 003). Elle toucherait aussi une bibliothèque commune aux 4 cartes. NON ESSAYÉE.

## RECOMMANDATIONS
1. V1-01 : ajouter à `correction.md` trois lignes de statut : 002-A08 « hors phase CORRECTION, étape 5 (BOM) », 002-A09 « hors phase CORRECTION, étape 5 (Gerber, 148 trous attendus, mesurés 148 par pcbcheck) » et 002-C02 « couvert par D-002-01, 298 traits, Q2 ».
2. V1-02 : si Nathanaël veut 0 avertissement, faire d'abord un essai sur une COPIE : corriger `Spacer_M3x10mm` (traits 0,15) et les 3 empreintes F1/F2/D2 dans une copie de bibliothèque, puis `edit_component(footprint)`, puis l'exception b, puis `drc_copie.py`, netcompare et `pcbcheck_derog.py`. Sinon, garder la décision Q2 et la marquer « acceptée » plutôt que « aucun outil ».
3. Fabrication à partir du PCB `8C527973…1C2C` et du `.kicad_pro` `AB1C369D…C82A` : 148 trous (78 vias + 60 PTH + 10 NPTH), contour 74 × 82 avec 4 arcs R 5. Après toute retouche, refaire `pro_board_setup.py --essai`, l'exception b et ce contrôle.
