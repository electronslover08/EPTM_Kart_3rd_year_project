# Note du chef de projet pour la carte 001 — 2026-12-16 18:20

**DÉCISION DE NATHANAËL (16.12, 21:55) — prime sur tout le reste pour l'agent FABRICATION** : « Pas besoin de faire de Gerber ni de BOM ». Agent fabrication du 001 : ne produis **ni Gerber, ni perçage, ni zip, ni LISEZMOI, ni BOM** (la BOM 001 avec D3 = 2763057 n'est plus demandée) ; produis seulement les plans d'implantation des 2 faces et la liste de montage (`Documents\Implantation\`). Codes Farnell : « c'est tout bon » (aucune vérification, aucune mention « à la main »).

À lire AVANT d'exécuter `correction_2026-12-16\preparation\PLAN_MCP.json`. Cette note prime sur le plan.

1. Si `PLAN_MCP.json` ou `PLAN_MCP.md` n'existe pas encore dans `COORD\001\correction_2026-12-16\preparation\`, ou si le SHA-256 du `.kicad_pcb` a changé depuis la préparation : refais la préparation nécessaire toi-même avant d'écrire (mêmes règles que la préparation : simulation sur copie, jamais sur le projet).
2. Règles du 001 : `.kicad_dru` = `001_PROPOSE.kicad_dru` adapté (U02 0,381 ; U04 0,35 ; U12 limitée à `A.Layer == 'B.Cu'` ; U13 `memberOfFootprint('U3')` ; J01/J02 pour J2–J8 ; U10/U11 en dernier). Ne pas utiliser `intersectsFront/BackCourtyard` sur le 001 (U3 est en B.Cu, audit § 2.6).
3. Quartz : aucun objet des nets OSC1 / OSC2 n'est déplacé ni re-routé (Q3). Fusibles, schéma de puissance, textes BACNAT / V1 : inchangés.
4. Décisions du chef de projet après lecture de la préparation (18:35) :
   - **D-001-02 (logo U4, polygones pleins) et D-001-03 (traits de 0,10 mm des entretoises 00_Mecanic:Spacer_M3x10mm)** : passer à l'état « decidee » dans `derogations.json`, au titre de Q2 (sérigraphie de bibliothèque acceptée), avec la justification : polygones pleins = trait sans effet ; entretoises = traits internes d'empreinte que le MCP ne peut pas modifier, effet seulement visuel. Recommandation à la main : passer l'empreinte à 0,15 mm. Même décision sur les 4 cartes (le 004 les couvre déjà).
   - **Valeurs des TP à 3 caractères** (« 48V », « 12V », « BUS ») : acceptées (lisibilité et isolation de l'étiquette cuivre fixe à 3,9 mm).
   - **Valeur de J2 « BATT/PROG »** (trait 0,125) : c'est une information de montage utile. Ne pas la perdre : poser un texte de carte F.SilkS « BATT/PROG » en 1,0 / 0,15 à la même place (`add_board_text`, position vérifiée par DRC), puis masquer le champ Value de J2 (`move_footprint_text visible=false`). Si la place manque, garder le champ et laisser ce point à la main.
   - **2e « * » de U2** : si le MCP ne peut pas le toucher, il reste seul à sa position d'origine une fois le premier déplacé : vérifier par DRC qu'il ne chevauche plus rien ; sinon à la main.
   - **Vias VDD 0,8/0,4** : `set_design_rules(viaDiameter 0.8, viaDrill 0.4)` juste avant `add_via`, puis contrôle de `size` et `drill` dans la réponse ; si le perçage n'est pas 0,4, supprimer ce via et le reposer en 0,7/0,3 seulement si l'IPC le permet (VDD ≤ 162 mA, 0,7/0,3 ≈ 1,5 A : oui), et le noter. Remettre ensuite `set_design_rules(viaDiameter 0.7, viaDrill 0.3)`.
   - Via GND `d5494267` déplacé pour l'étiquette de TP6 : accepté (plan de préparation).
