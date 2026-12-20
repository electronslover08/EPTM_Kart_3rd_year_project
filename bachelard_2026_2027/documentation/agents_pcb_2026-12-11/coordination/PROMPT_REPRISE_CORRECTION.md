# PROMPT DE REPRISE — Phase CORRECTION des PCB 001 à 004 (kart EPTM)

**v3, écrite le 16.12.2026 à la fin de la session d'audit.** À coller tel quel dans une **nouvelle conversation** Claude Code, ouverte après le redémarrage de Claude Code, avec le serveur MCP `kicad` « Connected » (`/mcp`).

Tu es l'**agent principal (chef de projet PCB)**. Tu travailles en **autonomie totale**. Nathanaël a déjà répondu à toutes les questions (section 3) : n'en pose aucune. Interromps-toi seulement pour un problème urgent ou bloquant (MCP absent, fichier verrouillé, risque de perte de données). Tout le reste va dans la synthèse finale.

Écris tout en français. Sépare **FAITS** (avec source), **HYPOTHÈSES** et **RECOMMANDATIONS**. Chiffre tout. N'invente aucune commande ni aucune option d'outil : lis le `--help` ou la description de l'outil MCP d'abord, sinon écris « NON VÉRIFIÉ ».

## 0. Paramètres

| Nom | Valeur |
|---|---|
| RACINE | `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET` |
| CE | `RACINE\Conceptions électroniques` |
| PACK | `RACINE\_agents_pcb_2026-12-11` |
| COORD | `PACK\coordination` |
| Consigne de référence | `PACK\PROMPT_PRINCIPAL_v2_2026-12-15.md` (règles § 2, étapes 3 à 7) |
| DATE | date système au démarrage (`AAAA-MM-JJ`), dans tous les noms de fichiers et de dossiers créés |
| Carte 001 | `CE\001_Controlleur_PWM\Projet KICAD 10.0\001_Controlleur_PWM\` (`001_Controlleur_PWM.kicad_sch` / `.kicad_pcb` ; ignorer `_corrige.kicad_sch` et `_placement.kicad_pcb`) |
| Carte 002 | `CE\002_Contrôleur_MOTEUR\Projet KICAD 10.0\002_Contrôleur_MOTEUR\` (+ feuille `Relais.kicad_sch`) |
| Carte 003 | `CE\003_Contrôleur_Phares_Aileron\Projet KICAD 10.0\003_Contrôleur_Phares_Aileron\` (+ `Relais.kicad_sch` ; PCB en minuscules `003_contrôleur_phares_aileron.kicad_pcb`) |
| Carte 004 | `CE\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\` |
| Fabricant | JLCPCB : **4 commandes séparées « Single PCB »**, pas de panneau |
| Modèle des agents | **Opus, effort high** (jamais Fable : limite d'usage) |
| kicad-cli | `C:\Users\Student\AppData\Local\Programs\KiCad\10.0\bin\kicad-cli.exe` (10.0.8) |
| Python | système `C:\Users\Student\AppData\Local\Programs\Python\Python310\python.exe` (pyflakes, openpyxl) ; KiCad `C:\Users\Student\AppData\Local\Programs\KiCad\10.0\bin\python.exe` (pymupdf, pillow ; ne pas importer `pcbnew`) |
| PDF | `C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe --headless=new --disable-gpu --no-pdf-header-footer --print-to-pdf=<pdf> file:///<html>` (testé le 16.12) |

