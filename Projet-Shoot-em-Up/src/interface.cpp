#include "interface.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace
{
// Barre de vie du boss, en haut de l'aire de jeu.
// Fonction à part : le "return" ne sort que d'ici, pas de tout le HUD.
// Couleur de dessin
void utiliserCouleur(SDL_Renderer *rendu, Couleur couleur)
{
    SDL_SetRenderDrawColor(rendu, couleur.r, couleur.g, couleur.b, couleur.a);
}

// Couleur de la barre du boss : grise (invulnérable), turquoise, puis rouge
Couleur couleurPhase(PhaseBoss phase)
{
    switch (phase)
    {
    case PhaseBoss::Phase1:
        return COULEUR_TURQUOISE;
    case PhaseBoss::Transition:
    case PhaseBoss::Phase2:
        return COULEUR_ROUGE;
    case PhaseBoss::Entree:
    case PhaseBoss::Detruit:
        break;
    }
    return COULEUR_GRIS;
}

// Barre de vie du boss, en haut de l'aire, dès son entrée
void dessinerBarreBoss(SDL_Renderer *rendu, const Boss &boss)
{
    if (!boss.estActif())
    {
        return;
    }
    const float largeurBarre = AIRE_LARGEUR - 32;
    // static_cast<float> AVANT la division, sinon division entière = 0
    const float ratio =
        static_cast<float>(boss.getPv()) / static_cast<float>(boss.getPvMax());
    const SDL_FRect cadre{AIRE_X + 16, AIRE_Y + 8, largeurBarre, 8};
    const SDL_FRect rempli{AIRE_X + 16, AIRE_Y + 8, largeurBarre * ratio, 8};
    utiliserCouleur(rendu, couleurPhase(boss.getPhase()));
    SDL_RenderFillRect(rendu, &rempli);
    utiliserCouleur(rendu, COULEUR_BLANC);
    SDL_RenderRect(rendu, &cadre);
    SDL_RenderDebugText(rendu, AIRE_X + 16, AIRE_Y + 20, "BOSS");
}

// Écrit un texte centré horizontalement sur centreX, agrandi "echelle" fois
// La couleur est choisie AVANT l'appel
void ecrireCentre(SDL_Renderer *rendu, const std::string &texte, float centreX, float y,
                  float echelle)
{
    const float largeur = static_cast<float>(texte.size()) * TAILLE_LETTRE * echelle;

    // Le zoom multiplie AUSSI les coordonnées : on divise x et y par l'échelle
    SDL_SetRenderScale(rendu, echelle, echelle);
    SDL_RenderDebugText(rendu, (centreX - largeur / 2) / echelle, y / echelle,
                        texte.c_str());
    SDL_SetRenderScale(rendu, 1.0f, 1.0f); // toujours remettre l'échelle normale
}

// Rectangle noir semi-transparent (voile de pause, fond des menus)
void dessinerPanneau(SDL_Renderer *rendu, const SDL_FRect &rectangle, Uint8 alpha)
{
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(rendu, 0, 0, 0, alpha);
    SDL_RenderFillRect(rendu, &rectangle);
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
}

// Liste verticale de choix : le choix courant a une flèche et sa propre couleur.
// L'espacement suit l'échelle : une ligne de texte + une demi-ligne de vide.
void dessinerChoix(SDL_Renderer *rendu, const char *const choix[], int nombre,
                   int choixCourant, float centreX, float y, float echelle,
                   Couleur couleurNormale, Couleur couleurSelection)
{
    const float espacement = TAILLE_LETTRE * echelle * 2.0f;

    for (int i = 0; i < nombre; ++i)
    {
        const bool selectionne = (i == choixCourant);
        const std::string ligne = std::string(selectionne ? "> " : "  ") + choix[i];

        const Couleur couleur = selectionne ? couleurSelection : couleurNormale;
        utiliserCouleur(rendu, couleur);

        ecrireCentre(rendu, ligne, centreX, y + static_cast<float>(i) * espacement,
                     echelle);
    }
}

// Miku joyeuse (cases 0-1) ou triste (cases 2-3), animée avec l'horloge réelle
void dessinerMikuFin(SDL_Renderer *rendu, SDL_Texture *miku, bool victoire)
{
    const Uint64 premiereCase = victoire ? 0 : 2;
    const Uint64 caseActuelle = premiereCase + (SDL_GetTicks() / DUREE_IMAGE_MIKU) % 2;
    const SDL_FRect source{static_cast<float>(caseActuelle) * LARGEUR_CASE_MIKU, 0.0f,
                           LARGEUR_CASE_MIKU, HAUTEUR_CASE_MIKU};
    const float largeur = LARGEUR_CASE_MIKU * ECHELLE_MIKU;
    const float hauteur = HAUTEUR_CASE_MIKU * ECHELLE_MIKU;
    const SDL_FRect destination{CENTRE_AIRE_X - largeur / 2, CENTRE_AIRE_Y - 150.0f,
                                largeur, hauteur};
    SDL_RenderTexture(rendu, miku, &source, &destination);
}

// Barre de progression : jusqu'au dernier ennemi ou jusqu'au boss
void dessinerProgression(SDL_Renderer *rendu, const Niveau &niveau,
                         const Declencheur &declencheur)
{
    float distanceFin = niveau.distanceBoss;
    for (const Apparition &apparition : niveau.apparitions)
    {
        distanceFin = std::max(distanceFin, apparition.distance);
    }
    const float progression =
        distanceFin > 0 ? std::min(declencheur.getDistance() / distanceFin, 1.0f) : 1.0f;
    const SDL_FRect cadre{HUD_X, AIRE_Y + 64, HUD_LARGEUR, 10};
    const SDL_FRect rempli{HUD_X, AIRE_Y + 64, HUD_LARGEUR * progression, 10};
    utiliserCouleur(rendu, COULEUR_TURQUOISE);
    SDL_RenderFillRect(rendu, &rempli);
    utiliserCouleur(rendu, COULEUR_BLANC);
    SDL_RenderRect(rendu, &cadre);
}

// Le trou noir, qui tourne sur lui-même
void dessinerTrouNoir(SDL_Renderer *rendu, SDL_Texture *trouNoir, float y)
{
    const SDL_FRect destination{CENTRE_AIRE_X - TAILLE_TROU_NOIR / 2,
                                y - TAILLE_TROU_NOIR / 2, TAILLE_TROU_NOIR,
                                TAILLE_TROU_NOIR};
    const double angle = static_cast<double>(SDL_GetTicks()) * VITESSE_ROTATION_TROU_NOIR;
    SDL_RenderTextureRotated(rendu, trouNoir, nullptr, &destination, angle, nullptr,
                             SDL_FLIP_NONE);
}

// Miku de face, à l'échelle de la cinématique
void dessinerMikuTransition(SDL_Renderer *rendu, SDL_Texture *joueur,
                            const Transition &transition)
{
    const Vecteur2 position = transition.getPositionMiku();
    const float echelle = ECHELLE_SPRITE_JOUEUR * transition.getEchelleMiku();
    const SDL_FRect source{0.0f, 0.0f, LARGEUR_CASE_JOUEUR, HAUTEUR_CASE_JOUEUR};
    const SDL_FRect destination{
        position.x - LARGEUR_CASE_JOUEUR * echelle / 2 +
            DECALAGE_X_POSE_DROITE * echelle / 2,
        position.y - HAUTEUR_CASE_JOUEUR * echelle / 2 + 4.0f * echelle,
        LARGEUR_CASE_JOUEUR * echelle, HAUTEUR_CASE_JOUEUR * echelle};
    SDL_RenderTexture(rendu, joueur, &source, &destination);
}

// Projecteurs : une paire par étape, des bords vers le centre
void dessinerProjecteurs(SDL_Renderer *rendu, SDL_Texture *projecteurs, int allumes)
{
    const float largeur = LARGEUR_CASE_PROJECTEUR * ECHELLE_PROJECTEUR;
    const float hauteur = HAUTEUR_CASE_PROJECTEUR * ECHELLE_PROJECTEUR;
    const float y = AIRE_Y + AIRE_HAUTEUR - hauteur;
    for (int i = 0; i < allumes; ++i)
    {
        const SDL_FRect source{static_cast<float>(CASES_PROJECTEURS[i]) *
                                   LARGEUR_CASE_PROJECTEUR,
                               0.0f, LARGEUR_CASE_PROJECTEUR, HAUTEUR_CASE_PROJECTEUR};
        const float decalage =
            MARGE_PROJECTEURS + static_cast<float>(i) * ECART_PROJECTEURS;
        const SDL_FRect gauche{AIRE_X + decalage, y, largeur, hauteur};
        const SDL_FRect droite{AIRE_X + AIRE_LARGEUR - decalage - largeur, y, largeur,
                               hauteur};
        SDL_RenderTexture(rendu, projecteurs, &source, &gauche);
        SDL_RenderTextureRotated(rendu, projecteurs, &source, &droite, 0.0, nullptr,
                                 SDL_FLIP_HORIZONTAL);
    }
}

// Les rubriques et leur contenu, à partir de yDepart
void dessinerListeCredits(SDL_Renderer *rendu, float centreX, float yDepart)
{
    for (int i = 0; i < NOMBRE_CREDITS; ++i)
    {
        const float y = yDepart + static_cast<float>(i) * ESPACEMENT_CREDITS;
        if (y < Y_HAUT_CREDITS || y + HAUTEUR_LIGNE_CREDITS > Y_BAS_CREDITS)
        {
            continue; // hors de la zone : pas dessinée
        }
        utiliserCouleur(rendu, COULEUR_SELECTION_MENU);
        ecrireCentre(rendu, RUBRIQUES_CREDITS[i], centreX, y, 1.0f);
        utiliserCouleur(rendu, COULEUR_TEXTE_MENU);
        ecrireCentre(rendu, CONTENUS_CREDITS[i], centreX, y + DECALAGE_CONTENU_CREDITS,
                     ECHELLE_TEXTE);
    }
}

} // namespace

