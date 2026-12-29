# Contrôles du simulateur R3D
Contrôles de développement effectués par Codex sur le poste Windows de la session le 28/12/2026. Jenga 2.12.0, configuration Debug, kit R3D 1.1.0, compilateur fourni avec NKCode. Les traces identifient l’exécutable et la commande. Elles ne permettent pas d’attribuer une passation à un membre.
## Compilation
| Jalon | Cibles construites | Avertissements Jenga |
| --- | ---: | ---: |
| S1 | 2/2 | 3 |
| S2 | 3/3 | 3 |
| S3 | 3/3 | 3 |
| S4 | 3/3 | 3 |
| S5 | 3/3 | 3 |
| S6 | 4/4 | 3 |

Les en-têtes du moteur avertissent de la dépréciation de champs d’éclairage de NkSceneContext. La commande de compilation est donnée dans README.md.

## Exécutions
Strix GL504GM, Intel Core i7-8750H, Windows x64, fenêtre de 1 120 × 680. Le journal OpenGL 4.6 identifie la NVIDIA GeForce GTX 1060. DirectX 11 utilise le choix automatique du pilote. Les tests graphiques concernent le paquet S6. Les durées dépendent de la charge du poste. La première passe S4 et le premier contrôle OpenGL ont atteint la limite de 480 s. Les résultats retenus sont ceux des relances successives avec les caches du moteur déjà amorcés.

### VerifierStereo
- Début local : 2026-12-28T12:38:30+01:00
- Commande : `VerifierStereo.exe`
- Fin du processus : 0
- SHA-256 : `c89d3e866a73194d495ecbf0234bcc063b8df39e1d138c340d8f8919d2891ec0`

~~~text
60 mm demandes, 60.00 mm observes, OK
68 mm demandes, 68.00 mm observes, OK
~~~

### VerifierInteraction
- Début local : 2026-12-28T12:38:31+01:00
- Commande : `VerifierInteraction.exe`
- Fin du processus : 0
- SHA-256 : `10df4c6c77213460b829694ba8f2612a0efe2bb4f950f38925714533e171d58c`

~~~text
Selection, rotation ignoree, regard prolonge, saisie, deplacement et pose : OK.
~~~

### dx11
- Début local : 2026-12-28T12:38:42+01:00
- Commande : `CabinetFictif.exe --essai --dx11`
- Fin du processus : 0
- SHA-256 : `94739abfb625bb56b477f23839a6f34a87af5c4024c771c089d672a145c0d3bb`

~~~text
NKAudio WASAPI et sept WAV : OK
Mono 1120x680 : 244 appels de rendu
Stéréo 1120x680 : 335 appels de rendu
Clics du panneau : OK. Redimensionnement 1000x610 : OK.
bilan etendues : 0 non renseignee(s) sur 3216 soumission(s)
~~~

### opengl
- Début local : 2026-12-28T15:03:48+01:00
- Commande : `CabinetFictif.exe --essai --opengl`
- Fin du processus : 0
- SHA-256 : `94739abfb625bb56b477f23839a6f34a87af5c4024c771c089d672a145c0d3bb`

~~~text
NKAudio WASAPI et sept WAV : OK
Mono 1120x680 : 244 appels de rendu
Stéréo 1120x680 : 335 appels de rendu
Clics du panneau : OK. Redimensionnement 1000x610 : OK.
bilan etendues : 0 non renseignee(s) sur 3216 soumission(s)
~~~

### banc1
- Début local : 2026-12-28T12:39:25+01:00
- Commande : `CabinetFictif.exe --mesures --dx11`
- Fin du processus : 0
- SHA-256 : `2206a53eec3f11fa92f8ece429d0f0e7e7fa65e30cc265263961be8348447ff1`

[Table brute S1](R3D-S1.csv) · 24 images de chauffe puis 60 par série, sans synchronisation verticale.

### banc4
- Début local : 2026-12-28T15:03:16+01:00
- Commande : `CabinetFictif.exe --mesures --dx11`
- Fin du processus : 0
- SHA-256 : `400889e2c78fd17f5b6a7e3906fb40f3321908063e50091ade9f60f547e5c59d`

[Table brute S4](R3D-S4.csv) · 24 images de chauffe puis 60 par série, sans synchronisation verticale.
