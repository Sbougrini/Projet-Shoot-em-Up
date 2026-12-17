#include "interface.hpp"
#include <string>

namespace
{
constexpr float TAILLE_LETTRE = 8.0f;           // SDL_RenderDebugText : 8 px par lettre
constexpr float ECHELLE_TEXTE = 2.0f;           // texte normal des menus
constexpr float ECHELLE_TITRE = 4.0f;           // titres
constexpr const char *TITRE_JEU = "MIKU SHOOT"; // à remplacer : sans accents
constexpr Uint8 ALPHA_PANNEAU = 160;
// Couleurs des menus
constexpr SDL_Color COULEUR_TITRE_MENU = {40, 40, 70, 255};       // bleu nuit
constexpr SDL_Color COULEUR_TEXTE_MENU = {70, 70, 100, 255};      // gris-bleu
constexpr SDL_Color COULEUR_SELECTION_MENU = {220, 60, 150, 255}; // rose
constexpr SDL_Color COULEUR_BLANC = {255, 255, 255, 255};
constexpr SDL_Color COULEUR_TURQUOISE = {57, 197, 187, 255};

// Positions du menu
constexpr float Y_TITRE_MENU = 190.0f;
constexpr float Y_CHOIX_MENU = 300.0f;
constexpr float Y_AIDE_MENU = 520.0f;
constexpr float ECHELLE_CHOIX_MENU = 3.0f;

constexpr int NOMBRE_LIGNES_COMMANDES = 4;
constexpr float Y_LIGNES_COMMANDES = 300.0f;
constexpr float ESPACEMENT_COMMANDES = 32.0f;

constexpr int NOMBRE_CREDITS = 8;
constexpr float Y_TITRE_CREDITS = 60.0f;
constexpr float Y_CREDITS = 140.0f;
constexpr float ESPACEMENT_CREDITS = 52.0f;
constexpr float DECALAGE_CONTENU_CREDITS = 14.0f; // le contenu juste sous sa rubrique
constexpr float Y_AIDE_CREDITS = 660.0f;

// Planche Miku_win_lose_.png : 4 cases de 64 x 92 (0-1 joie, 2-3 triste)
constexpr float LARGEUR_CASE_MIKU = 64.0f;
constexpr float HAUTEUR_CASE_MIKU = 92.0f;
constexpr float ECHELLE_MIKU = 2.0f;
constexpr Uint64 DUREE_IMAGE_MIKU = 400; // ms par image de l'animation

// Transition
constexpr float LARGEUR_CASE_PROJECTEUR = 48.0f;
constexpr float HAUTEUR_CASE_PROJECTEUR = 96.0f;
constexpr float ECHELLE_PROJECTEUR = 2.0f;
constexpr float MARGE_PROJECTEURS = 20.0f;
constexpr float ECART_PROJECTEURS = 80.0f;
constexpr int CASES_PROJECTEURS[3] = {0, 1, 5}; // vert d'eau, rose, violet
constexpr double VITESSE_ROTATION_TROU_NOIR = 0.09; // degrés par ms

// Barre de vie du boss, en haut de l'aire de jeu.
// Fonction à part : le "return" ne sort que d'ici, pas de tout le HUD.
void dessinerBarreBoss(SDL_Renderer *rendu, const Boss &boss)
{
    if (!boss.estActif())
    {
        return; // pas de boss : rien à dessiner
    }

    const float largeurBarre = AIRE_LARGEUR - 32;
    // static_cast<float> AVANT la division, sinon division entière = 0
    const float ratio =
        static_cast<float>(boss.getPv()) / static_cast<float>(boss.getPvMax());

    const SDL_FRect cadre{AIRE_X + 16, AIRE_Y + 8, largeurBarre, 8};
    const SDL_FRect rempli{AIRE_X + 16, AIRE_Y + 8, largeurBarre * ratio, 8};

    // Une couleur par phase du boss
    switch (boss.getPhase())
    {
    case PhaseBoss::Entree:
        SDL_SetRenderDrawColor(rendu, 128, 128, 128, 255); // gris : invulnérable
        break;
    case PhaseBoss::Phase1:
        SDL_SetRenderDrawColor(rendu, 57, 197, 187, 255); // turquoise
        break;
    case PhaseBoss::Transition:
    case PhaseBoss::Phase2:
        SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255); // rouge
        break;
    case PhaseBoss::Detruit:
        SDL_SetRenderDrawColor(rendu, 128, 128, 128, 255);
        break;
    }
    SDL_RenderFillRect(rendu, &rempli);

    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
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
                   SDL_Color couleurNormale, SDL_Color couleurSelection)
{
    const float espacement = TAILLE_LETTRE * echelle * 2.0f;

    for (int i = 0; i < nombre; ++i)
    {
        const bool selectionne = (i == choixCourant);
        const std::string ligne = std::string(selectionne ? "> " : "  ") + choix[i];

        const SDL_Color couleur = selectionne ? couleurSelection : couleurNormale;
        SDL_SetRenderDrawColor(rendu, couleur.r, couleur.g, couleur.b, couleur.a);

        ecrireCentre(rendu, ligne, centreX, y + static_cast<float>(i) * espacement,
                     echelle);
    }
}

} // namespace

