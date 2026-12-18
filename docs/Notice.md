# Notice – Shoot 'em up « Miku »

## Lancer le jeu

1. Compiler le projet (voir `Dependances_Compilation.md`) en **x64**, Debug ou Release.
2. Lancer `Projet-Shoot-em-Up.exe` depuis le dossier de sortie (`x64/Debug` ou `x64/Release`). Le dossier doit contenir `SDL3.dll`, `SDL3_image.dll`, `assets/` et `niveaux/` (copiés automatiquement après la compilation).

(Version jouable sans compiler : télécharger `MikuShoot.zip` dans les Releases, décompresser, lancer Projet-Shoot-em-Up.exe)

## Touches

| Touche | En jeu | Dans les menus |
| --- | --- | --- |
| Flèches | déplacer Miku (même vitesse en diagonale) | Haut / Bas : choisir |
| Maj gauche (maintenue) | mode précis : Miku se déplace plus lentement | — |
| Espace | tirer (tir continu en le maintenant) | valider |
| Échap | pause | revenir en arrière (sous-menus) ; à l'écran de fin : retour au menu |
| F1 | afficher / cacher le debug | idem (le temps de rendu s'affiche aussi dans le menu) |

## Les écrans

* **Menu** : Jouer, Commandes, Crédits, Quitter.
* **Pause** (Échap en jeu) : Continuer ou Retour au menu. Le monde est figé.
* **Fin de partie** (victoire ou défaite) : Rejouer ou Menu.

## Déroulement d'une partie

* **Niveau 1 « La Rue »** : découverte des trois ennemis (Droit, Oscillant, Viseur), puis le **boss 1**.
* **Cinématique** : un trou noir emmène Miku jusqu'à la scène du concert.
* **Niveau 2 « Le Concert »** : les trois ennemis mélangés, puis le **boss 2** dans son arène.
* Le score et les vies sont conservés d'un niveau à l'autre. 3 vies au départ ; après un coup, Miku **clignote** pendant 2 s (invulnérable).
* Le HUD (à droite) affiche le niveau, le score, les vies et la progression. La barre de vie du boss apparaît en haut de l'aire.

## Le debug (F1)

* En haut à gauche : temps de rendu d'une image (moyenne et maximum sur 0,5 s).
* Dans le HUD : projectiles actifs, distance parcourue, ennemis actifs, distance de la prochaine apparition.

## Modifier un niveau (ou une vague)

Les niveaux sont dans `Projet-Shoot-em-Up/niveaux/niveau1.txt` et `niveau2.txt` (copiés à côté de l'exe à la compilation ; pour tester sans recompiler, modifier directement la copie dans `x64/Debug/niveaux/`).

Format (une instruction par ligne, `#` = commentaire) :

```
TITRE La Rue            # nom affiché dans le HUD
VITESSE 120             # vitesse de défilement (pixels par seconde)
FIN boss                # "boss" : le niveau finit à la mort du boss ; "vagues" : après la dernière vague
ENNEMI droit 400 3      # type (droit / oscillant / viseur), distance d'apparition, entrée (0 à 7)
BOSS 5800               # distance d'apparition du boss (obligatoire avec FIN boss, interdite avec FIN vagues)
```

Entrées : 0 et 1 = bord gauche, 2 à 5 = haut (de gauche à droite), 6 et 7 = bord droit.

**Exemple : ajouter une vague** → ajouter des lignes `ENNEMI` avec la même distance ; elles apparaissent ensemble, dans l'ordre du fichier.

**Si le fichier contient une erreur**, un message indique le fichier, la ligne et la cause, puis le jeu revient au menu. On corrige le fichier, on choisit **Jouer** : le fichier est relu, sans relancer le jeu.
