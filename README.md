# VR‑06 — Paquet, essai et vidéo

Visite préparatoire d’un cabinet dentaire pour un enfant inquiet et le parent qui l’accompagne. Le prototype reproduit un cabinet fictif à l’échelle 1 et s’exécute sur écran dans NKXR. Classe ANI‑IA‑4087, étape S6.

Version Windows, rapport, fiche `docs/ESSAI.md`, déroulé vidéo et support de démonstration. Validation de rendu sous DirectX 11 et OpenGL.

## Construire et lancer sous Windows

Utiliser NKCode 1.7.2 ou plus récent, Jenga 2.12.0 et le kit [R3D 1.1.0 de Rihen](https://github.com/Rihen-Universe/Nkentseu-Kits/releases/tag/r3d-v1.1.0) pour Windows x86-64 Clang 18 libc++ statique. R3D fournit NKXR, NKRenderer, NKRHI, NKAudio et les ressources de rendu. Décompresser l’archive en dehors du dépôt. Le seul kit chargé par `VR06.jenga` est `R3D`.

Ouvrir la racine du jalon dans NKCode, puis utiliser le terminal PowerShell. Adapter le chemin au dossier qui contient `R3D.jenga`.

```powershell
$nk = Join-Path $env:USERPROFILE 'AppData/Local/Programs/NKCode'
.\outils\Construire-VR06.ps1 -Configuration Debug -Kit 'D:\Kits\R3D' -NKCode $nk
& .\Build\Bin\Debug-Windows\CabinetFictif\CabinetFictif.exe
```

Rester à la racine pour que le programme trouve `assets`. Avec `Kits/R3D` dans le dossier du projet ou `%LOCALAPPDATA%/Jenga/kits/R3D`, le script trouve le kit sans l’option `-Kit`. `rendu.ini` permet de choisir `dx11` ou `opengl`.

Extraire le paquet dans un dossier distinct, lancer `Lancer-VR06.cmd`, puis refaire le parcours sur les deux dorsaux. Suivre `docs/VIDEO.md` pour filmer l’essai et la présentation.

Le fichier `rendu.ini` sélectionne `dx11` ou `opengl`. `NK_XR_SIM_IPD` permet de fixer l’écart des yeux en mètres avant le lancement. `--essai` vérifie automatiquement les deux vues. Les conditions de mesure figurent dans [MESURES.md](MESURES.md).

Le cabinet et ses vues de référence sont fictifs. Voir [le plan et l’usage](docs/PIECE.md) et [les crédits](CREDITS.md).

Le guide détaille les bibliothèques dans [INSTALLATION.md](INSTALLATION.md). Le paquet Windows est à joindre à la release `v1.0`. Renseigner ici le lien de la vidéo finale après publication. [Déroulé vidéo](docs/VIDEO.md)
