# Note technique

## 1. Vue d'ensemble

* Langage : **C++20** ; bibliothèques : **SDL 3.4** et **SDL3_image**.
* Fenêtre 960 × 720 : aire de jeu à gauche, HUD à droite, fond d'écran sous les deux.
* `main.cpp` (8 lignes) crée une `Application` et appelle `executer()`.

## 2. Architecture

### Boucle et écrans

| Fichier | Rôle |
| --- | --- |
| `application` | SDL, fenêtre, chargement des ressources, **boucle à pas fixe**, mesure du temps de rendu |
| `evenements` | lecture du clavier : évènements (menus, F1) et état des touches en jeu (`Entrees`) |
| `jeu` | machine à états des écrans : Menu, Commandes, Crédits, Jeu, Pause, Transition, Victoire, Défaite |
| `partie` | une partie : niveau courant, monde, décor, enchaînement niveau 1 → cinématique → niveau 2 |
| `interface` | dessin des menus, du HUD, du debug ; `dessinerEcran` choisit quoi dessiner selon l'écran |
| `ressources` | toutes les textures, chargées **une seule fois** au démarrage |

### Le monde

| Fichier | Rôle |
| --- | --- |
| `monde` | joueur, ennemis, boss, projectiles ; mise à jour et collisions |
| `joueur` | déplacement (vecteur normalisé : même vitesse en diagonale), tir, vies, invulnérabilité |
| `projectile` | réserve (*pool*) de 2000 projectiles réutilisés : pas d'allocation pendant le jeu |
| `ennemi` | classe mère `Ennemi` + 3 classes filles |
| `boss`, `boss1`, `boss2` | classe mère `Boss` + 2 classes filles |
| `tireur` | interface `Tireur` (voir plus bas) |
| `niveau`, `apparition` | lecture du fichier TXT ; déclenchement des apparitions selon la distance |
| `transition` | cinématique entre les deux niveaux |
| `parallaxe`, `champEtoiles` | décor à plusieurs plans |
| `affichage`, `affichageBoss` | dessin du monde et du boss |
| `audio` | effets sonores |
| `constantes.hpp` | **toutes** les constantes, rangées par catégorie |

### Héritage et polymorphisme

* **Ennemis** : `Ennemi` contient ce qui est commun (position, PV, entrée dans l'aire, stationnement). Les filles `EnnemiDroit`, `EnnemiOscillant` et `EnnemiViseur` redéfinissent (`override`) leur motif de tir et leur mouvement une fois en place.
* **Boss** : `Boss` gère ce qui est commun aux deux boss : l'entrée, le passage en phase 2 à 50 % des PV, et le cycle d'attaque **avertissement → salve → repos**. `Boss1` (anneaux, grille de lasers, rage) et `Boss2` (champ, grappes, note, cascade, fusées) redéfinissent les fonctions virtuelles (`mettreAJourSalve`, `tirer`, `deplacer`…).
* Les ennemis et le boss sont stockés en `std::unique_ptr` : le monde les manipule à travers la classe mère sans connaître leur type exact, et la mémoire est libérée automatiquement.
* **Fabriques** : `creerEnnemi(type)` et `creerBoss(type)` créent la bonne classe fille à partir du type lu dans le fichier de niveau.
* **Interface `Tireur`** : classe abstraite (fonctions virtuelles pures) que `Monde` implémente. Le boss tire à travers elle (`creerProjectile`, `tirerAnneauTroue`…) sans dépendre de `Monde` : on évite que `Boss` et `Monde` s'incluent l'un l'autre.

### Pas fixe

La simulation avance par pas de **1/120 s** (`PAS_FIXE`). À chaque tour de boucle, le temps écoulé est ajouté à une réserve, et on fait autant de pas que la réserve en contient. Résultat : le jeu va à la même vitesse quel que soit le PC ou le nombre d'images par seconde. La réserve est plafonnée à 0,1 s pour éviter un « rattrapage » énorme après un blocage (déplacement de la fenêtre, point d'arrêt).

### Les sons

* **14 effets** (WAV mono 44,1 kHz), chargés une fois au démarrage ; `enum class Son`, `FICHIERS_SONS` et `VOLUMES_SONS` sont dans **le même ordre**.
* **En jeu** : `Monde` ne connaît pas l'audio. Il remplit à chaque pas une structure `EvenementsMonde` (tir, ennemi touché ou détruit, vie perdue, passage du boss sous 50 %, mort d'un boss). `Partie` lit ces évènements et joue les sons (`jouerSi`).
* **Dans les menus** : `Jeu` ne connaît pas l'audio non plus. Il **demande** un son (`SonMenu` : déplacer, valider, jouer) ; `Application` le lit à chaque tour de boucle et le joue.
* Le tir change de note à chaque balle (gamme pentatonique) ; les sons répétés vite (déplacement dans le menu, projecteurs) repartent du début à chaque appel.

### Les crédits

