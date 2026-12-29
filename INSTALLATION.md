# VR‑06 — Installation, commandes et bibliothèques

## Lancer la version Windows

1. Extraire tout le ZIP dans un dossier de travail où tu peux écrire, par exemple dans Documents.
2. Ouvrir **Lancer-VR06.cmd** ou **CabinetFictif.exe** depuis ce dossier. Garder `assets` et `Resources` à côté du programme. Le premier lancement peut prendre plus d’une minute pendant la préparation des shaders. La visite commence en vue simple sur toute la fenêtre. Elle peut être agrandie puis basculée en stéréo avec **F2**.
3. Pour écouter la visite, sélectionner une sortie stéréo dans Windows. Le volume démarre à 40 %. Le programme utilise le système audio Windows via NKAudio/WASAPI.

Le paquet Windows x86‑64 utilise le runtime Vulkan installé avec le pilote graphique, même si l’application tourne sous DirectX 11. Si Windows signale l’absence de `vulkan-1.dll`, installer le pilote officiel de la carte graphique. Le programme s’exécute à l’écran avec clavier et souris.

## Commandes de visite

| Commande | Action |
| --- | --- |
| Flèches ou ZQSD/WASD | Marcher ou se décaler dans la pièce |
| Clic droit maintenu et souris, ou J, L, I, K | Orienter le regard. Le curseur reste libre lorsque le clic droit est relâché. |
| Entrée / Retour arrière | Avancer ou revenir dans les sept étapes |
| Espace | Saisir l’objet visé ou le reposer |
| E | Jouer le bruit de l’équipement visé, ou celui de l’étape |
| Panneau de visite / O | Ouvrir les commandes cliquables du cabinet |
| E visé sur la plaque au mur | Ouvrir le même panneau depuis la scène |
| Boutons du panneau ou F3 / F4 / F6 | Incliner progressivement le fauteuil, commander la lampe, écouter la turbine |
| Y / U | Diminuer / augmenter le volume |
| P | Pause de la visite et du son |
| F2 / Tab | Basculer entre mono et stéréo / changer la tête pilotée |
| F5 / F9 | Sauver ou recharger le mobilier, l’étape, la lampe, le fauteuil et le volume |
| F8 | Activer ou désactiver la prédiction de pose |
| F1 / Échap | Afficher l’aide / quitter |

Les commandes modifient la scène depuis le panneau. Le fauteuil et la lampe sont associés à leurs sons. La deuxième tête est celle du parent et se pilote localement à tour de rôle avec **Tab**. La sauvegarde `ma-visite.vr06` reste à côté du programme.

Les boutons **Retour**, **Pause** et **Suivant** restent visibles pendant la visite. Une explication apparaît après plus d’une seconde de regard stable sur un équipement. Tourner la tête ou changer de cible remet le compteur à zéro.

## Importer les sons enregistrés sur place

Le dossier `assets/sons/enregistrements` accepte les WAV mono autorisés du cabinet. Suivre la nomenclature dans son [README](assets/sons/enregistrements/README.md), puis relancer l’application. Les fichiers livrés par défaut sont des sons de synthèse clairement signalés. Le volume et le positionnement dans la pièce fonctionnent de la même façon avec les sons importés.

L’écart entre les yeux est réglable au lancement via la variable `NK_XR_SIM_IPD`, en mètres. Depuis PowerShell, par exemple, définir `$env:NK_XR_SIM_IPD = '0.064'` puis lancer le programme. La valeur par défaut du kit est 0,063 m.

## Construire et lancer sous Windows

