# Choix Opus / Fable par carte — 2026-12-16

Écrit par l'agent principal (session Claude Code, modèle réel **Opus 5.5**, et non Fable 5.2 comme prévu par la consigne v2 ; voir SYNTHESE.md).

## Contexte qui change la portée du choix (FAITS)

| Fait | Source |
|---|---|
| Aucun outil MCP KiCad n'est chargé dans cette session (ToolSearch « kicad » : aucun résultat). Le serveur est déclaré dans `C:\Users\Student\.claude\settings.json` (clé `mcpServers`, `KiCAD-MCP-Server-stable\dist\index.js`), mais il n'a pas été démarré. | ToolSearch du 16.12 10:15 ; lecture de settings.json |
| Conséquence imposée par la consigne (étape 0) : **aucune modification de schéma/PCB**, seulement audit (étape 2) et rapports. Les phases CORRECTION (étape 3), renommage (étape 4), Gerbers (étape 5) et panneau (5 bis) ne sont pas exécutées. | PROMPT v2, étape 0 |
| Les agents `verif-pcb-opus` et `verif-pcb-fable` n'existent pas (`RACINE\.claude\agents\` absent). Les agents d'audit sont lancés par le Workflow avec la consigne complète dans leur message, et le modèle choisi ici (`opus` ou `fable`). | Recherche Glob sur N:\A_EPTM et C:\Users\Student, 16.12 |

Le choix ci-dessous vaut donc pour l'**audit** et la **revue croisée** de cette session, et il est proposé tel quel pour la future phase CORRECTION (quand le MCP sera disponible).

## Mesures (16.12.2026, scripts `COORD\scripts\pcbcheck.py`, `netcompare.py`, DRC kicad-cli 10.0.8)

| Critère (chiffré) | 001 PWM | 002 MOTEUR | 003 Phares/Aileron | 004 Direction |
|---|---|---|---|---|
| Contour (mm) | 75 × 88 | 74 × 82 | 104,3 × 82 | 100 × 54 |
| Empreintes / cm² (hors board_only) | **1,045** | 0,824 | 0,772 | 0,852 |
| Faces avec composants | **F (28) + B (41)** | F (50) | F (66) | F (46) |
| Pastilles | 226 | 195 | 245 | 158 |
| Pistes < 0,381 mm (règle unifiée) | **341 seg., 877 mm, 32 nets (44 au pied du TQFP)** | 0 | **64 seg., 333 mm, 10 nets (11 au pied du TQFP)** | 0 |
| Vias dont le centre est à < 1,0 mm d'une pastille d'un autre net | 21 vias (min 0,758 mm) | **25 vias (min 0,627 mm)** | 14 vias (min 0,691 mm) | 0 (min 1,046 mm) |
| Vias à changer de diamètre | 0 | 0 | 4 vias 1,0/0,5 sur des signaux (à justifier ou passer en 0,7/0,3) | **45 vias 0,6/0,3 → 0,7/0,3** |
| Composants à ajouter (demandés le 11.12) | 2 points de test (+12 V, +48 V) | ≥ 9 points de test | 5 points de test | 5 points de test + JP2 |
| DRC KiCad 10 (toutes sévérités, zones re-remplies) | 6 erreurs (courtyards J2–J8) + 76 avert. (75 sérigraphie) | 0 | 4 avert. | 0 |
| ERC | 0 erreur, 1 avert. | 0 / 7 | 0 / 11 | **2 erreurs** / 2 |
| Tension max sur la carte | **48 V batterie** | 12 V bus | 12 V bus + charge LED « jusqu'à 48 V » (classe Charge_LED, 0,6 mm) | 12 V bus |
| Fonction de sécurité | non (puissance 48 V) | non | **oui : boucle d'arrêt d'urgence K6/K7** | non |
| Règles unifiées qui obligent à modifier la carte | largeurs (si appliquées au 001), via-pastille, points de test, sérigraphie, textes | via-pastille, points de test | largeurs, via-pastille, points de test, nom | vias, JP2, points de test, texte BACNAT, `.kicad_dru` absent |
| Incertitude (fiches à lire et trancher) | F2 vs 5 esclaves, contact RJ12, sertissage RJ12 (§ 6.3, 6.4) | Miromax BAC-0501, G6S-2F (§ 6.2) | état de repos K6/K7, G6S-2F, RB2/INT2 (§ 6.1, 6.6, 6.7) | CL86T ALM en butée (§ 6.5) |

## Décisions

Règle de la consigne : **Fable** si re-routage dans une zone dense ou fonction de sécurité (ou avis de l'advisor) ; **Opus** sinon.

| Carte | Modèle | Justification chiffrée (2 lignes) |
|---|---|---|
| 001 | **Fable** | Carte la plus dense (1,045 empreinte/cm², double face 28 + 41) et 341 segments (877 mm) sous 0,381 mm, dont 44 au pied du TQFP : l'application de la règle unifiée est un re-routage en zone dense. 48 V sur la carte. |
| 002 | **Opus** | Aucune piste sous 0,381 mm, 0 DRC ; travail = placer ≥ 9 points de test et déplacer 25 vias (densité 0,824/cm², une face). Pas de fonction de sécurité. |
| 003 | **Fable** | Fonction de sécurité (boucle d'urgence K6/K7, § 6.1) **et** 64 segments (333 mm) à élargir dont 11 au pied du TQFP. Deux critères de la règle remplis. |
| 004 | **Opus** | Modifications locales : 45 vias à agrandir (centres déjà ≥ 1,046 mm des pastilles), un JP2 à insérer, 5 points de test ; densité 0,852/cm², une face, pas de re-routage dense. |

Coût : 2 cartes sur 4 en Fable, chacune justifiée par un critère de la règle (pas « par prudence »).

## Avis de l'advisor

Voir la section « Avis advisor » ajoutée plus bas après consultation.

Avis rendu le 16.12 (agent Fable indépendant, lecture seule) : **choix maintenu** — Fable pour 001 et 003, Opus pour 002 et 004. Le 003 respecte la règle (fonction de sécurité). Pour le 001, aucun re-routage n'a lieu dans cette session : Fable y est retenu **sur recommandation de l'advisor** (48 V ; 75 % des segments hors règle ; 6 erreurs DRC + 76 avertissements ; densité 1,045/cm², soit +23 à +35 % ; analyses § 6.3 et 6.4). Les revues croisées sont alternées (Fable relit 002 et 004, Opus relit 001 et 003). Pour la future phase CORRECTION : re-décider le 001 après la réponse de Nathanaël sur la dérogation de largeurs (si accordée, Opus suffit).

Note : la session principale a démarré en Opus 5.5 ; Nathanaël l'a passée en Fable 5.2 (`/model fable`) pendant l'étape 1.