void dessinerHUD(SDL_Renderer *rendu, const Monde &monde, const Niveau &niveau,
                 const Declencheur &declencheur)
{
    // Panneau sombre derrière le HUD (et les lignes de debug)
    const SDL_FRect panneauHUD{HUD_X - 8.0f, AIRE_Y - 8.0f, HUD_LARGEUR + 16.0f, 200.0f};
    dessinerPanneau(rendu, panneauHUD, ALPHA_PANNEAU);

    const std::string score = "Score : " + std::to_string(monde.getScore());
    const std::string vies = "Vies : " + std::to_string(monde.getJoueur().getVies());
    utiliserCouleur(rendu, COULEUR_BLANC);
    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y, niveau.titre.c_str());
    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 24, score.c_str());
    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 40, vies.c_str());

    dessinerBarreBoss(rendu, monde.getBoss());
    dessinerProgression(rendu, niveau, declencheur);
}

void dessinerMenu(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *fond)
{
    // 1. Le fond sur toute la fenêtre (nullptr = toute la cible)
    SDL_RenderTexture(rendu, fond, nullptr, nullptr);

    const float centreX = LARGEUR_FENETRE / 2.0f;

    // 2. Le titre, en sombre directement sur le fond clair
    utiliserCouleur(rendu, COULEUR_TITRE_MENU);
    ecrireCentre(rendu, TITRE_JEU, centreX, Y_TITRE_MENU, ECHELLE_TITRE);

    // 3. Les choix (l'ordre doit correspondre aux case 0..3 de gererTouche)
    const char *const choix[NOMBRE_CHOIX_MENU] = {"Jouer", "Commandes", "Credits",
                                                  "Quitter"};
    dessinerChoix(rendu, choix, NOMBRE_CHOIX_MENU, jeu.getChoixMenu(), centreX,
                  Y_CHOIX_MENU, ECHELLE_CHOIX_MENU, COULEUR_TEXTE_MENU,
                  COULEUR_SELECTION_MENU);

    // 4. L'aide, en petit sous les choix
    utiliserCouleur(rendu, COULEUR_TEXTE_MENU);
    ecrireCentre(rendu, "Haut/Bas : choisir   Espace : valider", centreX, Y_AIDE_MENU,
                 1.0f);
}

