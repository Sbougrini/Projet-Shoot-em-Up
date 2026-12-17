#include "evenements.hpp"
#include <SDL3/SDL.h>

bool gererEvenements(Jeu &jeu, bool &afficherDebug)
{
    SDL_Event evenement;
    while (SDL_PollEvent(&evenement))
    {
        if (evenement.type == SDL_EVENT_QUIT)
        {
            return false;
        }
        if (evenement.type == SDL_EVENT_KEY_DOWN && !evenement.key.repeat)
        {
            jeu.gererTouche(evenement.key.scancode);
            if (evenement.key.scancode == SDL_SCANCODE_F1)
            {
                afficherDebug = !afficherDebug;
            }
        }
    }
    return !jeu.doitQuitter();
}

Entrees lireEntrees()
{
    const bool *touches = SDL_GetKeyboardState(nullptr);
    const float dx = static_cast<float>(touches[SDL_SCANCODE_RIGHT]) -
                     static_cast<float>(touches[SDL_SCANCODE_LEFT]);
    const float dy = static_cast<float>(touches[SDL_SCANCODE_DOWN]) -
                     static_cast<float>(touches[SDL_SCANCODE_UP]);
    return {dx, dy, touches[SDL_SCANCODE_LSHIFT], touches[SDL_SCANCODE_SPACE]};
}
