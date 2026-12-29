# VR-06 · PEE STEVE ANTHONY

**Affichage, interaction et intégration** · Synthèse technique jusqu’au jalon S6.

Fiche de module préparée avec Codex. Aucun relevé personnel identifié dans le dossier reçu. Les calculs, les paramètres du code et les essais de développement ci-dessous sont attribués à leur source.

Lecture des fichiers du projet le 28/12/2026. Les numéros S1 à S6 désignent les fonctions du jalon, indépendamment de la date des essais.

## Cadence de référence

Contrôle Codex du 11/12/2026 sur un seul poste Windows x86-64, Core i7-8750H, GeForce GTX 1060, kits séparés, Jenga 2.12.0 et Clang 18.1.8. DirectX 11, Debug, fenêtre de 1 120 × 680. Après 24 images de chauffe, 60 images sont chronométrées par condition, pose fixe, synchronisation verticale désactivée.

La scène vide en stéréo donne une moyenne de **6,0477 ms** par image, entre 3,4889 et 13,8377 ms. [CSV S1](../reference-S1.csv)

Les quatre conditions de S4 proviennent du même banc. [CSV S4](../reference-S4.csv)

## S1 · Échelle et stéréo

Le test de stéréo du prototype a demandé 60 puis 68 mm. Les valeurs retournées sont 60,00 et 68,00 mm à la précision affichée. Le programme de contrôle vérifie aussi l’ordre gauche-droite des yeux.

## S2 · Déplacement et mobilier

Le [test de visée](../../../src/interaction/verifier_interaction.cpp) place cinq boîtes. Dans l’axe du regard, les centres des deux cibles sont à 2 et 4 m. Le test attend la cible proche avec une portée de 5 m, puis aucune avec une portée de 1 m.

## S3 · Interface et son

Le [filtre de regard](../../../src/interaction/objets.cpp) compare la durée à 1 000 000 000 ns avec une inégalité stricte. Le test de rotation repart à 1,2 s. Il attend une sélection à 2,200000001 s, après un refus à 2,2 s.

## S4 · Comparaison de cadence

À cache et prédiction actifs, la stéréo change la moyenne de 6,2182 à 6,1959 ms. L’écart stéréo moins mono vaut **−0,0223 ms**. Sur une seule série, ce signe ne démontre aucun avantage reproductible de la stéréo.

## S5 · Sauvegarde et relecture

Dans le [test de relecture](../../../src/cabinet/main.cpp), le programme déplace temporairement le tabouret de 0,20 m après l’écriture du fichier. Le critère d’acceptation exige une erreur inférieure à 0,001 m sur X après restauration.

## S6 · Contrôle du paquet

Le contrôle DirectX 11 du paquet Windows a compté 244 appels de rendu en mono et 335 en stéréo à 1 120 × 680. Les 91 appels supplémentaires représentent 37,3 % du nombre initial. Ce décompte ne mesure pas la durée d’une image.

## Traçabilité

Les tests exécutables du 28/12/2026 portent sur les anciens paquets du prototype. [Commandes, dates et sorties](../controles-vr06.txt) · [Bilan du jalon](../../../MESURES.md)

Pour un essai sur ton poste, conserve ton CSV et le compte rendu daté sous `essais/` dans ce dossier. Indique dans ton journal la configuration, l’observation personnelle et le lien vers le commit.