void dessinerHUD(SDL_Renderer *rendu, const Monde &monde, const Niveau &niveau,
                 const Declencheur &declencheur)
{
    // Panneau sombre derrière le HUD (et les lignes de debug de main, jusqu'à ~AIRE_Y +
    // 156)
    const SDL_FRect panneauHUD{HUD_X - 8.0f, AIRE_Y - 8.0f, HUD_LARGEUR + 16.0f, 200.0f};
    dessinerPanneau(rendu, panneauHUD, ALPHA_PANNEAU);

    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);

    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y, niveau.titre.c_str());

    const std::string texteScore = "Score : " + std::to_string(monde.getScore());

    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 24, texteScore.c_str());

    const std::string texteVies = "Vies : " + std::to_string(monde.getJoueur().getVies());

    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 40, texteVies.c_str());

    dessinerBarreBoss(rendu, monde.getBoss());

    float distanceFin = 0.0f;

    for (const Apparition &apparition : niveau.apparitions)
    {
        if (niveau.distanceBoss > distanceFin)
        {
            distanceFin = niveau.distanceBoss;
        }
    }

    float progression = 1.0f;

    if (distanceFin > 0)
    {
        progression = declencheur.getDistance() / distanceFin;
        if (progression > 1)
        {
            progression = 1;
        }
    }
    const SDL_FRect cadre{HUD_X, AIRE_Y + 64, HUD_LARGEUR, 10};
    const SDL_FRect rempli{HUD_X, AIRE_Y + 64, HUD_LARGEUR * progression, 10};

    SDL_SetRenderDrawColor(rendu, 57, 197, 187, 255);
    SDL_RenderFillRect(rendu, &rempli);
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    SDL_RenderRect(rendu, &cadre);
}

