# Corrections après revues

Ci-dessous : la relecture du projet par rapport au CDC (16/12) et les principaux bugs corrigés.

## Relecture du projet par rapport au CDC (16/12)

| Remarque | Correction |
| --- | --- |
| Un seul niveau contenait les deux boss | deux fichiers : `niveau1.txt` (boss 1) et `niveau2.txt` (boss 2), avec une cinématique entre les deux ; score et vies conservés |
| Après une erreur de fichier, le jeu se fermait | message d'erreur puis retour au menu ; « Jouer » relit le fichier corrigé |
| L'invulnérabilité ne se voyait pas | Miku clignote pendant 2 s |
| L'écran de fin ne proposait que le menu | choix Rejouer / Menu |
| Pas de mesure du temps de rendu | moyenne et maximum affichés avec F1 |
| L'ennemi Oscillant se déplaçait comme le Droit | il ondule une fois en place |
| La barre de progression du HUD s'arrêtait avant le boss | la distance du boss est prise en compte |
| Fonctions très longues (jusqu'à \~300 lignes), `main` chargé | découpage : 30 lignes maximum par fonction, classes `Application`, `Partie`, `Boss1` / `Boss2`, interface `Tireur` |

## Principaux bugs corrigés

| Symptôme | Cause | Correction | Ce qu'on a appris |
| --- | --- | --- | --- |
| Niveau introuvable | nom de fichier avec espace et majuscule | `niveau1.txt` | des noms de fichiers simples |
| Hitbox du joueur décalée | sprite centré sur la position | hitbox sur la poitrine de Miku, décalage selon la pose | la hitbox n'est pas forcément le centre de l'image |
| Miku et le HUD invisibles | accolade fermante mal placée | accolade déplacée | reformater le code montre l'indentation fausse |
| Notes ennemies trop grosses | échelle appliquée deux fois | une seule fois | une transformation = un seul endroit |
| Lasers collés aux bords | marge oubliée dans une des boucles | même marge pour le dessin et la collision | dessin et collision doivent utiliser la même géométrie |
| Grappes du boss 2 sans délai | champs oubliés dans une initialisation par accolades | champs complétés dans l'ordre | les champs oubliés prennent leur valeur par défaut, sans erreur |
| 1618 projectiles en rage | anneau tiré à chaque image | tir une seule fois par salve |  |
| Plus aucun ennemi ne bougeait | boucle de mise à jour des ennemis effacée par erreur | boucle remise | bug sans erreur de compilation |
| Barre du boss invisible, erreur C2082 | paramètre redéclaré, `return` qui sortait de tout le HUD, division entière | fonction séparée `dessinerBarreBoss`, `static_cast<float>` |  |
| 700 erreurs de compilation | `constantes.hpp` incluait un en-tête SDL | constantes sans SDL | un en-tête inclus partout doit rester léger |
| Le volume ne changeait pas | réglage placé dans le bloc d'erreur | déplacé |  |
| Après l'ajout des sons, trois sons restaient muets | une fonction `jouerSons` en double → erreur de compilation → on lançait **l'ancien exe** | supprimer l'ancienne version | vérifier « 1 réussite » avant de tester |
| Les crédits défilants disparaissaient trop tôt en haut et débordaient en bas | le rectangle de découpage (`SDL_SetRenderClipRect`) était agrandi par `SDL_SetRenderScale` comme le texte | ne dessiner que les lignes entièrement dans la zone | une échelle de rendu s'applique à tout, y compris au découpage |
| Les niveaux de test (boss tout de suite) ont été commités à la place des vrais | modification des fichiers sources au lieu des copies à côté de l'exe | fichiers remis ; pour tester, modifier `x64/Debug/niveaux/` |  |
| Plantage pendant le défilement des crédits | 13 rubriques déclarées mais 12 textes dans un tableau → texte `nullptr` | tableau complété + `static_assert` | un oubli dans une initialisation par accolades ne donne pas d'erreur |
| Le brouillard assombrissait la scène du niveau 2 | brouillard dessiné sur les deux niveaux | seulement au niveau 1 |  |

Liste complète : voir l'historique Git.