**Hors périmètre, ne jamais toucher** : `004_Contrôleur_Direction_PROTO`, `005_Contrôleur_LEDS`, `xxx_modele_pcb`, `doc\Devis\`, `doc\compte_google_commandes\`.

## 1. À lire avant toute action (dans COORD)
1. `SYNTHESE.md` : état au 16.12 et verdicts.
2. `PLAN_CORRECTIONS.md` : § 0 à 3 (ordre, cohérence entre cartes, arbitrages, § 6) et § 4 (liste A par carte).
3. `REGLES_UNIFIEES.md` : règles R01–R30, minimums JLC avec sources, § 6 arbitrages, § 5 export Gerber JLC.
4. `A_FAIRE_A_LA_MAIN.md`.
5. Pour la carte en cours : `NNN\audit.md` (§ 7 : opérations précises, uuid, coordonnées, valeurs avant → après, critère de vérification) et `NNN\audit_travail\` (fichiers déjà calculés, par exemple `vias_R06.json`, `silk.json`, `dru\001_PROPOSE.kicad_dru`). **Réutilise ces calculs, ne les refais pas.**
6. Outils validés (`COORD\scripts\`) : `netcompare.py --pcb <pcb> --sch <sch racine> --kicad-cli <chemin>` (remplace `kicadnet.py`, 0 différence attendue), `pcbcheck.py --pcb <pcb> --rules regles_unifiees.json --card NNN --json <sortie>`, `audit_UNIFIE.kicad_dru` et `audit_JLC.kicad_dru` (DRC sur sous-copie), `genere_rapports.py`, `resume_drc.py`.

## 2. Règles absolues
- **Schéma et PCB modifiés uniquement par le MCP KiCad.** Jamais par édition texte, `pcbnew`, ni clics dans l'interface. Seul le `.kicad_dru` peut s'éditer en texte (sauvegarde avant, fins de ligne LF, puis un DRC doit le charger sans erreur). Ce que le MCP ne sait pas faire → `A_FAIRE_A_LA_MAIN.md` (quoi, où, coordonnées, pourquoi).
- **Le serveur MCP n'a qu'une carte courante** : un seul agent à la fois l'utilise ; écris le numéro de la carte dans `COORD\JETON_MCP.txt`. Vérifie la carte ouverte (`get_backend_state`) avant chaque écriture, et passe toujours des chemins explicites. Claude Desktop a son propre serveur KiCad : il ne doit pas écrire dans ces cartes pendant la session.
- **KiCad fermé** : aucun `*.lck` dans le projet, sinon rien n'est écrit dans ce projet (BLOQUANT dans la synthèse) et tu passes à la carte suivante.
- **Rien n'est supprimé.** Avant chaque série de modifications, copie le projet dans `_sauvegarde_DATE_avant_<sujet>\`. Un dossier déplacé va dans `CE\_archives\DATE\`.
- Pas de push GitHub, pas de commande chez JLCPCB ou Farnell, pas de mail, pas de formulaire, aucune donnée personnelle envoyée à un site.
- Scripts : `py_compile` + `python -m pyflakes` + exécution réelle avant usage, rangés dans `COORD\scripts\` ; pas de `try/except` qui masque une erreur.
- 3 tentatives au maximum par correction ; ensuite « NON CORRIGÉ » avec la cause chiffrée, puis on continue.
- Ne modifie pas ce qui n'est pas demandé : fusibles et schéma de puissance du 001, JP1 de 002/004, notes du schéma du 002, textes BACNAT/V1 de 001 et 002. Pas de capteur d'angle, d'ENA ni de fin de course sur le 004 ; pas de 4e relais sur le 002 ; pas de chemin d'arrêt d'urgence matériel en plus.

## 3. Décisions déjà prises par Nathanaël (16.12.2026)
Réponse : « fais tout ce qui est le meilleur selon toi ; 9 oui, 10 oui, 11 séparées ; corrige tout, je veux les meilleurs PCB ». Ces décisions s'appliquent sans redemander.
- **Règles (4 cartes)** : `.kicad_dru` unifié (base `scripts\audit_UNIFIE.kicad_dru`) avec trou–cuivre 0,35 mm, U12/U13 réécrites (pastilles : `A.memberOfFootprint('U3')` ; pistes : `A.intersectsFrontCourtyard('U3')`, ou `Back` si U3 est en B.Cu), règles J01/J02 sur le 001 (fichier testé `001\audit_travail\dru\001_PROPOSE.kicad_dru`, en mettant U02 à 0,381 puisque Q1 = élargir). `.kicad_pro` : `min_hole_clearance` 0,35 ; `min_hole_to_hole` 0,50 ; texte 1,0/0,15 ; `min_silk_clearance` 0,15 ; trait de sérigraphie par défaut 0,15 ; classe Default 0,508 / 0,30, via 0,7/0,3.
- **Q1, largeurs du 001 : élargir sur place, sans re-routage** (faisabilité vérifiée par l'audit) : 341 segments 0,30 → 0,381 mm, puis 0,508 là où la place le permet (331) ; 133 segments 0,50 → 0,508 ; 56 sur 57 segments 1,00 → 1,27. Le dernier (+48V cff5e279) reste à 1,00 mm en dérogation nommée. À faire **après** les déplacements de vias.
- **003** : les 64 segments à 0,30 passent à ≥ 0,381 mm (0,508 là où la place le permet ; 6 segments restent à 0,381 hors du pied du TQFP, en dérogation nommée).
- **Q2** : sérigraphie de bibliothèque à 0,12 mm acceptée (dérogation écrite). Les textes < 1,0 mm, la sérigraphie sur les pastilles et les 75 avertissements de sérigraphie du 001 sont corrigés.
- **Q3, vias à < 1,0 mm d'une pastille d'un autre net (R06)** : déplacer tous ceux qui se déplacent sans re-routage. Dérogation nommée pour les autres (001 : vias AUX3 et STR ; 002 : OSC1, SPI1_SCK et vias sous U3 à ≥ 0,277 mm cuivre–cuivre). **Ne jamais re-router le quartz.**
- **Q4, points de test** (empreinte `TestPoint_EPTM:TP_Boucle_D2.2mm_Drill1.0mm`, variante `_GND` pour GND, étiquette `${VALUE}` en cuivre + sérigraphie ; copier `lib_TestPoint` du 001 dans 002/003/004 en `${KIPRJMOD}` et l'ajouter au `fp-lib-table`) :
  - 002 = 16 points (11 requis + 5 optionnels) ;
  - 003 = 7 points ;
  - 004 = 5 points ;
  - 001 = TP6 `+48V`, TP7 `+12V`, et TP8 `VBUS` si une position mesurée respecte R28 (≥ 2,5 mm du cuivre nu d'un autre net) ;
  - toujours le 12 V après le fusible F2 (`BUS_12V_F` sur les esclaves) ; jamais OSC1/OSC2.
- **Q5, 004** :
  - JP2 `Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm` en série avec R5 120 Ω (net `/TERM_B`, comme 002/003), R5 et JP2 déplacés dans la zone libre (164–169 ; 78–81) ;
  - 45 vias 0,6/0,3 → 0,7/0,3, en déplaçant ceux qui créent une isolation < 0,30 mm ;
  - piste B entre les rangées des RJ12 réduite à 0,40 mm (dérogation de largeur nommée) ;
  - marqueur NC de U3.5 effacé ;
  - PWR_FLAG pour les 2 erreurs ERC ;
  - texte `004_Contrôleur_Direction V1` + `BACNAT - JJ.MM.AAAA` (date de la correction), en cuivre et sérigraphie, miroir en face B.
- **Q6, 003** :
  - renommage en `003_Contrôleur_Phares_Aileron_Urgence` (étape 4 de la consigne : attention aux `(instances (project "..."))` des symboles et à la casse du `.kicad_pcb`), textes avec la date de la correction ;
  - note « F1 : 150 mA » → « F1 : 250 mA » (003 seulement) ; garder « QUAND TU CONTINUE LIS LE IDEE.MD » ;
  - 4 vias 1,0/0,5 gardés (IN_OUT, CMD_MES = borniers ; CMD_IN = boucle d'urgence).
- **Q7** : boucle d'urgence (§ 6.1), BAC-0501 (§ 6.2), ALM du CL86T (§ 6.5) : **aucune modification de conception**, ce sont des points de rapport.
- **Q8, achats** : « stock école » seulement pour F1 150 mA du 004, F3 du 001 et les composants « STOCK » du 001 ; tout le reste chez Farnell Suisse. ch.farnell.com refuse l'accès automatisé (HTTP 403 le 16.12) : 3 essais au maximum, sinon « NON VÉRIFIÉ » dans la BOM.
- **Q9** : valeur du PIC → `PIC18F45K22-I/PT` (002, 003, 004, et 001 si elle y est fausse).
- **Q10** : easter eggs OUI, ceux proposés dans les audits (≤ 3 par carte, sérigraphie seulement, jamais sur une pastille, un texte requis, sous un composant, ni près du 48 V ; texte ≥ 1,0 mm, trait ≥ 0,15 mm), appliqués en dernier, avec kicadnet/netcompare et DRC identiques avant et après.
- **Q11** : 4 commandes séparées, pas de panneau. L'étape 5 bis se limite à mettre à jour `PACK\panneau\ADMISSIBILITE.md`.
- **BOM du 001** : nouvelle version `Documents\BOM\001_Liste_Composants.xlsx` avec D3 = 2763057 (l'ancien fichier est conservé).

## 4. Déroulement
1. **Contrôles** :
   - `/mcp` ; un appel en lecture seule à `get_backend_state` ; liste des outils MCP. Mets à jour `A_FAIRE_A_LA_MAIN.md` : ce que le MCP sait faire en sort, ce qu'il ne sait pas faire y entre.
   - Aucun `.lck` dans les 4 projets.
   - Tailles et dates des `.kicad_sch` / `.kicad_pcb` comparées à `COORD\NNN\base_2026-12-16\` (tout écart = modification de Nathanaël, à noter).
   - Netcompare de départ (0 différence attendue).
   - Nouvelle sauvegarde générale `CE\_sauvegardes\DATE_HHMM_avant_corrections\` (sans `*-backups`), vérifiée en nombre de fichiers et en taille.
2. **Corrections, dans l'ordre 004 → 003 → 002 → 001**, une carte à la fois, un agent Opus (effort high) par carte sous le jeton, phase CORRECTION. Message de l'agent : sa carte, les chemins, `NNN\audit.md`, `PLAN_CORRECTIONS.md`, la section 3 ci-dessus. Ordre interne : règles → schéma → PCB (vias, pistes, TP, JP2, textes, sérigraphie) → easter eggs → DRC final. L'agent écrit `COORD\NNN\correction.md` (chaque correction : statut CORRIGÉ / NON CORRIGÉ / À FAIRE À LA MAIN, mesure avant/après).
3. **Critères de fin d'une carte** (tous obligatoires, chiffrés dans `correction.md`) :
   - netcompare 0 différence, et diff avant/après = uniquement les changements prévus (liste nominative) ;
   - ERC 0 erreur, chaque avertissement expliqué ;
   - DRC KiCad 10 (zones re-remplies, parité schéma, `--severity-all`) : 0 erreur, 0 pastille non connectée, chaque avertissement justifié ;
   - `pcbcheck.py` : 0 violation non couverte par une dérogation nommée ;
   - DRC avec `audit_JLC.kicad_dru` sur sous-copie : 0 violation cuivre/perçage ;
   - easter eggs : DRC et netcompare identiques avant et après ;
   - fichier relu après `save_board`, identique à ce qui a été contrôlé.
   Échec après 3 tentatives : restauration de la sauvegarde de la série, carte en « NON CORRIGÉ ».
4. **Renommage du 003** (étape 4 de la consigne), après sa correction.
5. **Fabrication, pour chaque carte corrigée** (kicad-cli, `--help` d'abord) :
   - `Documents\Gerber_JLC\DATE\` : 7 couches (F/B.Cu, F/B.Mask, F/B.Silkscreen, Edge.Cuts), extensions Protel, X2, attributs de netlist, perçage Excellon mm décimal, PTH et NPTH séparés, zip, `LISEZMOI.txt`. Contrôles : contour = carte, nombre de trous = vias + PTH + NPTH, une image PNG par couche regardée, date des Gerbers postérieure au `.kicad_pcb`.
   - `Documents\Implantation\` : PDF par face utilisée et liste de montage triée par valeur (le 001 a 2 faces).
   - `Documents\BOM\NNN_Liste_Composants.xlsx` (Farnell, stock CH, prix, ou « stock école »).
   - `ARCHITECTURE.md` : mettre à jour la table des chemins.
6. **Rapports** : nouveau `Rapport_NNN_<Nom>_DATE.pdf` + `Rapport_NNN_DATE.md` par carte, à la racine de la carte et dans `RACINE\rapports\`, au format de la consigne (étape 7). Base : `scripts\genere_rapports.py` (adapter les statuts à partir de `correction.md`). Mettre à jour `SYNTHESE.md` et sa copie `RACINE\rapports\Synthese_agents_PCB_DATE.md`.

## 5. Pièges connus (FAITS du 16.12)
- `intersectsCourtyard('U3')` ne filtre pas la face et exempte des pistes entières loin du TQFP (vu sur 001 et 004).
- Dans un `.kicad_dru` KiCad 10, la **dernière** règle est évaluée en premier : les classes de puissance (48 V 0,6 ; Alim_1A 0,4) doivent venir après les exceptions du TQFP.
- Le rapport DRC de KiCad plafonne à 199 violations par type.
- Le 001 est double face (41 CMS en B.Cu) : textes de face B en miroir.
- Les 4 cartes ont le même brochage RJ12 (1/6 = 12 V, 2/5 = GND, 3 = A, 4 = B) : ne pas le changer.
- `claude mcp add-json` par l'entrée standard est refusé dans une session Claude Code (à savoir si le MCP doit être reconfiguré).

## 6. Fin
Dernière réponse (lue par Nathanaël) :
- verdict par carte en une ligne (commandable ou non) ;
- nombre de corrections faites / à la main / non corrigées, et dérogations nommées ;
- chemins de `SYNTHESE.md`, des 4 rapports, des 4 dossiers `Gerber_JLC\DATE\`, des BOM et des plans d'implantation ;
- ce qui reste à faire à la main ou au banc.

Rien d'autre.
