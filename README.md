# VR‑06 — Cinq objets et déplacement

Visite préparatoire d’un cabinet dentaire pour un enfant inquiet et le parent qui l’accompagne. Le prototype reproduit un cabinet fictif à l’échelle 1 et s’exécute sur écran dans NKXR. Classe ANI‑IA‑4087, étape S2.

Cinq modèles lus depuis des fichiers, sélection au rayon, saisie, déplacement et pose. Marche continue au clavier avec collisions.

## Construire et lancer sous Windows

Kits Windows x86‑64 Clang 18 libc++ statique. Versions utilisées ici : NKXR 1.0.0, NKRenderer 1.0.0 et NKRHI fourni avec NKRenderer, NKCollision 1.0.0. Jenga 2.12.0 et Clang 18.1.8 via NK Code. Si les archives des kits sont ailleurs, passer `-Archives 'D:/chemin/des/kits'`. Exécuter les commandes depuis la racine du projet.

```powershell
.\outils\Construire-VR06.ps1 -Configuration Debug
& .\Build\Bin\Debug-Windows\CabinetFictif\CabinetFictif.exe
```

Maintenir le clic droit pour orienter la tête. Viser le tabouret, appuyer sur **Espace**, marcher avec les flèches puis appuyer de nouveau sur **Espace**. Répéter avec les autres objets. Exécuter `VerifierInteraction.exe`.

Le fichier `rendu.ini` sélectionne `dx11` ou `opengl`. `NK_XR_SIM_IPD` permet de fixer l’écart des yeux en mètres avant le lancement. `--essai` vérifie automatiquement les deux vues. Les conditions de mesure figurent dans [MESURES.md](MESURES.md).

Le cabinet et ses vues de référence sont fictifs. Voir [le plan et l’usage](docs/PIECE.md) et [les crédits](CREDITS.md).
