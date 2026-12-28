# VR-06 · Mesures du cabinet

Jalon S3 · Les résultats historiques proviennent du prototype avec les kits séparés. Les sources distribuées pour la reprise ciblent R3D 1.1.0.

## Fiches des trois modules

| Responsable | Domaine | Fiche technique |
| --- | --- | --- |
| PEE STEVE ANTHONY | Affichage, interaction et intégration | [Mesures d’Anthony](docs/mesures/Anthony/MESURES.md) |
| TENKOU MAIBAPE SCINTYCHE JOYCE | Plan, échelle et mobilier | Fiche du module de Scintyche à intégrer |
| AKAME AKAME CHRISTIAN | Visite, son et accompagnement | Fiche du module de Christian à intégrer |

[Contrôles locaux du 28 décembre 2026](docs/mesures/controles-vr06.txt)

## S1. Cadence de la pièce vide

Depuis la racine des sources construites en Debug, lancer `Build/Bin/Debug-Windows/CabinetFictif/CabinetFictif.exe --mesures --dx11`. Le programme mesure en stéréo les 60 images qui suivent 24 images d’échauffement, puis écrit `MESURES.csv`. Le chronomètre couvre le rendu et l’attente de la soumission GPU, sans synchronisation verticale. Relever sur une scène immobile, dans la fenêtre par défaut de 1 120 × 680.

Contrôle local du 11 décembre 2026 sur le PC de travail, Windows x86‑64, Core i7‑8750H, GeForce GTX 1060, Jenga 2.12.0, Clang 18.1.8, DirectX 11, selon le protocole ci-dessus. Moyenne 6.0477 ms, minimum 3.4889 ms et maximum 13.8377 ms. [CSV brut](docs/mesures/reference-S1.csv)