Les 12 rubriques défilent de bas en haut, en boucle (position = temps × vitesse, modulo la longueur du trajet). Une ligne n'est dessinée que si elle est entièrement dans la zone entre le titre et l'aide.

## 3. Format des fichiers de niveau

Fichiers texte dans `niveaux/`, une instruction par ligne, `#` = commentaire.

| Mot-clé | Paramètres | Rôle |
| --- | --- | --- |
| `TITRE` | texte | nom affiché dans le HUD |
| `VITESSE` | nombre > 0 | vitesse de défilement (px/s) |
| `FIN` | `boss` ou `vagues` | condition de fin du niveau |
| `ENNEMI` | type, distance, entrée (0–7) | une apparition |
| `BOSS` | distance | apparition du boss (obligatoire avec `FIN boss`) |

Les apparitions sont triées par distance (tri **stable** : l'ordre du fichier est gardé à distance égale). Si plusieurs apparitions sont dépassées en une seule mise à jour, une boucle `while` les déclenche toutes, chacune une fois.

**Erreurs** : chaque erreur lève une exception avec le fichier, la ligne et la cause (mot-clé inconnu, type inconnu, distance négative, entrée hors 0–7, `BOSS` en double, `FIN boss` sans `BOSS`…). Le message s'affiche, le jeu revient au menu, et **Jouer** relit le fichier : on peut corriger sans relancer.

## 4. Progression de la difficulté

* **Niveau 1 « La Rue »** : les ennemis arrivent un type à la fois (Droit, puis Oscillant, puis Viseur), avec des vagues espacées ; puis le boss 1.
* **Niveau 2 « Le Concert »** : les trois types mélangés dès la première vague, des Viseurs plus nombreux, des vagues plus serrées ; puis le boss 2, plus complexe (5 attaques).
* **Boss** : la phase 2 (sous 50 %) change les attaques ; sous 25 %, une rage ajoute un motif. Chaque salve est **annoncée** (avertissement) et laisse un passage pour esquiver.

## 5. Réglages modifiés après des tests de jeu

| Réglage | Avant → après | Raison |
| --- | --- | --- |
| `ESPACEMENT_GRILLE` (boss 1) | 112 → 60 | pas assez punitif : la hitbox du joueur était bien trop petite par rapport aux cases de la grille |
| `DUREE_GRILLE` (boss 1) | 2 s → 1 s | avec la grille resserrée, une durée de 2 s n'était plus cohérente |
| `VITESSE_TIR_JOUEUR` | 1000 → 700 | trop rapide pour voir l'animation des notes de musique |
| `ECHELLE_NOTE_ENNEMI` | 1,5 → 2,5 | notes ennemies trop petites pour être lisibles |
| Volumes des sons | tir 0,15, touché 0,03, sons des menus 0,5 à 0,6, les autres 0,8 à 1,0 | le son du tir, joué 12 fois par seconde, couvrait les autres sons |

## 6. Choix techniques

* **Constantes** centralisées dans `constantes.hpp`, sans dépendance à SDL (couleurs en `struct Couleur`) : un en-tête inclus partout doit rester léger.
* **Fonctions de 30 lignes maximum** ; les fonctions outils propres à un fichier sont dans un *namespace anonyme* (visibles uniquement dans ce `.cpp`).
* **Pool de projectiles** : tableau fixe réutilisé, pas de `new` pendant le jeu.
* Niveau 2 : la scène défile **d'un seul bloc** (les objets posés au sol ne doivent pas glisser les uns par rapport aux autres) ; l'arène du boss 2 est fixe.
* Un projectile touche **une seule** cible ; les points d'un ennemi ne sont comptés qu'une fois.

## 7. Mesures de performance

Temps de rendu d'une image (`dessinerEcran` + `SDL_RenderPresent`), moyenne et maximum sur 0,5 s, affiché avec F1. Mesuré sur le PC de Sami (AMD Ryzen 7 5700X3D, NVIDIA GeForce RTX 3070), sans synchronisation verticale.

| Situation | Projectiles | Moyenne | Max |
| --- | --- | --- | --- |
| Niveau 1, accalmie | 0 | 0,23 ms | 1,23 ms |
| Boss 1 phase 1 | — | 0,25 ms | 1,13 ms |
| Boss 1 grille de lasers | 10 | 0,36 ms | 2,31 ms |
| Boss 2 phase 1, grappes | 35 | 0,24 ms | 1,21 ms |
| Boss 2 phase 2 | 56 | 0,22 ms | 1,32 ms |
| Boss 2 phase 2, vague la plus dense | 73 | 0,21 ms | 1,21 ms |

**Analyse** : le budget à 60 images/s est de 16,7 ms ; on en utilise environ 2 %. Le nombre de projectiles ne change pas le temps de façon visible : le coût vient surtout du décor, dessiné à chaque image. Les pics du maximum (jusqu'à \~5 ms, même sur un écran vide) viennent du système (Windows, pilote graphique), pas du jeu.