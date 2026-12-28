# VR‑06 — Panneau et son spatialisé

Visite préparatoire d’un cabinet dentaire pour un enfant inquiet et le parent qui l’accompagne. Le prototype reproduit un cabinet fictif à l’échelle 1 et s’exécute sur écran dans NKXR. Classe ANI‑IA‑4087, étape S3.

Panneau lisible au mur, sept étapes, pause et progression au rythme de l’enfant. Fauteuil, lampe, regard stable et sources audio réglables. Deuxième vue locale du parent.

## Construire et lancer sous Windows

Utiliser NKCode 1.7.2 ou plus récent, Jenga 2.12.0 et le kit [R3D 1.1.0 de Rihen](https://github.com/Rihen-Universe/Nkentseu-Kits/releases/tag/r3d-v1.1.0) pour Windows x86-64 Clang 18 libc++ statique. R3D fournit NKXR, NKRenderer, NKRHI, NKAudio et les ressources de rendu. Décompresser l’archive en dehors du dépôt. Le seul kit chargé par `VR06.jenga` est `R3D`.

Ouvrir la racine du jalon dans NKCode, puis utiliser le terminal PowerShell. Adapter le chemin au dossier qui contient `R3D.jenga`.

```powershell
$nk = Join-Path $env:USERPROFILE 'AppData/Local/Programs/NKCode'
.\outils\Construire-VR06.ps1 -Configuration Debug -Kit 'D:\Kits\R3D' -NKCode $nk
& .\Build\Bin\Debug-Windows\CabinetFictif\CabinetFictif.exe
```

Rester à la racine pour que le programme trouve `assets`. Avec `Kits/R3D` dans le dossier du projet ou `%LOCALAPPDATA%/Jenga/kits/R3D`, le script trouve le kit sans l’option `-Kit`. `rendu.ini` permet de choisir `dx11` ou `opengl`.

Viser la plaque **COMMANDES** et presser **E**. Incliner le fauteuil, allumer la lampe, écouter la turbine et régler le volume. Tourner la tête pour interrompre la fixation, puis regarder un équipement plus d’une seconde. Tester **Pause**, **Suivant** et **Tab**.

Le fichier `rendu.ini` sélectionne `dx11` ou `opengl`. `NK_XR_SIM_IPD` permet de fixer l’écart des yeux en mètres avant le lancement. `--essai` vérifie automatiquement les deux vues. Les conditions de mesure figurent dans [MESURES.md](MESURES.md).

Le cabinet et ses vues de référence sont fictifs. Voir [le plan et l’usage](docs/PIECE.md) et [les crédits](CREDITS.md).
