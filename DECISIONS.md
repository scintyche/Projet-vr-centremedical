# Décisions techniques du cabinet

Choix du prototype classés par jalon. Les dates de dépôt sont dans [l’historique](docs/HISTORIQUE.md).

| Jalon | Problème | Option A | Option B | Choix | Raison |
| --- | --- | --- | --- | --- | --- |
| S1 | Quelle géométrie utiliser en attendant le terrain ? | Suspendre la modélisation | Construire un plan fictif | Plan fictif de 4,80 × 3,60 m | Tester l’échelle interne et la stéréo en attendant la décision du formateur sur le sujet. |
| S2 | Comment approcher un meuble ? | Téléportation | Marche lente | Marche continue avec collisions | Permettre un arrêt précis sans saut de point de vue. |
| S3 | Où jouer les bruits ? | Au centre du casque | Sur chaque appareil | Sources mono spatialisées | Associer le bruit à la position de l’appareil et à la tête active. |
| S4 | Comment réduire le travail du rendu ? | Tout recalculer | Réutiliser les appels statiques | Cache du décor fixe | Mesurer le coût du décor en conservant le mouvement du fauteuil. |
| S5 | Comment conserver la disposition ? | Bloc binaire | Texte versionné | Texte validé avant application | Détecter une version inconnue ou un fichier incomplet avant de modifier la scène. |
| S6 | Comment lancer la visite sur un autre PC ? | Compilation locale | Paquet Windows | Exécutable et ressources en ZIP | Permettre l’essai sans installation du kit de développement. |
