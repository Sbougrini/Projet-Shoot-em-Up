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