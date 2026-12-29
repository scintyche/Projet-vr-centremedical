# VR-06 · Mesures du cabinet

Jalon S6 · Les résultats historiques proviennent du prototype avec les kits séparés. Les sources distribuées pour la reprise ciblent R3D 1.1.0.

## Fiches des trois modules

| Responsable | Domaine | Fiche technique |
| --- | --- | --- |
| PEE STEVE ANTHONY | Affichage, interaction et intégration | [Mesures d’Anthony](docs/mesures/Anthony/MESURES.md) |
| TENKOU MAIBAPE SCINTYCHE JOYCE | Plan, échelle et mobilier | [Mesures de Scintyche](docs/mesures/Scintyche/MESURES.md) |
| AKAME AKAME CHRISTIAN | Visite, son et accompagnement | [Mesures de Christian](docs/mesures/Christian/MESURES.md) |

Codex a préparé ces fiches à partir du code et des contrôles disponibles. Le dossier fourni contient un seul poste de référence. Les essais personnels se rangent sous `docs/mesures/Nom/essais/`, dans le dossier du membre qui les réalise.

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

## Contrôles de la compilation R3D 1.1.0

Codex, le 28/12/2026 sur Strix GL504GM, Core i7-8750H, Windows x64. Le journal OpenGL identifie la GTX 1060. Les bancs utilisent DirectX 11 en sélection automatique, Debug, 1 120 × 680, pose fixe, 24 images de chauffe et 60 chronométrées par série. [Protocoles, heures et identifiants des binaires](docs/mesures/R3D.md).

| Configuration | Moyenne en ms | Min en ms | Max en ms |
| --- | ---: | ---: | ---: |
| S1 stéréo, pièce vide | 9,2301 | 4,7896 | 51,9787 |
| S4 mono, sans cache | 6,9910 | 4,6166 | 22,4304 |
| S4 mono, cache actif | 6,6206 | 4,0008 | 30,0269 |
| S4 stéréo, cache et prédiction actifs | 8,0981 | 4,1965 | 32,1850 |
| S4 stéréo, cache actif sans prédiction | 6,4381 | 3,3495 | 27,9811 |

Le cache en mono réduit la moyenne de 0,3704 ms sur cette passe. La stéréo avec prédiction ajoute 1,4775 ms par rapport au mono avec cache. La prédiction active en stéréo ajoute 1,6600 ms. Une seule série reste insuffisante pour conclure à un gain durable. Les deux contrôles S6, DirectX 11 et OpenGL, ont renvoyé le code 0, avec 244 appels de rendu en mono et 335 en stéréo.

[Données S1](docs/mesures/R3D-S1.csv) · [Données S4](docs/mesures/R3D-S4.csv)