void dessinerMenu(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *fond)
{
    // 1. Le fond sur toute la fenêtre (nullptr = toute la cible)
    SDL_RenderTexture(rendu, fond, nullptr, nullptr);

    const float centreX = LARGEUR_FENETRE / 2.0f;

    // 2. Le titre, en sombre directement sur le fond clair
    SDL_SetRenderDrawColor(rendu, COULEUR_TITRE_MENU.r, COULEUR_TITRE_MENU.g,
                           COULEUR_TITRE_MENU.b, COULEUR_TITRE_MENU.a);
    ecrireCentre(rendu, TITRE_JEU, centreX, Y_TITRE_MENU, ECHELLE_TITRE);

    // 3. Les choix (l'ordre doit correspondre aux case 0..3 de gererTouche)
    const char *const choix[NOMBRE_CHOIX_MENU] = {"Jouer", "Commandes", "Credits",
                                                  "Quitter"};
    dessinerChoix(rendu, choix, NOMBRE_CHOIX_MENU, jeu.getChoixMenu(), centreX,
                  Y_CHOIX_MENU, ECHELLE_CHOIX_MENU, COULEUR_TEXTE_MENU,
                  COULEUR_SELECTION_MENU);

    // 4. L'aide, en petit sous les choix
    SDL_SetRenderDrawColor(rendu, COULEUR_TEXTE_MENU.r, COULEUR_TEXTE_MENU.g,
                           COULEUR_TEXTE_MENU.b, COULEUR_TEXTE_MENU.a);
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
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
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
    SDL_SetRenderDrawColor(rendu, COULEUR_TITRE_MENU.r, COULEUR_TITRE_MENU.g,
                           COULEUR_TITRE_MENU.b, COULEUR_TITRE_MENU.a);
    ecrireCentre(rendu, "COMMANDES", centreX, Y_TITRE_MENU, ECHELLE_TITRE);

    // Toutes les lignes font 25 caractères : police à chasse fixe, donc les deux
    // colonnes s'alignent toutes seules une fois centrées
    const char *const lignes[NOMBRE_LIGNES_COMMANDES] = {
        "Fleches      Se deplacer ", "Maj gauche   Focus (lent)",
        "Espace       Tirer       ", "Echap / P    Pause       "};

    SDL_SetRenderDrawColor(rendu, COULEUR_TEXTE_MENU.r, COULEUR_TEXTE_MENU.g,
                           COULEUR_TEXTE_MENU.b, COULEUR_TEXTE_MENU.a);
    for (int i = 0; i < NOMBRE_LIGNES_COMMANDES; ++i)
    {
        ecrireCentre(rendu, lignes[i], centreX,
                     Y_LIGNES_COMMANDES + static_cast<float>(i) * ESPACEMENT_COMMANDES,
                     ECHELLE_TEXTE);
    }

    // Aide
    ecrireCentre(rendu, "Echap : retour", centreX, Y_AIDE_MENU, 1.0f);
}

void dessinerCredits(SDL_Renderer *rendu, SDL_Texture *fond)
{
    SDL_RenderTexture(rendu, fond, nullptr, nullptr);

    const float centreX = LARGEUR_FENETRE / 2.0f;

    // Titre
    SDL_SetRenderDrawColor(rendu, COULEUR_TITRE_MENU.r, COULEUR_TITRE_MENU.g,
                           COULEUR_TITRE_MENU.b, COULEUR_TITRE_MENU.a);
    ecrireCentre(rendu, "CREDITS", centreX, Y_TITRE_CREDITS, ECHELLE_TITRE);

    // Rubriques et contenus : même indice = même crédit (SANS accents : debug text ASCII)
    const char *const rubriques[NOMBRE_CREDITS] = {
        "DEVELOPPEMENT", "PHOTOS DES VISAGES", "DECOUPAGE DES SPRITES",
        "HATSUNE MIKU",  "PLANETES",           "FONDS",
        "LASER",         "SONS ET VOIX"};
    const char *const contenus[NOMBRE_CREDITS] = {
        "Sami Bougrini et Astor",    "Rayan, Nathan, Andy, Gilio, Benjamin",
        "Maxime (Miku et notes)",    "(c) Crypton Future Media, INC. - piapro.net",
        "Helianthus Games",          "(c) SEGA / (c) Colorful Palette / (c) Crypton",
        "arctusdracon (DeviantArt)", "crees avec Hatsune Miku V6 (VOCALOID)"};

    for (int i = 0; i < NOMBRE_CREDITS; ++i)
    {
        const float y = Y_CREDITS + static_cast<float>(i) * ESPACEMENT_CREDITS;

        // La rubrique, petite et en rose
        SDL_SetRenderDrawColor(rendu, COULEUR_SELECTION_MENU.r, COULEUR_SELECTION_MENU.g,
                               COULEUR_SELECTION_MENU.b, COULEUR_SELECTION_MENU.a);
        ecrireCentre(rendu, rubriques[i], centreX, y, 1.0f);

        // Le contenu, juste en dessous, plus grand
        SDL_SetRenderDrawColor(rendu, COULEUR_TEXTE_MENU.r, COULEUR_TEXTE_MENU.g,
                               COULEUR_TEXTE_MENU.b, COULEUR_TEXTE_MENU.a);
        ecrireCentre(rendu, contenus[i], centreX, y + DECALAGE_CONTENU_CREDITS,
                     ECHELLE_TEXTE);
    }

    // Aide, tout en bas (l'écran est plein)
    ecrireCentre(rendu, "Echap : retour", centreX, Y_AIDE_CREDITS, 1.0f);
}

