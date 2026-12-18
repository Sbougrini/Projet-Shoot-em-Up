# Dépendances et compilation

## Dépendances

| Outil / bibliothèque | Version | Où |
| --- | --- | --- |
| Visual Studio 2026 (outil de compilation v145), charge « Développement Desktop en C++ » | 2026 (v145) | à installer |
| C++20 (`/std:c++20`) | — | réglé dans le projet |
| SDL 3 | 3.4.20 (d'après `SDL_version.h`) | **fournie** dans `libs/SDL3` (include, lib x64, DLL) |
| SDL3_image | 3.4.10 (d'après `SDL_image.h`) | **fournie** dans `libs/SDL3_image` |

Rien d'autre à installer : les bibliothèques sont dans le dépôt.

## Compiler

1. Cloner le dépôt (ou décompresser le rendu).
2. Ouvrir la solution `Projet-Shoot-em-Up.slnx` à la racine avec Visual Studio.
3. Choisir la plateforme **x64** (les chemins de SDL ne sont réglés que pour x64) et la configuration **Debug** ou **Release**.
4. Générer (Ctrl+Maj+B).
5. Après la compilation, Visual Studio copie automatiquement à côté de l'exe : `SDL3.dll`, `SDL3_image.dll`, le dossier `assets/` et le dossier `niveaux/`.
6. Lancer (F5 ou Ctrl+F5).

## Problèmes fréquents

| Symptôme | Cause | Solution |
| --- | --- | --- |
| `SDL3/SDL.h` introuvable | plateforme Win32 sélectionnée | passer en **x64** |
| « SDL3.dll introuvable » au lancement | l'étape après compilation n'a pas tourné | **Régénérer** la solution |
| Images ou niveaux modifiés non pris en compte | anciens fichiers dans `x64/Debug` | **Régénérer** |
| LNK1168 (impossible d'écrire l'exe) | le jeu tourne encore | fermer le jeu |

## Structure du dépôt

```
libs/                  SDL3 et SDL3_image
Projet-Shoot-em-Up/
  src/                 code source (.cpp / .hpp)
  assets/              images et sons
  niveaux/             niveau1.txt, niveau2.txt
docs/                  documents
tests/                 tableau des tests
```