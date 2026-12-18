# Tableau des tests

> Tests réalisés le 18/12/2026 sur la version finale (Release, x64), par Sami. « Conforme » = le résultat obtenu correspond exactement à l'attendu.

## Tests en jeu

| \# | Test | Procédure | Attendu | Obtenu |
| --- | --- | --- | --- | --- |
| 1 | Pas fixe | jouer avec et sans F1, fenêtre déplacée | même vitesse de jeu, pas de saut après un blocage | Conforme |
| 2 | Déplacement | flèches, diagonales, Maj gauche | 4 directions, même vitesse en diagonale, mode lent, Miku reste dans l'aire | Conforme |
| 3 | Tir | maintenir Espace | tir en double, 12 tirs/s, son de tir | Conforme |
| 4 | Pool de projectiles | longue partie, F1 | le compteur de projectiles monte et redescend, pas de ralentissement | Conforme |
| 5 | Ennemis | niveau 1 | Droit, Oscillant (ondule), Viseur (vise Miku) : silhouettes et tirs différents ; entrées par le haut et les côtés | Conforme |
| 6 | Collisions | se faire toucher / toucher un ennemi | −1 vie, Miku clignote 2 s (invulnérable) ; l'ennemi perd des PV, score +100 à sa mort, une seule fois | Conforme |
| 7 | Apparitions | F1, regarder « Distance » et « Prochaine » | chaque ennemi apparaît à sa distance, dans l'ordre du fichier | Conforme |
| 8 | Boss 1 | niveau 1 jusqu'au bout | entrée (grisé), barre de vie, avertissement avant chaque salve, anneau à trou ; à 50 % : onde de choc + grille de lasers ; à 25 % : rage ; mort : +5000 | Conforme |
| 9 | Cinématique | tuer le boss 1 | trou noir, recentrage, projecteurs, Miku arrive sur la scène ; score et vies conservés | Conforme |
| 10 | Niveau 2 | jouer le niveau 2 | scène qui défile, 3 types mélangés, arène fixe à l'arrivée du boss 2 | Conforme |
| 11 | Boss 2 | niveau 2 jusqu'au bout | champ, grappes, note dessinée ; phase 2 : cascade ; à 25 % : fusées | Conforme |
| 12 | Victoire | tuer le boss 2 | écran de victoire (Miku joyeuse), une seule fois ; Rejouer / Menu | Conforme |
| 13 | Défaite | perdre les 3 vies | écran de défaite (Miku triste) ; Rejouer / Menu | Conforme |
| 14 | Rejouer | choisir Rejouer | nouvelle partie : score 0, 3 vies, niveau 1 | Conforme |
| 15 | Pause | Échap pendant une salve du boss | monde figé, rien ne se déclenche ; Continuer reprend au même endroit ; Retour au menu | Conforme |
| 16 | Menus | Haut/Bas, Espace, Échap | Jouer, Commandes, Crédits, Quitter ; Échap revient au menu | Conforme |
| 17 | Debug | F1 | temps de rendu, projectiles, distance, ennemis, prochaine apparition | Conforme |
| 18 | Sons du jeu | jouer | tir, impact, touché, dégât ; volumes équilibrés | Conforme |
| 18b | Sons des boss | jouer les deux niveaux | boss 1 : entrée, transition à 50 %, mort ; boss 2 : entrée (arène), rire à 50 %, mort ; chaque son une seule fois | Conforme |
| 18c | Sons de la cinématique | tuer le boss 1 | 3 clics, un par paire de projecteurs | Conforme |
| 18d | Sons des menus | Haut/Bas, Espace, Jouer | déplacer à chaque changement de choix ; valider sur Espace ; son « jouer » sur Jouer et Rejouer seulement | Conforme |
| 18e | Crédits | Menu → Crédits, attendre, Échap, rouvrir | 12 rubriques qui défilent en boucle sans chevaucher le titre ni l'aide ; repart du début à la réouverture | Conforme |

## Tests des fichiers de niveau (recette « fichier invalide » et « niveau modifié »)

| \# | Modification de `niveau1.txt` | Attendu | Obtenu |
| --- | --- | --- | --- |
| 19 | `ENNEMI dragon 400 3` | message : fichier, ligne, « type d'ennemi inconnu », retour au menu, pas de crash | message « type d'ennemi inconnu », avec le fichier et la ligne ; retour au menu, pas de crash |
| 20 | `ENNEMI droit -5 3` | « distance negative » | « distance negative » |
| 21 | `ENNEMI droit 400 9` | erreur sur l'entrée (0 à 7) | « entree hors limites (0 a 7) » |
| 22 | `ENNEMI droit 400` | « ENNEMI attend : type distance entree » | « ENNEMI attend : type distance entree » |
| 23 | ligne `VITESSE` supprimée | « VITESSE manquante » | « VITESSE manquante » |
| 24 | `VITESSE 0` | « la vitesse doit etre positive » | « la vitesse doit etre positive » (même message avec `VITESSE -1`) |
| 25 | `FIN boss` sans ligne `BOSS` | « FIN boss sans ligne BOSS » | « FIN boss sans ligne BOSS » |
| 26 | deux lignes `BOSS` | « BOSS en double » | « BOSS en double » |
| 27 | `BONJOUR` | « mot cle inconnu » | « mot cle inconnu : "BONJOUR" » |
| 28 | fichier renommé | « impossible d'ouvrir le fichier » | « impossible d'ouvrir le fichier » |
| 29 | erreur, puis correction **sans relancer** et Jouer | le niveau corrigé est relu et se lance | Conforme |
| 30 | ajouter une vague (3 lignes à la même distance) | les 3 ennemis apparaissent ensemble, chacun une fois | Conforme |

## Test de non-régression (banc de test)

Après chaque grand nettoyage du code, une copie de la simulation (sans affichage) a été lancée : deux parties de 20 000 pas (boss 1 et boss 2 jusqu'à leur mort), la cinématique, et 22 fichiers de niveau dont 19 invalides. Le résultat est comparé à celui d'avant le nettoyage : **identique**. Les tests ci-dessus ont été refaits à la main en jeu.

## Mesures de performance

Voir `Note_Technique.md`, partie 7.