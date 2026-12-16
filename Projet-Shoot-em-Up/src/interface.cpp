#include "interface.hpp"
#include <string>

namespace
{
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
} // namespace

void dessinerHUD(SDL_Renderer *rendu, const Monde &monde, const Niveau &niveau,
                 const Declencheur &declencheur)
{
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

