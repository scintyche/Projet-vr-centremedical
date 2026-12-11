# Mesures VR‑06

Chaque membre relève les résultats de sa machine et précise date et heure, modèle de PC, CPU, GPU, dorsal, résolution, configuration et commande. Garder le CSV brut et compléter la ligne du membre qui a effectué l’essai. Les nombres ci-dessous proviennent du contrôle technique local effectué par Codex.

## S1. Cadence de la pièce vide

Depuis la racine des sources construites en Debug, lancer `Build/Bin/Debug-Windows/CabinetFictif/CabinetFictif.exe --mesures --dx11`. Le programme mesure en stéréo les 60 images qui suivent 24 images d’échauffement, puis écrit `MESURES.csv`. Le chronomètre couvre le rendu et l’attente de la soumission GPU, sans synchronisation verticale. Relever sur une scène immobile, dans la fenêtre par défaut de 1 120 × 680.

| Membre | Date et machine | Moyenne, min, max (ms) | Lien vers le CSV brut |
| --- | --- | --- | --- |
| Anthony | À relever | | |
| Scintyche Joyce | À relever | | |
| Christian | À relever | | |

Contrôle local du 11 décembre 2026 sur le PC de travail, Windows x86‑64, Core i7‑8750H, GeForce GTX 1060, Jenga 2.12.0, Clang 18.1.8, DirectX 11, selon le protocole ci-dessus. Moyenne 6.0477 ms, minimum 3.4889 ms et maximum 13.8377 ms. [CSV brut](docs/mesures/reference-S1.csv)