void dessinerFinDePartie(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *miku)
{
    // 1. Voile sombre sur toute la fenêtre : la partie figée reste visible dessous
    const SDL_FRect voile{0.0f, 0.0f, static_cast<float>(LARGEUR_FENETRE),
                          static_cast<float>(HAUTEUR_FENETRE)};
    dessinerPanneau(rendu, voile, ALPHA_PANNEAU);

    const bool victoire = (jeu.getEcran() == Ecran::Victoire);
    const float centreX = AIRE_X + AIRE_LARGEUR / 2;
    const float centreY = AIRE_Y + AIRE_HAUTEUR / 2;

    // 2. Le titre : turquoise si victoire, rose si défaite
    const SDL_Color couleurTitre = victoire ? COULEUR_TURQUOISE : COULEUR_SELECTION_MENU;
    SDL_SetRenderDrawColor(rendu, couleurTitre.r, couleurTitre.g, couleurTitre.b,
                           couleurTitre.a);
    ecrireCentre(rendu, victoire ? "VICTOIRE !" : "PERDU", centreX, centreY - 200.0f,
                 ECHELLE_TITRE);

    // 3. Miku : alterne 2 images (joie : cases 0-1, triste : cases 2-3).
    //    SDL_GetTicks = horloge réelle : l'animation tourne même si le jeu est figé
    const Uint64 premiereCase = victoire ? 0 : 2;
    const Uint64 caseActuelle = premiereCase + (SDL_GetTicks() / DUREE_IMAGE_MIKU) % 2;
    const SDL_FRect source{static_cast<float>(caseActuelle) * LARGEUR_CASE_MIKU, 0.0f,
                           LARGEUR_CASE_MIKU, HAUTEUR_CASE_MIKU};
    const float largeurMiku = LARGEUR_CASE_MIKU * ECHELLE_MIKU;
    const float hauteurMiku = HAUTEUR_CASE_MIKU * ECHELLE_MIKU;
    const SDL_FRect destination{centreX - largeurMiku / 2, centreY - 150.0f, largeurMiku,
                                hauteurMiku};
    SDL_RenderTexture(rendu, miku, &source, &destination);

    // 4. Le score final, sous Miku
    SDL_SetRenderDrawColor(rendu, COULEUR_BLANC.r, COULEUR_BLANC.g, COULEUR_BLANC.b,
                           COULEUR_BLANC.a);
    ecrireCentre(rendu, "Score : " + std::to_string(jeu.getScoreFinal()), centreX,
                 centreY + 60.0f, ECHELLE_TEXTE);

    // 5. L'aide
    ecrireCentre(rendu, "Entree : menu", centreX, centreY + 120.0f, 1.0f);
}

