#include "constantes.hpp"
#include "joueur.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>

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

    Joueur joueur;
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
            // TEST TEMPORAIRE : H = le joueur reçoit un coup
            if (evenement.type == SDL_EVENT_KEY_DOWN && !evenement.key.repeat &&
                evenement.key.scancode == SDL_SCANCODE_H)
            {
                joueur.recevoirCoup();
                SDL_Log("Coup recu, vies : %d", joueur.getVies());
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

        while (reserve >= PAS_FIXE)
        {
            joueur.mettreAJour(PAS_FIXE, dx, dy, focusActif);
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

                // Le joueur (provisoire : des carrés, le sprite viendra dans affichage.cpp)
        const Vecteur2 positionJoueur = joueur.getPosition();
        const float demiSprite = TAILLE_SPRITE_JOUEUR / 2;

        // Le corps : centré sur la position (coin = centre - demi-taille)
        const SDL_FRect corps{positionJoueur.x - demiSprite,
                              positionJoueur.y - demiSprite, TAILLE_SPRITE_JOUEUR,
                              TAILLE_SPRITE_JOUEUR};
        if (joueur.estInvulnerable())
        {
            SDL_SetRenderDrawColor(rendu, 255, 120, 120,
                                   255); // rouge clair : invulnérable
        }
        else
        {
            SDL_SetRenderDrawColor(rendu, 90, 170, 255, 255); // bleu : normal
        }
        SDL_RenderFillRect(rendu, &corps);

        // La hitbox, seulement en focus : petit carré blanc par-dessus le corps
        if (joueur.estEnFocus())
        {
            const SDL_FRect hitbox{positionJoueur.x - RAYON_HITBOX_JOUEUR,
                                   positionJoueur.y - RAYON_HITBOX_JOUEUR,
                                   2 * RAYON_HITBOX_JOUEUR, 2 * RAYON_HITBOX_JOUEUR};
            SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
            SDL_RenderFillRect(rendu, &hitbox);
        }

        SDL_RenderPresent(rendu);
        SDL_Delay(1);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}