Utiliser NKCode 1.7.2 ou plus récent, Jenga 2.12.0 et le kit [R3D 1.1.0 de Rihen](https://github.com/Rihen-Universe/Nkentseu-Kits/releases/tag/r3d-v1.1.0) pour Windows x86-64 Clang 18 libc++ statique. R3D fournit NKXR, NKRenderer, NKRHI, NKAudio et les ressources de rendu. Décompresser l’archive en dehors du dépôt. Le seul kit chargé par `VR06.jenga` est `R3D`.

Ouvrir la racine du jalon dans NKCode, puis utiliser le terminal PowerShell. Adapter le chemin au dossier qui contient `R3D.jenga`.

```powershell
$nk = Join-Path $env:USERPROFILE 'AppData/Local/Programs/NKCode'
.\outils\Construire-VR06.ps1 -Configuration Debug -Kit 'D:\Kits\R3D' -NKCode $nk
& .\Build\Bin\Debug-Windows\CabinetFictif\CabinetFictif.exe
```

Rester à la racine pour que le programme trouve `assets`. Avec `Kits/R3D` dans le dossier du projet ou `%LOCALAPPDATA%/Jenga/kits/R3D`, le script trouve le kit sans l’option `-Kit`. `rendu.ini` permet de choisir `dx11` ou `opengl`.

## Rôle des bibliothèques

| Bibliothèque | Fonction dans ce projet |
| --- | --- |
| **NKXR (R3D 1.1.0)** | Initialise le simulateur et enchaîne `WaitFrame`, `BeginFrame`, `LocateViews` et `EndFrame`. Donne la pose, les positions des deux yeux, leur champ de vision et le temps prévu de présentation. |
| **NKRenderer (R3D 1.1.0)** | Dessine la pièce et les meubles à partir des primitives du moteur. Gère les caméras, les matériaux, l’éclairage, les cibles hors écran des yeux, le panneau et les textes. |
| **NKRHI (R3D 1.1.0)** | Couche graphique utilisée par NKRenderer pour créer le périphérique, les textures, les tampons et les commandes. Changer `dx11` en `opengl` dans `rendu.ini` sélectionne le second dorsal. |
| **NKAudio (R3D 1.1.0)** | Décode les sept WAV, les joue dans le moteur audio, positionne les sources dans la pièce par rapport à la tête et applique volume et pause. |
| **Test géométrique de sélection** | Calcule l’intersection du rayon de visée avec les volumes des objets et permet de choisir l’objet le plus proche. |
| **NKWindow et NKEvent** | Créent la fenêtre, lisent clavier et souris et distribuent les événements à NKXR et à la visite. |
| **NKMath et NKTime** | Fournissent vecteurs, quaternions, matrices et horloge monotone pour les poses, les métriques et le délai de regard. |
| **NKFileSystem et NKStream** | Donnent les accès aux fichiers. La visite lit le plan et les cinq modèles et vérifie une sauvegarde avant de l’appliquer. |
| **NKContainers, NKMemory, NKThreading, NKCore et NKPlatform** | Fournissent chaînes et conteneurs, allocation, threads, primitives système et détection de Windows. |
| **NKFont et NKImage** | Fournissent le texte à l’écran, les conversions d’images et les captures des cibles hors écran. |
| **NKSL, NKGLSlang, NKSPIRVCross et NKGlad** | Compilent, convertissent et chargent les shaders et les fonctions graphiques, d’après le dorsal. Livrés avec NKRenderer. |
| **NKLogger** | Journalise le démarrage, la compilation des shaders et les erreurs de rendu. |
| **NKAnima, NKReflection, NKSerialization et NKMedia** | Dépendances livrées par les kits utilisés. L’animation du fauteuil et la sauvegarde du cabinet s’appuient directement sur le code du projet. NKMedia intervient pour la vidéo de démonstration. |
| **API Windows** | Assure le remplacement de la sauvegarde temporaire et la liaison aux pilotes DirectX, OpenGL et audio déjà présents sur le PC. |
| **Python 3** | Facultatif. `outils/generer_bruitages.py` reconstruit les WAV par synthèse avec `math`, `wave`, `random` et `struct`. Le script ne télécharge rien. |

## Vérifier le programme

- `CabinetFictif.exe --essai` effectue un test mono/stéréo, charge les sons et vérifie la sauvegarde. On peut ajouter `--opengl` ou `--dx11` pour choisir le dorsal.
- `CabinetFictif.exe --mesures` produit `MESURES.csv` avec les mesures locales après échauffement. Les résultats de chaque membre doivent être relevés sur sa machine.
- `CabinetFictif.exe --captures` produit les sept images de la visite depuis la scène du moteur.
