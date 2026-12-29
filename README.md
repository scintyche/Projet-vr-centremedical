# Le cabinet des Lucioles · VR-06

Un enfant découvre un cabinet dentaire fictif sur écran avant sa première visite.<br>
Il peut regarder chaque instrument, écouter son bruit, régler le volume ou faire une pause.<br>
Un parent l’accompagne dans la même pièce virtuelle en alternant les points de vue avec Tab.

## S6 · Livraison

Visite guidée complète du prototype, cinq meubles, deuxième point de vue, sons synthétiques et sauvegarde. Le paquet Windows s’ouvre avec `Lancer-VR06.cmd`.

## Construire sous Windows x64

Installer NKCode 1.7.2 ou plus récent avec Jenga 2.12.0 et Clang 18. Décompresser [R3D 1.1.0](https://github.com/Rihen-Universe/Nkentseu-Kits/releases/download/r3d-v1.1.0/R3D-1.1.0-windows-x86_64-clang18-libcxx-statique.zip) dans `Kits` pour obtenir `Kits/R3D/R3D.jenga`. R3D réunit NKXR, NKRenderer, NKRHI et NKAudio. Le kit reste hors Git.

Ouvrir la racine contenant `VR06.jenga` dans NKCode et exécuter dans PowerShell.

```powershell
.\outils\Construire-VR06.ps1 -Configuration Debug
& .\Build\Bin\Debug-Windows\CabinetFictif\CabinetFictif.exe
```

Pour un kit externe, ajouter `-Kit 'D:\Kits\R3D'` à la première ligne. Pour le paquet précompilé, extraire le ZIP Windows et ouvrir `Lancer-VR06.cmd`. Garder les dossiers assets et Resources avec le programme.

## Visiter

Avancer avec les flèches et orienter le regard en maintenant le clic droit. Fixer un équipement plus d’une seconde. O ouvre les commandes, P suspend la visite et Entrée passe à la suite. F2 active la stéréo. Espace saisit et repose le mobilier. F5 conserve la disposition et F9 la restaure. Pour passer de DirectX 11 à OpenGL, changer `dx11` en `opengl` dans `rendu.ini`.

## Vidéo

[Préparation de la vidéo et statut du tournage](docs/VIDEO.md) · [Page des releases](https://github.com/scintyche/Projet-vr-centremedical/releases)

La vidéo officielle attend son tournage et son lien public. Le ZIP d’équipe contient la démonstration du prototype dans `Presentation/Demonstration-VR06.mov`.

## Documents

[Équipe](EQUIPE.md) · [Décisions](DECISIONS.md) · [Mesures](MESURES.md) · [Crédits](CREDITS.md) · [Rapport](RAPPORT.md) · [Pièce](docs/PIECE.md) · [Essai](docs/ESSAI.md) · [Journaux](journal/README.md)

[Jalons et responsabilités](docs/JALONS.md) · [Historique Git](docs/HISTORIQUE.md) · [Installation](INSTALLATION.md)
