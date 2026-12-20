# Admissibilité au panneau JLC — 2026-12-16

**En tête : `PACK\panneau\entrees\` est vide (0 fichier ; dossier créé le 16.12 car le PACK n'existait pas). Le panneau ne concerne donc que les 4 cartes du kart.**

**Aucun panneau n'a été produit le 16.12**, pour trois causes indépendantes (FAITS) :
1. Les cartes ne sont pas en version finale : la phase CORRECTION (étape 3) n'a pas pu être faite (serveur MCP KiCad absent). Un panneau fait aujourd'hui figerait des défauts connus (voir les audits).
2. L'outil n'est pas installé : `kikit` absent du Python système et du Python de KiCad 10 (`pip list`, 16.12).
3. Compatibilité de l'outil (relue le 16.12, sources dans `COORD\jlc_releve_verifie_2026-12-16.json`) : KiKit 1.8.1 (PyPI, 05.08.2026) supporte KiCad 10 depuis 1.8.0, mais l'issue #938 signale une erreur `SwigPyIterator` avec KiCad ≥ 10.0.6 (ici **10.0.8**), corrigée seulement sur la branche `master` (commit ff94e84, non publié). Et la FAQ KiKit indique qu'un panneau de **cartes différentes** n'est pas faisable avec la CLI `kikit panelize` : il faut un script Python utilisant KiKit comme bibliothèque. → **NON VÉRIFIÉ, pas de panneau.**

## Tableau d'admissibilité (fichiers du 16.12, avant corrections)

Mesures : `COORD\NNN\base_2026-12-16\pcbcheck.json` et `drc_JLC.json` (DRC KiCad 10.0.8 avec les minimums JLC de `COORD\scripts\audit_JLC.kicad_dru`). Minimums JLC : [CAP] https://jlcpcb.com/capabilities/pcb-capabilities.

| Carte | Fichier | Dimensions (mm) | Couches | Épaisseur | Cuivre | Finition | Contour fermé | Piste min mesurée · JLC 0,10 | Isolation (DRC JLC 0,10 / CMS 0,15) | Via min trou/anneau · JLC 0,15/0,05 | PTH min / anneau · JLC 0,15/0,18 | Trou-trou pastilles · JLC 0,45 | Cuivre-bord · JLC 0,20 (V-cut 0,40) | Sérigraphie h/trait · JLC 1,0/0,15 | Verdict |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 001 | `001_Controlleur_PWM.kicad_pcb` (1 026 237 o, 11.12 15:17) | 75,0 × 88,0 rectangle | 2 | 1,6 | non déclaré (empilage absent) → 1 oz à commander | non déclarée | oui | 0,30 ✓ | 0 violation ✓ | 0,30 / 0,20 ✓ | 0,76 / 0,25 ✓ | 0 violation à 0,50 ✓ | ≥ 0,50 ✓ | 0,8 / 0,125 ✗ | Fabricable JLC (cuivre, perçage) ; sérigraphie à reprendre ; **non admise aujourd'hui : version non finale** |
| 002 | `002_Contrôleur_MOTEUR.kicad_pcb` (1 160 127 o, 10.12 08:26) | 74,0 × 82,0 rectangle | 2 | 1,6 | non déclaré | non déclarée | oui | 0,508 ✓ | 0 ✓ | 0,30 / 0,20 ✓ | 0,76 / 0,25 ✓ | ✓ | ✓ | 0,8 / 0,15 ✗ | idem |
| 003 | `003_contrôleur_phares_aileron.kicad_pcb` (1 493 601 o, 10.12 10:35) | 104,3 × 82,0 rectangle | 2 | 1,6 | non déclaré | non déclarée | oui | 0,30 ✓ | 0 ✓ | 0,30 / 0,20 ✓ | 0,76 / 0,25 ✓ | ✓ | ✓ | 0,8 / 0,15 ✗ | idem |
| 004 | `004_Contrôleur_Direction.kicad_pcb` (881 950 o, 11.12 15:41) | 100,0 × 54,0 rectangle | 2 | 1,6 | non déclaré | non déclarée | oui | 0,508 ✓ | 0 ✓ | 0,30 / **0,15** ✓ | 0,76 / 0,25 ✓ | ✓ | ✓ | 0,9 / 0,15 ✗ | idem |

Les 4 cartes respectent tous les minimums JLC de cuivre et de perçage (0 violation). Les seuls écarts JLC sont de sérigraphie (textes < 1,0 mm, traits 0,12 mm des empreintes standard, sérigraphie < 0,15 mm des pastilles) : défauts d'aspect, JLC retire d'office la sérigraphie posée sur du cuivre nu [CHAR].

## Choix de séparation (RECOMMANDATION chiffrée, pour la future étape 5 bis)

Contours réels : 4 rectangles de tailles toutes différentes (largeurs 74 / 75 / 100 / 104,3 ; hauteurs 54 / 82 / 82 / 88).

- **V-cut seul : impossible sans chutes.** Une ligne de V-cut doit traverser tout le panneau en ligne droite [PAN]. Exemple de disposition en 2 rangées : rangée 1 = 003 + 002 (hauteur commune 82 → V-cut horizontal possible), rangée 2 = 001 (88) + 004 (54) : hauteurs différentes ; la coupe verticale entre 003 et 002 (x = 104,3) ne tombe pas sur celle entre 004 et 001 (x = 100) : elle couperait une carte. Il faudrait des chutes de remplissage.
- **Recommandé : fraisage + mouse bites**, écart 2 mm entre cartes [CAP], languettes ≥ 5 mm avec mouse bites [CAP], trous 0,5–0,8 mm (blog : groupes de 5 à 8 trous de 0,60 mm) [CAP] [MB], rails 5 mm haut et bas (3 mm min) [CAP]. Bord de carte fraisé : cuivre ≥ 0,2 mm [CAP] ; les cartes ont ≥ 0,5 mm (R13) ✓.
- Disposition indicative : rangée 1 = 003 (104,3) + 2 + 002 (74) = 180,3 mm × 82 ; rangée 2 = 004 (100) + 2 + 001 (75) = 177 mm × 88. Panneau ≈ (180,3 + 2 × 5) × (82 + 2 + 88 + 2 × 5) = **190,3 × 182 mm** : < 200 × 250 mm, donc quantité garantie [ORD] ; plus grand côté < 250 mm (conseil mouse bites [MB]).
- Bornes JLC : 4 designs différents → supplément « Different Design » (montant **NON TROUVÉ**, calculateur dynamique) ; **10 designs max** par panneau client [ORD] [PAN] : avec les cartes d'autres élèves, prévoir un panneau par groupe de ≤ 10 designs.

## Options de commande JLC que Nathanaël devra choisir (aucune commande passée)

| Option | Recommandation | Pourquoi (chiffres, source) |
|---|---|---|
| Base Material / Layers / Thickness | FR-4, 2, 1,6 mm | = conception (R27) ; tolérance ± 10 % [CAP] |
| Outer Copper Weight | 1 oz | conception et règles à 1 oz ; 2 oz exige anneau PTH 0,254 et piste 0,16 [CAP] (respectés, mais inutile) |
| Delivery Format | **à trancher (Q5)** : 4 commandes « Single PCB » ou 1 « Panel by Customer » | le prix spécial ≤ 102 × 102 mm est **perdu** en panneau [XTRA] ; 001, 002, 004 y ont droit, 003 (104,3 mm) non. Comparer les deux devis en ligne. |
| Different Design | 1 par carte seule ; 4 pour le panneau | [DD] |
| Surface Finish | HASL sans plomb (LeadFree HASL) ; ENIG si budget | TQFP 0,8 mm soudé à la main : HASL suffit ; ENIG = surface plane [QUOTE] |
| PCB Color / Silkscreen | Vert / blanc | pont de masque min 0,10 mm en vert, 0,13 en noir/blanc [CAP] |
| Mark on PCB | Remove Mark | « Order Number » n'existe plus depuis mai 2026 ; pas de marquage par défaut (https://jlcpcb.com/help/article/how-to-mark-on-pcb) |
| Electrical Test | Flying Probe Random Test (gratuit) | [QUOTE] |
| Confirm Production File | Oui | « fortement recommandé » (https://jlcpcb.com/help/article/how-to-confirm-the-production-file) |
| Edge Rails / Fiducials | Rails seulement si panneau ; fiducials inutiles sans assemblage | [CAP] |