void dessinerPause(SDL_Renderer *rendu, const Jeu &jeu)
{
    const SDL_FRect voile{0.0f, 0.0f, static_cast<float>(LARGEUR_FENETRE),
                          static_cast<float>(HAUTEUR_FENETRE)};
    dessinerPanneau(rendu, voile, ALPHA_PANNEAU);

    const float centreX = AIRE_X + AIRE_LARGEUR / 2;
    const float centreY = AIRE_Y + AIRE_HAUTEUR / 2;
    utiliserCouleur(rendu, COULEUR_BLANC);
    ecrireCentre(rendu, "PAUSE", centreX, centreY - 80.0f, ECHELLE_TITRE);

    const char *const choix[NOMBRE_CHOIX_PAUSE] = {"Continuer", "Retour au menu"};
    dessinerChoix(rendu, choix, NOMBRE_CHOIX_PAUSE, jeu.getChoixPause(), centreX, centreY,
                  ECHELLE_TEXTE, COULEUR_BLANC, COULEUR_TURQUOISE);
}

void dessinerCommandes(SDL_Renderer *rendu, SDL_Texture *fond)
{
    SDL_RenderTexture(rendu, fond, nullptr, nullptr);

    const float centreX = LARGEUR_FENETRE / 2.0f;

    // Titre
    utiliserCouleur(rendu, COULEUR_TITRE_MENU);
    ecrireCentre(rendu, "COMMANDES", centreX, Y_TITRE_MENU, ECHELLE_TITRE);

    // Toutes les lignes font 25 caractères : police à chasse fixe, donc les deux
    // colonnes s'alignent toutes seules une fois centrées
    const char *const lignes[NOMBRE_LIGNES_COMMANDES] = {
        "Fleches      Se deplacer ", "Maj gauche   Focus (lent)",
        "Espace       Tirer       ", "Echap        Pause       "};

    utiliserCouleur(rendu, COULEUR_TEXTE_MENU);
    for (int i = 0; i < NOMBRE_LIGNES_COMMANDES; ++i)
    {
        ecrireCentre(rendu, lignes[i], centreX,
                     Y_LIGNES_COMMANDES + static_cast<float>(i) * ESPACEMENT_COMMANDES,
                     ECHELLE_TEXTE);
    }

    // Aide
    ecrireCentre(rendu, "Echap : retour", centreX, Y_AIDE_MENU, 1.0f);
}

