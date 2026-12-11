#include "interface.hpp"
#include <string>

void dessinerHUD(SDL_Renderer *rendu, const Monde &monde, const Niveau &niveau,
                 const Declencheur &declencheur)
{
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);

    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y, niveau.titre.c_str());

    const std::string texteScore = "Score : " + std::to_string(monde.getScore());

    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 24, texteScore.c_str());

    const std::string texteVies = "Vies : " + std::to_string(monde.getJoueur().getVies());

    SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 40, texteVies.c_str());

    float distanceFin = 0.0f;

    for (const Apparition &apparition : niveau.apparitions)
    {
        if (apparition.distance > distanceFin)
        {
            distanceFin = apparition.distance;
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
