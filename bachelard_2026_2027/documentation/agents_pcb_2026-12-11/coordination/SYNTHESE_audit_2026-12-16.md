# Synthèse — révision des PCB 001 à 004 — DATE = 2026-12-16

## En tête (à lire d'abord)
- **Aucune modification de schéma ni de PCB n'a été faite.** Le serveur MCP KiCad n'était pas chargé dans la session (il était déclaré dans `~/.claude/settings.json`, un emplacement que Claude Code ne lit pas pour les serveurs MCP). Conformément à l'étape 0 de la consigne : audit et rapports seulement. Le serveur a été ajouté à Claude Code en portée utilisateur à 11:15 et répond « Connected » ; il sera utilisable dans une **nouvelle conversation** (`MCP_KICAD_NON_CHARGE.md`).
- **Le dossier PACK n'existait pas** (ni `contexte\`, ni `kicadnet.py`, ni les agents `verif-pcb-*`). Il a été créé ; la consigne y est enregistrée (`PROMPT_PRINCIPAL_v2_2026-12-15.md`). Seule source des décisions du 11.12 : le § 5 de la consigne. `kicadnet.py` est remplacé par `scripts\netcompare.py` (validé par test de mutation).
- **`panneau\entrees\` est vide** : le panneau ne concerne que les 4 cartes du kart, et **il n'a pas été produit** (cartes non finales, KiKit absent, bug KiKit #938 avec KiCad ≥ 10.0.6).
- Limite d'usage atteinte à 11:30 : les 4 audits ont été relancés sur Opus, effort high ; la revue croisée par un second agent (étape 6) a été abandonnée. La cohérence entre cartes a été contrôlée par l'agent principal (`PLAN_CORRECTIONS.md` § 1).

## Verdict par carte

| Carte | Commandable en l'état | Gravités (B / Ma / Mi / I) | A non corrigées | B proposées | C à la main | Raison principale |
|---|---|---|---|---|---|---|
| 001 PWM | **non** | 1 / 4 / 10 / 7 | 11 | 5 | 6 | règles plus fines que JLC ; TP +12 V / +48 V absents ; sérigraphie (75 avertissements) non reprise ; pas de Gerber JLC |
| 002 MOTEUR | **non** | 1 / 3 / 6 / 10 | 9 | 1 | 3 | règles plus fines que JLC ; 0 point de test ; pas de BOM ni de Gerber JLC |
| 003 Phares/Aileron | **non** | 0 / 6 / 8 / 8 | 11 | 5 | 3 | 64 segments à 0,30 mm ; 0 TP ; renommage non fait ; arrêt d'urgence non sûr par défaut (§ 6.1, MAJEUR) |
| 004 Direction | **non** | 0 / 10 / 10 / 3 | 16 | 3 | 4 | pas de JP2 (R5 permanente) ; vias 0,6/0,3 ; pas de `.kicad_dru` ; NATBAC ; ERC 2 erreurs ; 0 TP |

Total : **0 correction faite**, **47 A à appliquer** (NON CORRIGÉ, MCP absent), **14 B proposées**, **16 C à la main**.

Point commun positif (FAIT, DRC KiCad 10.0.8 avec les minimums JLC relus) : **les 4 cartes sont fabricables par JLC côté cuivre et perçage** (0 violation d'isolation, de trou, d'anneau ou de bord ; netlist schéma ↔ PCB : 0 différence). Ce qui les bloque : les règles du projet (héritées d'Eurocircuits, plus fines que JLC), les demandes du 11.12 non encore faites, et l'absence de fichiers de fabrication JLC.

## Choix Opus / Fable et ce qu'il a donné
Choix initial (`CHOIX_MODELES.md`) : Fable pour 001 et 003, Opus pour 002 et 004. La limite d'usage a fait échouer les 4 premiers audits ; ils ont été refaits **tous en Opus, effort high** (demande de Nathanaël), en réutilisant les fichiers de travail. Résultat : 4 audits complets (44 à 64 Ko), avec mesures, coordonnées et critères de vérification.

## Règles unifiées et écarts aux minimums JLC
`REGLES_UNIFIEES.md` : règles R01–R30, 302 valeurs JLC relues sur jlcpcb.com et confirmées par un vérificateur indépendant, avis de l'advisor intégré (§ 6). Écarts BLOQUANTS au niveau des règles (règle plus fine que JLC), sur les 4 cartes : trou–cuivre 0,25 (JLC 0,28), trou–trou 0,25 (JLC 0,45), texte 0,8 / 0,08 (JLC 1,0 / 0,15), sérigraphie–pastille 0 (JLC 0,15), trait de sérigraphie par défaut 0,10 (JLC 0,15). Correction : `.kicad_dru` unifié avec trou–cuivre à 0,35 (0 violation mesurée sur les 4 cartes) et `.kicad_pro` à régler (`PLAN_CORRECTIONS.md` § 2).

## Panneau
Cartes admises : aucune aujourd'hui (versions non finales) ; techniquement, les 4 respectent JLC hors sérigraphie. Séparation recommandée : **fraisage + mouse bites, 2 mm entre cartes**, rails de 5 mm. Le V-cut est impossible sans chutes, car les 4 rectangles ont des dimensions toutes différentes. Panneau indicatif ≈ 190 × 182 mm. Bornes JLC : 10 designs maximum par panneau ; le prix spécial ≤ 102 × 102 mm est perdu en panneau. Options de commande : `panneau\ADMISSIBILITE.md`.

## Fichiers produits
- Coordination : `_agents_pcb_2026-12-11\coordination\` — `REGLES_UNIFIEES.md`, `ARCHITECTURE.md`, `CHOIX_MODELES.md`, `PLAN_CORRECTIONS.md`, `A_FAIRE_A_LA_MAIN.md`, `NNN\audit.md`, `NNN\base_2026-12-16\` (ERC, DRC, netlist, mesures), `scripts\` (netcompare, pcbcheck, règles d'audit, générateur de rapports), `PROMPT_REPRISE_CORRECTION.md`.
- Rapports (nouveaux, les anciens sont conservés) : `CE\NNN_<Nom>\Rapport_NNN_<Nom>_2026-12-16.pdf` et `Rapport_NNN_2026-12-16.md`, copiés dans `RACINE\rapports\`.
- Panneau : `_agents_pcb_2026-12-11\panneau\ADMISSIBILITE.md`.
- Sauvegarde générale : `CE\_sauvegardes\2026-12-16_1020_avant_agents\` (807 fichiers, vérifiée). Sauvegarde de `.claude.json` : `C:\Users\Student\.claude.json.bak-2026-12-16_1114`.
- **Non produits** : Gerbers JLC, plans d'implantation, BOM xlsx, panneau, renommage du 003, easter eggs (proposés seulement).

## Décisions à reconsidérer (§ 6) — résumé
6.1 (003) **MAJEUR** : la boucle d'urgence reste fermée sans pilotage (bus perdu, reset, carte hors tension). 6.5 (004) **MAJEUR** : une erreur de suivi met le CL86T en défaut, arbre libre ; la prise d'origine en butée perd l'asservissement. 6.2 (002) NON VÉRIFIÉ : manuel du BAC-0501 introuvable. 6.3 (001) : ≈ 233 mA réels contre F2 1,6 A. 6.4 (001) : un câble plat serti pareil des deux côtés permute A et B. 6.6 (003) : G6S-2F ≈ 1,25 A sous 48 V. 6.7 (003) : INT2 est une entrée ST, l'anti-rebond suffit. Détail : `PLAN_CORRECTIONS.md` § 3.

## Réponses de Nathanaël (16.12.2026)
« Fais tout ce qui est le meilleur selon toi ; 9 oui, 10 oui, 11 séparées ; corrige tout. » Les décisions prises sont dans `PROMPT_REPRISE_CORRECTION.md` (section « Réponses »). Les corrections se feront dans une nouvelle conversation, avec le MCP chargé.

## Questions groupées pour Nathanaël (posées le 16.12, tranchées ci-dessus)
1. **001 — largeurs** : dérogation (0,30 / 0,50 / 1,00 mm ; ≤ 162 mA sur les pistes de 0,30) ou élargissement de 341 segments ? Recommandé : dérogation.
2. **Sérigraphie de bibliothèque à 0,12 mm** (1 486 traits sur les 4 cartes) : accepter, ou option JLC haute précision ?
3. **Vias à < 1,0 mm d'une pastille** (R06) : dérogation nommée pour ceux qui exigent un re-routage (001 : 2 ; 002 : OSC1, SPI1_SCK et 9 vias sous U3) ?
4. **Points de test** : 002, 16 points (11 requis + 5 optionnels) ou 11 ? 003 : 7 points ? 001 : TP7 sur +12V seul, ou aussi sur VBUS ?
5. **004** : date du texte `BACNAT - JJ.MM.AAAA` (version corrigée, ou 11.12.2026) ? D'accord pour déplacer R5 + JP2 dans la zone libre (164–169 ; 78–81) ? Piste B sous les RJ12 : 0,40 mm (dérogation de largeur) ou exception d'isolation à 0,25 ?
6. **003** : le coup-de-poing est-il dans la boucle J6→J7 (contourné en mode RC) ou en série après J7 ? Quelle tension et quel courant pour la boucle et les phares ? JP1 en 1-2 ou 2-3 sur le kart ? Corriger aussi les notes du schéma 003 (« F1 : 150 mA » est fausse) ? Nouveau nom `003_Contrôleur_Phares_Aileron_Urgence` confirmé ?
7. **002** : as-tu le vrai manuel du BAC-0501 ? D'accord pour un essai d'inversion roues levées ?
8. **004** : essai au banc d'ALM sur une erreur de suivi, et couple admissible du réducteur EG34-G5 ?
9. **Achats** : ch.farnell.com refuse l'accès automatisé : les 30 codes sont à vérifier à la main (D3 du 001 = 2763057). Quels composants sont « stock école » pour 002, 003 et 004 ? Le RJ12 Amphenol 54601 serait obsolète : à confirmer.
10. **Valeur du PIC** `PIC18F45K22-IP` (boîtier DIP) sur 002, 003 et 004 : corriger en `-I/PT` (TQFP) ?
11. **Easter eggs proposés** (ex. 001 : « PLEIN GAZ = 2,0 ms », drapeau à damier) : d'accord ?
12. **Commande JLC** : 4 commandes « Single PCB » (prix spécial pour 001, 002, 004) ou un panneau ? Câble du bus : section et longueur ?
13. Avant la session de corrections : **fermer KiCad** (PCB 001 ré-enregistré à 13:47 ; 005 ouvert) et confirmer que les fichiers actuels sont la référence.