void dessinerCredits(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *fond)
{
    SDL_RenderTexture(rendu, fond, nullptr, nullptr);

    const float centreX = LARGEUR_FENETRE / 2.0f;

    // Titre et aide, fixes
    utiliserCouleur(rendu, COULEUR_TITRE_MENU);
    ecrireCentre(rendu, "CREDITS", centreX, Y_TITRE_CREDITS, ECHELLE_TITRE);
    utiliserCouleur(rendu, COULEUR_TEXTE_MENU);
    ecrireCentre(rendu, "Echap : retour", centreX, Y_AIDE_CREDITS, 1.0f);

    // La liste défile de bas en haut, en boucle, dans sa zone
    const float secondes =
        static_cast<float>(SDL_GetTicks() - jeu.getDebutCredits()) / 1000.0f;
    const float hauteurZone = Y_BAS_CREDITS - Y_HAUT_CREDITS;
    const float parcours = hauteurZone + NOMBRE_CREDITS * ESPACEMENT_CREDITS;
    const float yDepart = Y_BAS_CREDITS - std::fmod(secondes * VITESSE_CREDITS, parcours);
    dessinerListeCredits(rendu, centreX, yDepart);
}

// Fin de partie (Victoire ou Defaite) : voile, titre, Miku animée, score, Rejouer / Menu
void dessinerFinDePartie(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *miku)
{
    const SDL_FRect voile{0.0f, 0.0f, static_cast<float>(LARGEUR_FENETRE),
                          static_cast<float>(HAUTEUR_FENETRE)};
    dessinerPanneau(rendu, voile, ALPHA_PANNEAU);

    const bool victoire = (jeu.getEcran() == Ecran::Victoire);
    utiliserCouleur(rendu, victoire ? COULEUR_TURQUOISE : COULEUR_SELECTION_MENU);
    ecrireCentre(rendu, victoire ? "VICTOIRE !" : "PERDU", CENTRE_AIRE_X,
                 CENTRE_AIRE_Y - 200.0f, ECHELLE_TITRE);
    dessinerMikuFin(rendu, miku, victoire);

    utiliserCouleur(rendu, COULEUR_BLANC);
    ecrireCentre(rendu, "Score : " + std::to_string(jeu.getScoreFinal()), CENTRE_AIRE_X,
                 CENTRE_AIRE_Y + 60.0f, ECHELLE_TEXTE);
    const char *const choix[NOMBRE_CHOIX_FIN] = {"Rejouer", "Menu"};
    dessinerChoix(rendu, choix, NOMBRE_CHOIX_FIN, jeu.getChoixFin(), CENTRE_AIRE_X,
                  CENTRE_AIRE_Y + 110.0f, ECHELLE_TEXTE, COULEUR_BLANC,
                  COULEUR_TURQUOISE);
    utiliserCouleur(rendu, COULEUR_BLANC);
    ecrireCentre(rendu, "Haut/Bas : choisir   Espace : valider", CENTRE_AIRE_X,
                 CENTRE_AIRE_Y + 190.0f, 1.0f);
}