void dessinerTransition(SDL_Renderer *rendu, const Transition &transition,
                        SDL_Texture *joueur, SDL_Texture *trouNoir, SDL_Texture *projecteurs)
{
    const SDL_Rect zone{static_cast<int>(AIRE_X), static_cast<int>(AIRE_Y),
                        static_cast<int>(AIRE_LARGEUR), static_cast<int>(AIRE_HAUTEUR)};
    SDL_SetRenderClipRect(rendu, &zone);

    const float centreX = AIRE_X + AIRE_LARGEUR / 2;
    const PhaseTransition phase = transition.getPhase();
    const bool avantLeNoir = !transition.estSurScene();

    // Trou noir, qui tourne sur lui-même
    if (avantLeNoir)
    {
        const SDL_FRect destinationTrouNoir{centreX - TAILLE_TROU_NOIR / 2,
                                            transition.getYTrouNoir() - TAILLE_TROU_NOIR / 2,
                                            TAILLE_TROU_NOIR, TAILLE_TROU_NOIR};
        const double angle = static_cast<double>(SDL_GetTicks()) * VITESSE_ROTATION_TROU_NOIR;
        SDL_RenderTextureRotated(rendu, trouNoir, nullptr, &destinationTrouNoir, angle, nullptr,
                                 SDL_FLIP_NONE);
    }

    // Miku (pose de face, à l'échelle de la transition)
    const Vecteur2 positionMiku = transition.getPositionMiku();
    const float echelle = ECHELLE_SPRITE_JOUEUR * transition.getEchelleMiku();
    const SDL_FRect sourceMiku{0.0f, 0.0f, LARGEUR_CASE_JOUEUR, HAUTEUR_CASE_JOUEUR};
    const SDL_FRect destinationMiku{
        positionMiku.x - LARGEUR_CASE_JOUEUR * echelle / 2 + DECALAGE_X_POSE_DROITE * echelle / 2,
        positionMiku.y - HAUTEUR_CASE_JOUEUR * echelle / 2 + 4.0f * echelle,
        LARGEUR_CASE_JOUEUR * echelle, HAUTEUR_CASE_JOUEUR * echelle};
    if (avantLeNoir)
    {
        SDL_RenderTexture(rendu, joueur, &sourceMiku, &destinationMiku);
    }

    // Voile noir
    const SDL_FRect aire{AIRE_X, AIRE_Y, AIRE_LARGEUR, AIRE_HAUTEUR};
    dessinerPanneau(rendu, aire, static_cast<Uint8>(255.0f * transition.getAlphaNoir()));

    // Projecteurs : une paire par étape, des bords vers le centre
    const float largeur = LARGEUR_CASE_PROJECTEUR * ECHELLE_PROJECTEUR;
    const float hauteur = HAUTEUR_CASE_PROJECTEUR * ECHELLE_PROJECTEUR;
    for (int i = 0; i < transition.getProjecteursAllumes(); ++i)
    {
        const SDL_FRect source{static_cast<float>(CASES_PROJECTEURS[i]) * LARGEUR_CASE_PROJECTEUR,
                               0.0f, LARGEUR_CASE_PROJECTEUR, HAUTEUR_CASE_PROJECTEUR};
        const float y = AIRE_Y + AIRE_HAUTEUR - hauteur;
        const float decalage = MARGE_PROJECTEURS + static_cast<float>(i) * ECART_PROJECTEURS;
        const SDL_FRect gauche{AIRE_X + decalage, y, largeur, hauteur};
        const SDL_FRect droite{AIRE_X + AIRE_LARGEUR - decalage - largeur, y, largeur, hauteur};
        SDL_RenderTexture(rendu, projecteurs, &source, &gauche);
        SDL_RenderTextureRotated(rendu, projecteurs, &source, &droite, 0.0, nullptr,
                                 SDL_FLIP_HORIZONTAL);
    }

    // Miku arrive par le bas, devant le voile
    if (phase == PhaseTransition::ArriveeMiku)
    {
        SDL_RenderTexture(rendu, joueur, &sourceMiku, &destinationMiku);
    }

    SDL_SetRenderClipRect(rendu, nullptr);
}
