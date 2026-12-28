# Décisions VR‑06

Propositions reprises du prototype. Chaque membre documente les décisions qu’il a vérifiées, discutées ou modifiées.

| Jalon | Problème | Deux options | Choix et raison |
| --- | --- | --- | --- |
| S1 | Modéliser la pièce | Relever un cabinet autorisé ou travailler sur un plan de prototype | Plan documenté pour le prototype à distance. Les cotes, vues générées et conditions de validation sont signalées dans `docs/PIECE.md`. |
| S2 | Se déplacer | Téléportation entre points fixes ou marche continue | Marche continue lente et collisions. L’utilisateur s’arrête précisément devant un meuble et contrôle le rythme. |
| S3 | Faire entendre un instrument | Jouer un son au centre ou à la position de l’appareil | Source mono positionnelle dans NKAudio. La tête pilotée sert d’auditeur, le volume est réglable. |
| S4 | Réduire le coût de rendu | Recalculer les transformations du décor ou mettre en cache les appels du décor statique | Stockage des appels statiques. Les objets mobiles restent recalculés et le banc compare les deux conditions. |
| S5 | Relire une disposition | Bloc binaire ou texte versionné | Texte versionné et validation avant application. Le format est inspectable pendant les essais. |
| S6 | Livrer sous Windows | Demander la compilation à l’utilisateur ou joindre un paquet autonome | Paquet précompilé avec les ressources d’exécution. Les kits de développement restent accessibles à part. |
