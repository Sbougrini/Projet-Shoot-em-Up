# Miku Shoot

BOUGRINI Sami COLINA Astor

Shoot 'em up 2D vertical en **C++20** avec **SDL 3** et **SDL3_image** (projet GTech 1, Gaming Campus). Hatsune Miku traverse deux niveaux en tirant des notes de musique, affronte trois types d'ennemis et deux boss, puis donne son concert.

## Lancer le jeu

1. Ouvrir **`Projet-Shoot-em-Up.slnx`** avec Visual Studio 2026.
2. Choisir **x64** et **Debug** ou **Release**.
3. **Générer → Régénérer la solution** (SDL3 et SDL3_image sont fournies dans `libs/`, rien à installer).
4. Lancer avec **Ctrl+F5**.

Détails et problèmes fréquents : [`docs/Dependances_Compilation.md`](docs/Dependances_Compilation.md).

## Commandes

| Touche | Action |
| --- | --- |
| Flèches | se déplacer / choisir dans les menus |
| Espace | tirer / valider |
| Maj gauche | déplacement précis (plus lent) |
| Échap | pause / retour |
| F1 | affichage de debug (compteurs, temps de rendu) |

## Le jeu

* **Niveau 1 « La Rue »** : découverte des trois ennemis (Droit, Oscillant, Viseur), puis le **boss 1**.
* **Cinématique** : un trou noir emmène Miku jusqu'à la scène du concert.
* **Niveau 2 « Le Concert »** : les trois ennemis mélangés, puis le **boss 2** dans son arène.
* Les niveaux sont de simples fichiers texte dans `Projet-Shoot-em-Up/niveaux/` : on peut les modifier, et une erreur de fichier est signalée (fichier, ligne, cause) sans fermer le jeu.

## Organisation du dépôt

```
libs/                  SDL3 et SDL3_image
Projet-Shoot-em-Up/
  src/                 code source
  assets/              images et sons
  niveaux/             niveau1.txt, niveau2.txt
docs/                  documentation
tests/                 tableau des tests
```

## Documentation

| Document | Contenu |
| --- | --- |
| [Notice](docs/Notice.md) | jouer, modifier un niveau |
| [Note technique](docs/Note_Technique.md) | architecture, format des niveaux, difficulté, réglages, performances |
| [Dépendances et compilation](docs/Dependances_Compilation.md) | compiler sur un autre PC |
| [Provenance des ressources](docs/Provenance_Assets.md) | origine et licence de chaque image et son |
| [Corrections après revues](docs/Corrections_Revues.md) | bugs et corrections |
| [Contributions](docs/Contributions.md) | qui a fait quoi |
| [Tableau des tests](tests/Tableau_Tests.md) | attendu / obtenu |

## Crédits

Photos des visages : Rayan, Nathan, Andy, Gilio, Benjamin · voix des boss : Nathan et Rayan · sprites de Miku : Kaede Higuchi, XmayGrrr, TooneGeminiElf · découpage : Maxime · Hatsune Miku © Crypton Future Media, INC. · planètes : Helianthus Games · scène : Futuristic Concert Arena (Cute SCKR) · fonds © SEGA / Colorful Palette / Crypton · laser : Marvel vs Capcom 2 (Capcom), via ArctusDracon · bruitage : Pixabay. Liste complète et licences : [Provenance des ressources](docs/Provenance_Assets.md).