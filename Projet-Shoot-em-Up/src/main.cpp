#include "affichage.hpp"
#include "constantes.hpp"
#include "monde.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <string>
#include <cstdlib>

int main(int, char **)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window *fenetre = nullptr;
    SDL_Renderer *rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Shoot'em Up", LARGEUR_FENETRE, HAUTEUR_FENETRE, 0,
                                     &fenetre, &rendu))
    {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    const SDL_FRect aireDeJeu{AIRE_X, AIRE_Y, AIRE_LARGEUR, AIRE_HAUTEUR};

    Monde monde;
    float reserve = 0.0f;
    Uint64 precedent = SDL_GetTicksNS();

    bool enCours = true;
    while (enCours)
    {

        SDL_Event evenement;
        while (SDL_PollEvent(&evenement))
        {
            if (evenement.type == SDL_EVENT_QUIT)
            {
                enCours = false;
            }
            if (evenement.type == SDL_EVENT_KEY_DOWN && !evenement.key.repeat &&
                evenement.key.scancode == SDL_SCANCODE_ESCAPE)
            {
                enCours = false;
            }
            // TOUCHE TEMPORAIRE
            if (evenement.type == SDL_EVENT_KEY_DOWN && !evenement.key.repeat &&
                evenement.key.scancode == SDL_SCANCODE_E)
            {
                monde.faireApparaitre(TypeEnnemi::Droit, std::rand() % NOMBRE_COULOIRS);
            }
        }
        if (!enCours)
            break;

        const Uint64 maintenant = SDL_GetTicksNS();
        reserve += std::min((maintenant - precedent) / 1.0e9f, 0.1f);
        precedent = maintenant;

        const bool *touches = SDL_GetKeyboardState(nullptr);
        const float dx = static_cast<float>(touches[SDL_SCANCODE_RIGHT]) -
                         static_cast<float>(touches[SDL_SCANCODE_LEFT]);
        const float dy = static_cast<float>(touches[SDL_SCANCODE_DOWN]) -
                         static_cast<float>(touches[SDL_SCANCODE_UP]);
        const bool focusActif = touches[SDL_SCANCODE_LSHIFT];
        const bool tirActif = touches[SDL_SCANCODE_SPACE];
        Entrees entrees = {dx, dy, focusActif, tirActif};

        while (reserve >= PAS_FIXE)
        {
            monde.mettreAJour(PAS_FIXE, entrees);
            reserve -= PAS_FIXE;
        }

        SDL_SetRenderDrawColor(rendu, 12, 12, 24, 255);
        SDL_RenderClear(rendu);

        SDL_SetRenderDrawColor(rendu, 28, 36, 64, 255);
        SDL_RenderFillRect(rendu, &aireDeJeu);

        SDL_SetRenderDrawColor(rendu, 60, 72, 110, 255);
        for (int couloir = 1; couloir < NOMBRE_COULOIRS; ++couloir)
        {
            const float x = AIRE_X + LARGEUR_COULOIR * static_cast<float>(couloir);
            SDL_RenderLine(rendu, x, AIRE_Y, x, AIRE_Y + AIRE_HAUTEUR);
        }

        dessinerMonde(rendu, monde);

        const std::string texteProjectiles =
            "Projectiles : " + std::to_string(monde.nombreDeProjectilesActifs());
        const std::string texteScore = "Score : " + std::to_string(monde.getScore());

        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderDebugText(rendu, HUD_X, AIRE_Y, texteProjectiles.c_str());
        SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 16, texteScore.c_str());

        SDL_RenderPresent(rendu);
        SDL_Delay(1);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}