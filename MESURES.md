# VR-06 · Mesures du cabinet

Jalon S6 · Les résultats historiques proviennent du prototype avec les kits séparés. Les sources distribuées pour la reprise ciblent R3D 1.1.0.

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

## S4. Coût de la stéréo, de la prédiction et du cache

Relancer la même commande depuis le build S4. Quatre blocs suivent chacun 24 images d’échauffement et mesurent 60 images. Le contrôle a été exécuté le 11 décembre 2026 sur le même PC et avec les mêmes réglages que ci-dessus. Conserver chaque nouvelle série dans le dossier personnel, avec sa date, son matériel et son CSV.

| Mode | Prédiction | Cache | Moyenne (ms) | Minimum (ms) | Maximum (ms) |
| --- | --- | --- | ---: | ---: | ---: |
| mono | Active | Non | 6.1893 | 2.7322 | 10.7521 |
| mono | Active | Oui | 6.2182 | 3.2790 | 11.2899 |
| stereo | Active | Oui | 6.1959 | 3.5269 | 14.1197 |
| stereo | Inactive | Oui | 6.2268 | 3.5369 | 13.6002 |

Dans ce relevé, la différence avec le cache en mono vaut +0.029 ms. La différence stéréo moins mono avec le cache vaut -0.022 ms. La différence prédiction active moins inactive en stéréo vaut -0.031 ms. Le protocole mesure le temps de rendu d’une pose fixe. [CSV brut](docs/mesures/reference-S4.csv)

Cette série ne montre aucun gain pour le cache. Répéter les quatre conditions sur chaque poste avant de conclure à un effet reproductible.

## S6. Paquet final

Le 28/12/2026, le contrôle DirectX 11 de la version Windows a validé les clics du panneau, le redimensionnement, le chargement des sept WAV et le cycle de sauvegarde. Les relevés joints décrivent les binaires utilisés. Les trois modules sont analysés dans les fiches en haut de page.