void dessinerTransition(SDL_Renderer *rendu, const Transition &transition,
                        SDL_Texture *joueur, SDL_Texture *trouNoir,
                        SDL_Texture *projecteurs)
{
    const SDL_Rect zone{static_cast<int>(AIRE_X), static_cast<int>(AIRE_Y),
                        static_cast<int>(AIRE_LARGEUR), static_cast<int>(AIRE_HAUTEUR)};
    SDL_SetRenderClipRect(rendu, &zone);

    // Avant le noir : le trou noir et Miku aspirée
    if (!transition.estSurScene())
    {
        dessinerTrouNoir(rendu, trouNoir, transition.getYTrouNoir());
        dessinerMikuTransition(rendu, joueur, transition);
    }
    const SDL_FRect aire{AIRE_X, AIRE_Y, AIRE_LARGEUR, AIRE_HAUTEUR};
    dessinerPanneau(rendu, aire, static_cast<Uint8>(255.0f * transition.getAlphaNoir()));
    dessinerProjecteurs(rendu, projecteurs, transition.getProjecteursAllumes());

    // Miku arrive par le bas, devant le voile
    if (transition.getPhase() == PhaseTransition::ArriveeMiku)
    {
        dessinerMikuTransition(rendu, joueur, transition);
    }
    SDL_SetRenderClipRect(rendu, nullptr);
}

void dessinerDebug(SDL_Renderer *rendu, const Monde &monde,
                   const Declencheur &declencheur)
{
    const float distanceProchaine = declencheur.getDistanceProchaine();
    const std::string lignes[] = {
        "Projectiles : " + std::to_string(monde.nombreDeProjectilesActifs()),
        "Distance : " + std::to_string(static_cast<int>(declencheur.getDistance())),
        "Ennemis : " + std::to_string(monde.getEnnemis().size()),
        distanceProchaine >= 0.0f
            ? "Prochaine : " + std::to_string(static_cast<int>(distanceProchaine))
            : "Prochaine : aucune"};

    utiliserCouleur(rendu, COULEUR_BLANC);
    float y = AIRE_Y + 100;
    for (const std::string &ligne : lignes)
    {
        SDL_RenderDebugText(rendu, HUD_X, y, ligne.c_str());
        y += 16;
    }
}

// Temps de rendu (debug F1) : en haut à gauche de la fenêtre
void dessinerTempsRendu(SDL_Renderer *rendu, float moyenneMs, float maxMs)
{
    char ligneMoyenne[32];
    char ligneMax[32];
    std::snprintf(ligneMoyenne, sizeof(ligneMoyenne), "Rendu moy : %.2f ms", moyenneMs);
    std::snprintf(ligneMax, sizeof(ligneMax), "Rendu max : %.2f ms", maxMs);

    utiliserCouleur(rendu, COULEUR_BLANC);
    SDL_RenderDebugText(rendu, 8, 8, ligneMoyenne);
    SDL_RenderDebugText(rendu, 8, 24, ligneMax);
}

void dessinerEcran(SDL_Renderer *rendu, const Ressources &ressources, const Jeu &jeu,
                   const Partie &partie, bool afficherDebug)
{
    SDL_SetRenderDrawColor(rendu, 12, 12, 24, 255);
    SDL_RenderClear(rendu);

    const Ecran ecran = jeu.getEcran();
    switch (ecran)
    {
    case Ecran::Menu:
        dessinerMenu(rendu, jeu, ressources.fondMenu);
        break;
    case Ecran::Commandes:
        dessinerCommandes(rendu, ressources.fondMenu);
        break;
    case Ecran::Credits:
        dessinerCredits(rendu, jeu, ressources.fondMenu);
        break;
    case Ecran::Jeu:
    case Ecran::Transition:
        partie.dessiner(rendu, ressources, ecran, afficherDebug);
        break;
    case Ecran::Pause:
        partie.dessiner(rendu, ressources, ecran, afficherDebug);
        dessinerPause(rendu, jeu);
        break;
    case Ecran::Victoire:
    case Ecran::Defaite:
        partie.dessiner(rendu, ressources, ecran, afficherDebug);
        dessinerFinDePartie(rendu, jeu, ressources.miku);
        break;
    }
}
