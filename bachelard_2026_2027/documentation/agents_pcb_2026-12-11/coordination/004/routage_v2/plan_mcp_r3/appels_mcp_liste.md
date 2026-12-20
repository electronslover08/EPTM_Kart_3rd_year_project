# Carte 004 : appels MCP du routage v2, revision 3 (genere par 004_rv4_plan_mcp.py)

PCB : `N:\A_EPTM\Professionel\EPTM_Troisieme_annee\Inf-Z_PROJET\Conceptions électroniques\004_Contrôleur_Direction\Projet KICAD 10.0\004_Contrôleur_Direction\004_Contrôleur_Direction.kicad_pcb`

## L1 : GND : D7, D5 (via aligne, D8), C4 (R01-R03) (10 appels + 2 conditionnels)

1. `delete_trace` {"traceUuid": "70b990d3-3c62-4edf-b296-d9248346a908"} : objet 70b990d3-3c62-4edf-b296-d9248346a908 retire
2. `delete_trace` {"traceUuid": "d92943d4-3b7e-492b-a85c-90e71a727eae"} : objet d92943d4-3b7e-492b-a85c-90e71a727eae retire
3. `add_via` {"net": "GND", "position": {"x": 145.0, "y": 71.0, "unit": "mm"}, "viaType": "through"} : via GND en (145.0 ; 71.0) ; NOTER son uuid et sa taille
4. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
5. `route_trace` {"start": {"x": 142.988, "y": 71.0, "unit": "mm"}, "end": {"x": 145.0, "y": 71.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"} : segment GND F.Cu 0.508 ; NOTER le nouvel uuid
6. `delete_trace` {"traceUuid": "a1a3c2f8-4378-4043-b8bb-2cfbf032e602"} : objet a1a3c2f8-4378-4043-b8bb-2cfbf032e602 retire
7. `delete_trace` {"traceUuid": "bcf87501-349c-4db4-a2cc-e9c6f54958ce"} : objet bcf87501-349c-4db4-a2cc-e9c6f54958ce retire
8. `add_via` {"net": "GND", "position": {"x": 144.75, "y": 75.75, "unit": "mm"}, "viaType": "through"} : via GND en (144.75 ; 75.75) ; NOTER son uuid et sa taille
9. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
10. `route_trace` {"start": {"x": 142.988, "y": 75.75, "unit": "mm"}, "end": {"x": 144.75, "y": 75.75, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"} : segment GND F.Cu 0.508 ; NOTER le nouvel uuid
11. `delete_trace` {"traceUuid": "2e6715b7-1499-4a04-9ef2-9511ec4139c6"} : objet 2e6715b7-1499-4a04-9ef2-9511ec4139c6 retire
12. `route_trace` {"start": {"x": 127.3, "y": 69.25, "unit": "mm"}, "end": {"x": 129.0, "y": 69.25, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"} : segment GND F.Cu 0.508 ; NOTER le nouvel uuid

## L2 : GND : C1, C3/U3.29, doublon, U2.5 (R04-R07) (11 appels + 1 conditionnels)

1. `delete_trace` {"traceUuid": "8ab14d7b-7df3-41ea-94ca-6df7fab73c91"} : objet 8ab14d7b-7df3-41ea-94ca-6df7fab73c91 retire
2. `delete_trace` {"traceUuid": "0e889f97-f56f-4d5b-be64-be15fbc2c638"} : objet 0e889f97-f56f-4d5b-be64-be15fbc2c638 retire
3. `add_via` {"net": "GND", "position": {"x": 132.45, "y": 86.15, "unit": "mm"}, "viaType": "through"} : via GND en (132.45 ; 86.15) ; NOTER son uuid et sa taille
4. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
5. `route_trace` {"start": {"x": 130.3, "y": 88.3, "unit": "mm"}, "end": {"x": 132.45, "y": 86.15, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"} : segment GND F.Cu 0.508 ; NOTER le nouvel uuid
6. `delete_trace` {"traceUuid": "b1f463cc-af27-49d9-8db1-1df71a1b95e6"} : objet b1f463cc-af27-49d9-8db1-1df71a1b95e6 retire
7. `delete_trace` {"traceUuid": "22689ed7-99ed-4332-88ed-e15719b565b7"} : objet 22689ed7-99ed-4332-88ed-e15719b565b7 retire
8. `route_trace` {"start": {"x": 125.8, "y": 84.9, "unit": "mm"}, "end": {"x": 125.8, "y": 87.8, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"} : segment GND F.Cu 0.508 ; NOTER le nouvel uuid
9. `route_trace` {"start": {"x": 125.8, "y": 87.8, "unit": "mm"}, "end": {"x": 126.3, "y": 88.3, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"} : segment GND F.Cu 0.508 ; NOTER le nouvel uuid
10. `delete_trace` {"traceUuid": "ad125e02-1039-45ad-997c-460081ba9e80"} : objet ad125e02-1039-45ad-997c-460081ba9e80 retire
11. `delete_trace` {"traceUuid": "52e66c3c-3437-4961-b9d6-f79934203a97"} : objet 52e66c3c-3437-4961-b9d6-f79934203a97 retire
12. `route_trace` {"start": {"x": 152.724, "y": 81.35, "unit": "mm"}, "end": {"x": 150.8, "y": 81.35, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "GND"} : segment GND F.Cu 0.508 ; NOTER le nouvel uuid

## L3 : net B J9.4 -> U2.7 (R18) : AVANT le net A (la nouvelle piste A passe la ou etait le crochet du net B) (15 appels + 1 conditionnels)

1. `delete_trace` {"traceUuid": "55278bab-1ce6-4ebd-86ec-9c3a421de561"} : objet 55278bab-1ce6-4ebd-86ec-9c3a421de561 retire
2. `delete_trace` {"traceUuid": "1afcb9f1-df77-438b-943f-c1b8c6f457b1"} : objet 1afcb9f1-df77-438b-943f-c1b8c6f457b1 retire
3. `delete_trace` {"traceUuid": "edd1ba91-27cc-49b3-af09-e1975f479f27"} : objet edd1ba91-27cc-49b3-af09-e1975f479f27 retire
4. `delete_trace` {"traceUuid": "dba6f9be-b204-455e-9e94-c7d6f1d807bd"} : objet dba6f9be-b204-455e-9e94-c7d6f1d807bd retire
5. `delete_trace` {"traceUuid": "80e48681-cb6e-4441-bbef-531fb51d42fa"} : objet 80e48681-cb6e-4441-bbef-531fb51d42fa retire
6. `delete_trace` {"traceUuid": "1c413f5b-931a-4c2c-8f81-cec7af160f7b"} : objet 1c413f5b-931a-4c2c-8f81-cec7af160f7b retire
7. `delete_trace` {"traceUuid": "da7639d2-8246-434e-a4cb-76ecb7b06f89"} : objet da7639d2-8246-434e-a4cb-76ecb7b06f89 retire
8. `delete_trace` {"traceUuid": "f88f3fc1-2746-446f-816a-25abb5090529"} : objet f88f3fc1-2746-446f-816a-25abb5090529 retire
9. `delete_trace` {"traceUuid": "a3180b54-3e30-4268-bf6d-e74a26741d0b"} : objet a3180b54-3e30-4268-bf6d-e74a26741d0b retire
10. `add_via` {"net": "B", "position": {"x": 154.0, "y": 78.865, "unit": "mm"}, "viaType": "through"} : via B en (154.0 ; 78.865) ; NOTER son uuid et sa taille
11. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
12. `route_trace` {"start": {"x": 152.19, "y": 70.23, "unit": "mm"}, "end": {"x": 151.555, "y": 70.23, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "B"} : segment B B.Cu 0.508 ; NOTER le nouvel uuid
13. `route_trace` {"start": {"x": 151.555, "y": 70.23, "unit": "mm"}, "end": {"x": 149.6, "y": 72.185, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "B"} : segment B B.Cu 0.508 ; NOTER le nouvel uuid
14. `route_trace` {"start": {"x": 149.6, "y": 72.185, "unit": "mm"}, "end": {"x": 149.6, "y": 74.465, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "B"} : segment B B.Cu 0.508 ; NOTER le nouvel uuid
15. `route_trace` {"start": {"x": 149.6, "y": 74.465, "unit": "mm"}, "end": {"x": 154.0, "y": 78.865, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "B"} : segment B B.Cu 0.508 ; NOTER le nouvel uuid
16. `route_trace` {"start": {"x": 154.0, "y": 78.865, "unit": "mm"}, "end": {"x": 152.724, "y": 78.865, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "B"} : segment B F.Cu 0.508 ; NOTER le nouvel uuid

## L4 : net A J9.3 -> U2.6 (R08) + pont provisoire vers 21fbd05e (20 appels + 1 conditionnels)

1. `delete_trace` {"traceUuid": "6e0ba236-b3cd-46aa-9991-d1da981ef288"} : objet 6e0ba236-b3cd-46aa-9991-d1da981ef288 retire
2. `delete_trace` {"traceUuid": "72e3d98e-204b-44bb-8304-3c78694823bc"} : objet 72e3d98e-204b-44bb-8304-3c78694823bc retire
3. `delete_trace` {"traceUuid": "1a768093-5719-4081-b379-5b00885988b8"} : objet 1a768093-5719-4081-b379-5b00885988b8 retire
4. `delete_trace` {"traceUuid": "f0b7ed2b-49b4-4d1c-bc04-111d303e9456"} : objet f0b7ed2b-49b4-4d1c-bc04-111d303e9456 retire
5. `delete_trace` {"traceUuid": "4b1dc099-acba-4720-8fa6-6dc47368ee72"} : objet 4b1dc099-acba-4720-8fa6-6dc47368ee72 retire
6. `delete_trace` {"traceUuid": "754b5bb0-9f1c-4dfc-af62-7caf87fa651d"} : objet 754b5bb0-9f1c-4dfc-af62-7caf87fa651d retire
7. `delete_trace` {"traceUuid": "bb8fd1bb-4ed4-455f-8629-6ee374d9b706"} : objet bb8fd1bb-4ed4-455f-8629-6ee374d9b706 retire
8. `delete_trace` {"traceUuid": "81aab69e-356e-4233-8a25-060a45b9d350"} : objet 81aab69e-356e-4233-8a25-060a45b9d350 retire
9. `delete_trace` {"traceUuid": "0f41a167-affb-4047-9664-17df57235832"} : objet 0f41a167-affb-4047-9664-17df57235832 retire
10. `delete_trace` {"traceUuid": "5a55ca9a-1156-4d8b-93e1-44cedda0091f"} : objet 5a55ca9a-1156-4d8b-93e1-44cedda0091f retire
11. `delete_trace` {"traceUuid": "1dd46d4c-f48f-4f74-9f07-35b4a4ac58bb"} : objet 1dd46d4c-f48f-4f74-9f07-35b4a4ac58bb retire
12. `delete_trace` {"traceUuid": "03f4b79a-20ca-40d3-b68b-2242bd0bec15"} : objet 03f4b79a-20ca-40d3-b68b-2242bd0bec15 retire
13. `add_via` {"net": "A", "position": {"x": 154.7, "y": 77.6, "unit": "mm"}, "viaType": "through"} : via A en (154.7 ; 77.6) ; NOTER son uuid et sa taille
14. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
15. `route_trace` {"start": {"x": 153.46, "y": 72.77, "unit": "mm"}, "end": {"x": 153.46, "y": 76.36, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "A"} : segment A B.Cu 0.508 ; NOTER le nouvel uuid
16. `route_trace` {"start": {"x": 153.46, "y": 76.36, "unit": "mm"}, "end": {"x": 154.7, "y": 77.6, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "A"} : segment A B.Cu 0.508 ; NOTER le nouvel uuid
17. `route_trace` {"start": {"x": 154.7, "y": 77.6, "unit": "mm"}, "end": {"x": 155.1, "y": 78.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"} : segment A F.Cu 0.508 ; NOTER le nouvel uuid
18. `route_trace` {"start": {"x": 155.1, "y": 78.0, "unit": "mm"}, "end": {"x": 155.1, "y": 79.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"} : segment A F.Cu 0.508 ; NOTER le nouvel uuid
19. `route_trace` {"start": {"x": 155.1, "y": 79.2, "unit": "mm"}, "end": {"x": 154.165, "y": 80.135, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"} : segment A F.Cu 0.508 ; NOTER le nouvel uuid
20. `route_trace` {"start": {"x": 154.165, "y": 80.135, "unit": "mm"}, "end": {"x": 152.724, "y": 80.135, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"} : segment A F.Cu 0.508 ; NOTER le nouvel uuid
21. `route_trace` {"start": {"x": 155.1, "y": 79.2, "unit": "mm"}, "end": {"x": 156.8, "y": 79.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"} : segment A F.Cu 0.508 ; NOTER le nouvel uuid

## L5 : net A : traversee de BUS_12V, via d28986a0 (R09) ; J11.3 -> TP4 (R17, D1) ; retrait du pont et de e6af9468 (12 appels + 1 conditionnels)

1. `delete_trace` {"traceUuid": "<uuid du pont rendu par route_trace en L4>"} : objet <uuid du pont rendu par route_trace en L4> retire
2. `delete_trace` {"traceUuid": "e6af9468-d1c1-488e-831f-91ff11417f90"} : objet e6af9468-d1c1-488e-831f-91ff11417f90 retire
3. `delete_trace` {"traceUuid": "d28986a0-30bb-4c4a-8071-576a573242a7"} : objet d28986a0-30bb-4c4a-8071-576a573242a7 retire
4. `delete_trace` {"traceUuid": "21fbd05e-b5ff-49ad-ae2d-a15334ec22fc"} : objet 21fbd05e-b5ff-49ad-ae2d-a15334ec22fc retire
5. `delete_trace` {"traceUuid": "4353f672-681f-4549-a223-e95e48b81f05"} : objet 4353f672-681f-4549-a223-e95e48b81f05 retire
6. `add_via` {"net": "A", "position": {"x": 158.6, "y": 79.2, "unit": "mm"}, "viaType": "through"} : via A en (158.6 ; 79.2) ; NOTER son uuid et sa taille
7. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
8. `route_trace` {"start": {"x": 155.1, "y": 79.2, "unit": "mm"}, "end": {"x": 158.6, "y": 79.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "A"} : segment A F.Cu 0.508 ; NOTER le nouvel uuid
9. `route_trace` {"start": {"x": 158.6, "y": 79.2, "unit": "mm"}, "end": {"x": 163.2, "y": 79.2, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "A"} : segment A B.Cu 0.508 ; NOTER le nouvel uuid
10. `delete_trace` {"traceUuid": "1e66ee78-5756-4753-8e81-2b6c4908f2a1"} : objet 1e66ee78-5756-4753-8e81-2b6c4908f2a1 retire
11. `delete_trace` {"traceUuid": "0c608a91-2739-4692-9b96-06f34af56865"} : objet 0c608a91-2739-4692-9b96-06f34af56865 retire
12. `route_trace` {"start": {"x": 170.06, "y": 72.77, "unit": "mm"}, "end": {"x": 170.06, "y": 78.96, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "A"} : segment A B.Cu 0.508 ; NOTER le nouvel uuid
13. `route_trace` {"start": {"x": 170.06, "y": 78.96, "unit": "mm"}, "end": {"x": 171.3, "y": 80.2, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "A"} : segment A B.Cu 0.508 ; NOTER le nouvel uuid

## L6 : DIR : via 5ef256bc -> R8.1, U2.2/U2.3 (R11-R12) (10 appels + 0 conditionnels)

1. `delete_trace` {"traceUuid": "1c86cdac-3e13-406f-b1bf-90c055485410"} : objet 1c86cdac-3e13-406f-b1bf-90c055485410 retire
2. `delete_trace` {"traceUuid": "31a02c65-f47c-47ab-b826-f1fdbfd3746a"} : objet 31a02c65-f47c-47ab-b826-f1fdbfd3746a retire
3. `delete_trace` {"traceUuid": "48af6416-143b-4bca-8339-abd9bff9a4c8"} : objet 48af6416-143b-4bca-8339-abd9bff9a4c8 retire
4. `delete_trace` {"traceUuid": "6a9eddfd-9a8a-4267-b571-fdbe3e9bacd7"} : objet 6a9eddfd-9a8a-4267-b571-fdbe3e9bacd7 retire
5. `route_trace` {"start": {"x": 148.7, "y": 82.3, "unit": "mm"}, "end": {"x": 153.0, "y": 82.3, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "DIR"} : segment DIR B.Cu 0.508 ; NOTER le nouvel uuid
6. `route_trace` {"start": {"x": 153.0, "y": 82.3, "unit": "mm"}, "end": {"x": 154.7, "y": 84.0, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "DIR"} : segment DIR B.Cu 0.508 ; NOTER le nouvel uuid
7. `route_trace` {"start": {"x": 154.7, "y": 84.0, "unit": "mm"}, "end": {"x": 162.2, "y": 84.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DIR"} : segment DIR F.Cu 0.508 ; NOTER le nouvel uuid
8. `route_trace` {"start": {"x": 162.2, "y": 84.0, "unit": "mm"}, "end": {"x": 163.0, "y": 83.2, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DIR"} : segment DIR F.Cu 0.508 ; NOTER le nouvel uuid
9. `route_trace` {"start": {"x": 163.0, "y": 83.2, "unit": "mm"}, "end": {"x": 163.0, "y": 82.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "DIR"} : segment DIR F.Cu 0.508 ; NOTER le nouvel uuid
10. `delete_trace` {"traceUuid": "20c39e05-6e2e-4005-a683-ddefb5a7d097"} : objet 20c39e05-6e2e-4005-a683-ddefb5a7d097 retire

## L7 : TX1 (R13) + TP3 (R16) (12 appels + 1 conditionnels)

1. `delete_trace` {"traceUuid": "f89f6c28-ded0-4092-a940-7f90bc8e5db3"} : objet f89f6c28-ded0-4092-a940-7f90bc8e5db3 retire
2. `delete_trace` {"traceUuid": "c28e19ba-a3fd-4dfa-999a-4914217fc11b"} : objet c28e19ba-a3fd-4dfa-999a-4914217fc11b retire
3. `delete_trace` {"traceUuid": "8f472e48-b290-4dab-96fa-856f3e30425f"} : objet 8f472e48-b290-4dab-96fa-856f3e30425f retire
4. `delete_trace` {"traceUuid": "b3eb0195-95d3-444f-8df0-a9c5050f09b5"} : objet b3eb0195-95d3-444f-8df0-a9c5050f09b5 retire
5. `add_via` {"net": "TX1", "position": {"x": 134.65, "y": 82.05, "unit": "mm"}, "viaType": "through"} : via TX1 en (134.65 ; 82.05) ; NOTER son uuid et sa taille
6. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
7. `route_trace` {"start": {"x": 133.2, "y": 80.6, "unit": "mm"}, "end": {"x": 134.65, "y": 82.05, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "TX1"} : segment TX1 B.Cu 0.508 ; NOTER le nouvel uuid
8. `route_trace` {"start": {"x": 134.65, "y": 82.05, "unit": "mm"}, "end": {"x": 145.4, "y": 82.05, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "TX1"} : segment TX1 F.Cu 0.508 ; NOTER le nouvel uuid
9. `route_trace` {"start": {"x": 145.4, "y": 82.05, "unit": "mm"}, "end": {"x": 146.045, "y": 81.405, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "TX1"} : segment TX1 F.Cu 0.508 ; NOTER le nouvel uuid
10. `route_trace` {"start": {"x": 146.045, "y": 81.405, "unit": "mm"}, "end": {"x": 147.276, "y": 81.405, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "TX1"} : segment TX1 F.Cu 0.508 ; NOTER le nouvel uuid
11. `delete_trace` {"traceUuid": "26616581-037e-4f9d-8b64-30cdab35dcd1"} : objet 26616581-037e-4f9d-8b64-30cdab35dcd1 retire
12. `move_component` {"reference": "TP3", "position": {"x": 172.35, "y": 102.0, "unit": "mm"}} : TP3 en (172.35 ; 102.0), rotation inchangee (0)
13. `route_trace` {"start": {"x": 172.35, "y": 98.0, "unit": "mm"}, "end": {"x": 172.35, "y": 102.0, "unit": "mm"}, "layer": "F.Cu", "width": 1.27, "net": "BUS_12V_F"} : segment BUS_12V_F F.Cu 1.270 ; NOTER le nouvel uuid

## L8 : PEND+ et LED_PEND pres de U3 (R14-R15) (14 appels + 2 conditionnels)

1. `delete_trace` {"traceUuid": "ce3de840-5dd7-4607-8dd2-f61c3f08dd42"} : objet ce3de840-5dd7-4607-8dd2-f61c3f08dd42 retire
2. `delete_trace` {"traceUuid": "bce26cf3-9bec-4214-9257-c3ad791eb03c"} : objet bce26cf3-9bec-4214-9257-c3ad791eb03c retire
3. `delete_trace` {"traceUuid": "2cbf9cc6-fa07-497f-b56d-138c546755cb"} : objet 2cbf9cc6-fa07-497f-b56d-138c546755cb retire
4. `delete_trace` {"traceUuid": "86ab3eae-8ed0-48dc-acc0-d27b0aa2aaf2"} : objet 86ab3eae-8ed0-48dc-acc0-d27b0aa2aaf2 retire
5. `add_via` {"net": "PEND +", "position": {"x": 123.05, "y": 75.25, "unit": "mm"}, "viaType": "through"} : via PEND + en (123.05 ; 75.25) ; NOTER son uuid et sa taille
6. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
7. `route_trace` {"start": {"x": 123.05, "y": 75.25, "unit": "mm"}, "end": {"x": 122.6, "y": 74.8, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "PEND +"} : segment PEND + F.Cu 0.508 ; NOTER le nouvel uuid
8. `route_trace` {"start": {"x": 145.2, "y": 72.5, "unit": "mm"}, "end": {"x": 125.8, "y": 72.5, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "PEND +"} : segment PEND + B.Cu 0.508 ; NOTER le nouvel uuid
9. `route_trace` {"start": {"x": 125.8, "y": 72.5, "unit": "mm"}, "end": {"x": 123.05, "y": 75.25, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "PEND +"} : segment PEND + B.Cu 0.508 ; NOTER le nouvel uuid
10. `delete_trace` {"traceUuid": "3ad0e870-7a41-4f86-bdd5-179fdd8b5da9"} : objet 3ad0e870-7a41-4f86-bdd5-179fdd8b5da9 retire
11. `delete_trace` {"traceUuid": "e53c195d-e4a6-495b-9f24-b9b8af7e0410"} : objet e53c195d-e4a6-495b-9f24-b9b8af7e0410 retire
12. `delete_trace` {"traceUuid": "af21d042-ede1-4635-a38c-506c116d63c5"} : objet af21d042-ede1-4635-a38c-506c116d63c5 retire
13. `add_via` {"net": "LED_PEND", "position": {"x": 125.45, "y": 75.75, "unit": "mm"}, "viaType": "through"} : via LED_PEND en (125.45 ; 75.75) ; NOTER son uuid et sa taille
14. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
15. `route_trace` {"start": {"x": 126.6, "y": 74.6, "unit": "mm"}, "end": {"x": 125.45, "y": 75.75, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "LED_PEND"} : segment LED_PEND F.Cu 0.508 ; NOTER le nouvel uuid
16. `route_trace` {"start": {"x": 125.45, "y": 75.75, "unit": "mm"}, "end": {"x": 125.0, "y": 76.2, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "LED_PEND"} : segment LED_PEND B.Cu 0.508 ; NOTER le nouvel uuid

## L9 : quartz OSC1 Y1.1 -> C1.1 (R20) (12 appels + 2 conditionnels)

1. `delete_trace` {"traceUuid": "d3d03fa0-78d9-4ee6-961c-51a8fc3218f6"} : objet d3d03fa0-78d9-4ee6-961c-51a8fc3218f6 retire
2. `delete_trace` {"traceUuid": "67540de8-6c84-45fd-a695-e04e90923f64"} : objet 67540de8-6c84-45fd-a695-e04e90923f64 retire
3. `delete_trace` {"traceUuid": "04ea4113-b88f-4a3e-8cdb-e9ab3bed4e3b"} : objet 04ea4113-b88f-4a3e-8cdb-e9ab3bed4e3b retire
4. `delete_trace` {"traceUuid": "6c86ad7a-501c-43a7-bd34-f727f9e2620b"} : objet 6c86ad7a-501c-43a7-bd34-f727f9e2620b retire
5. `delete_trace` {"traceUuid": "73606333-e7bd-43df-b5a5-9a1268c663d0"} : objet 73606333-e7bd-43df-b5a5-9a1268c663d0 retire
6. `delete_trace` {"traceUuid": "4caf84c6-8e68-442d-9e42-3eed4ba85b22"} : objet 4caf84c6-8e68-442d-9e42-3eed4ba85b22 retire
7. `delete_trace` {"traceUuid": "5953d9e9-271d-4ea8-a18c-1cb232c5b307"} : objet 5953d9e9-271d-4ea8-a18c-1cb232c5b307 retire
8. `add_via` {"net": "OSC1", "position": {"x": 128.263, "y": 94.0, "unit": "mm"}, "viaType": "through"} : via OSC1 en (128.263 ; 94.0) ; NOTER son uuid et sa taille
9. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
10. `add_via` {"net": "OSC1", "position": {"x": 128.263, "y": 87.0, "unit": "mm"}, "viaType": "through"} : via OSC1 en (128.263 ; 87.0) ; NOTER son uuid et sa taille
11. `modify_trace` {"traceUuid": "<uuid rendu par add_via precedent>", "width": 0.7} : via 0,7/0,3 (**seulement si add_via a rendu une taille 0,6**)
12. `route_trace` {"start": {"x": 128.263, "y": 92.5, "unit": "mm"}, "end": {"x": 128.263, "y": 94.0, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "OSC1"} : segment OSC1 F.Cu 0.508 ; NOTER le nouvel uuid
13. `route_trace` {"start": {"x": 128.263, "y": 94.0, "unit": "mm"}, "end": {"x": 128.263, "y": 87.0, "unit": "mm"}, "layer": "B.Cu", "width": 0.508, "net": "OSC1"} : segment OSC1 B.Cu 0.508 ; NOTER le nouvel uuid
14. `route_trace` {"start": {"x": 128.263, "y": 87.0, "unit": "mm"}, "end": {"x": 128.263, "y": 88.3, "unit": "mm"}, "layer": "F.Cu", "width": 0.508, "net": "OSC1"} : segment OSC1 F.Cu 0.508 ; NOTER le nouvel uuid

## L10 : serigraphie : M01-M03, titres T01-T06/T09, etiquette B de TP5 (M08 MCP + M09 a la main), peigne C01-C05 (import_svg_logo + reload_board) (13 appels + 0 conditionnels)

1. `update_graphic` {"uuid": "c35bd8ec-4646-44cf-9bea-a67199180bfd", "position": {"x": 108.0, "y": 89.05}, "unit": "mm"} : texte deplace ; contenu, couche, taille et miroir inchanges
2. `update_graphic` {"uuid": "e434a957-5e29-43bf-b8c9-2539c5475abb", "position": {"x": 174.8, "y": 106.5}, "unit": "mm"} : texte deplace ; contenu, couche, taille et miroir inchanges
3. `update_graphic` {"uuid": "c85b35d0-b7bc-4a04-aaef-5b823e5e5e6f", "position": {"x": 174.8, "y": 106.5}, "unit": "mm"} : texte deplace ; contenu, couche, taille et miroir inchanges
4. `add_board_text` {"text": "DRIVER CL86T", "position": {"x": 183.6, "y": 67.6, "unit": "mm"}, "layer": "F.SilkS", "size": 1.2, "thickness": 0.2, "rotation": 0} : texte F.SilkS 1.2 / 0.2 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
5. `add_board_text` {"text": "RETOURS", "position": {"x": 183.15, "y": 70.2, "unit": "mm"}, "layer": "F.SilkS", "size": 1.2, "thickness": 0.2, "rotation": 0} : texte F.SilkS 1.2 / 0.2 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
6. `add_board_text` {"text": "COMMANDE", "position": {"x": 183.7, "y": 81.9, "unit": "mm"}, "layer": "F.SilkS", "size": 1.1, "thickness": 0.2, "rotation": 0} : texte F.SilkS 1.1 / 0.2 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
7. `add_board_text` {"text": "SORTIE 5V", "position": {"x": 183.65, "y": 93.2, "unit": "mm"}, "layer": "F.SilkS", "size": 1.2, "thickness": 0.2, "rotation": 0} : texte F.SilkS 1.2 / 0.2 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
8. `add_board_text` {"text": "ENTREE 5V EXT", "position": {"x": 112.0, "y": 91.35, "unit": "mm"}, "layer": "F.SilkS", "size": 1.2, "thickness": 0.2, "rotation": 0} : texte F.SilkS 1.2 / 0.2 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
9. `add_board_text` {"text": "DU WEIDMULLER KART", "position": {"x": 112.0, "y": 93.05, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15, "rotation": 0} : texte F.SilkS 1.0 / 0.15 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
10. `add_board_text` {"text": "PIN1=GND  PIN8=+5V", "position": {"x": 112.0, "y": 94.65, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15, "rotation": 0} : texte F.SilkS 1.0 / 0.15 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
11. `move_footprint_text` {"reference": "TP5", "field": "${VALUE}", "x": 169.7, "y": 77.6, "unit": "mm"} : reponse text.position (169.7 ; 77.6) ; NOTER text.layer : F.Cu attendu (1re etiquette ${VALUE} du fichier, uuid c68aa13a-0566-4fbc-8f84-989a346ec487, HYPOTHESE ordre en memoire = ordre du fichier) ; diff_pcb : 1 fp_text deplace
12. `A_LA_MAIN` {"reference": "TP5", "etiquette": "${VALUE}", "uuid_si_F.Cu_deplacee": "f995b331-3684-46a8-9656-041c6f6829ec", "x": 169.7, "y": 77.6} : KiCad (GUI, apres close_project) : l'AUTRE etiquette ${VALUE} de TP5 (celle que move_footprint_text n'a pas deplacee : F.SilkS f995b331-3684-46a8-9656-041c6f6829ec si la reponse disait F.Cu, sinon l'etiquette F.Cu) en (169.7 ; 77.6) ; le MCP ne peut pas l'atteindre (component.py _find_footprint_text rend toujours la premiere)
13. `import_svg_logo` {"pcbPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\Conceptions électroniques\\004_Contrôleur_Direction\\Projet KICAD 10.0\\004_Contrôleur_Direction\\004_Contrôleur_Direction.kicad_pcb", "svgPath": "N:\\A_EPTM\\Professionel\\EPTM_Troisieme_annee\\Inf-Z_PROJET\\_agents_pcb_2026-12-11\\coordination\\004\\routage_v2\\plan_mcp_r3\\cadre_borniers.svg", "x": 178.65, "y": 68.95, "width": 9.5, "layer": "F.SilkS", "filled": true, "strokeWidth": 0.15} : 5 gr_poly F.SilkS pleins, contour 0,15 ; coins attendus dans plan_operations.json (cadre) a 0,01 mm pres ; sinon delete_graphic des 5 polygones et signaler
14. `reload_board` {} : IMMEDIATEMENT apres import_svg_logo (piege : fichier reecrit, LF) ; puis diff_pcb : +5 gr_poly et rien d'autre

## L11 : CONDITIONNEL (reponse de Nathanael) : roles des bornes de J2 (M04-M07, T07, T10, T08) (7 appels + 0 conditionnels)

1. `update_graphic` {"uuid": "a3643244-f98e-4d34-ba54-3cc2159dad13", "position": {"x": 183.15, "y": 95.3}, "unit": "mm"} : texte deplace ; contenu, couche, taille et miroir inchanges
2. `update_graphic` {"uuid": "b320d5e8-2fd8-4aa3-98c3-f36851f23589", "position": {"x": 183.15, "y": 95.3}, "unit": "mm"} : texte deplace ; contenu, couche, taille et miroir inchanges
3. `update_graphic` {"uuid": "b35dfc31-ff72-43d3-a75e-6b6b16ea689b", "position": {"x": 183.15, "y": 100.9}, "unit": "mm"} : texte deplace ; contenu, couche, taille et miroir inchanges
4. `update_graphic` {"uuid": "e22da2b6-4279-480e-b53b-d3cab2b869e1", "position": {"x": 183.15, "y": 100.9}, "unit": "mm"} : texte deplace ; contenu, couche, taille et miroir inchanges
5. `add_board_text` {"text": "ALM-", "position": {"x": 183.15, "y": 97.275, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15, "rotation": 0} : texte F.SilkS 1.0 / 0.15 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
6. `add_board_text` {"text": "PEND-", "position": {"x": 183.15, "y": 98.925, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15, "rotation": 0} : texte F.SilkS 1.0 / 0.15 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen
7. `add_board_text` {"text": "PUL+ DIR+", "position": {"x": 183.45, "y": 102.875, "unit": "mm"}, "layer": "F.SilkS", "size": 1.0, "thickness": 0.15, "rotation": 0} : texte F.SilkS 1.0 / 0.15 centre ; NOTER l'uuid ; si la couche rendue n'est pas F.SilkS : F.Silkscreen

