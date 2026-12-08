#include "constantes.hpp"
#include "monde.hpp"
#include "niveau.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <exception>
#include <string>
#include <vector>

int main(int, char **)
{
    std::vector<std::string> niveau;

    try
    {
        niveau = LireFichier("Niveaux 1.txt");
    }
    catch (const std::exception& erreur)
    {
        SDL_Log("chargement du niveau : %s", erreur.what());
        return 1;
    }
    SDL_Log("niveau charge : %d lignes", static_cast<int>(niveau.size()));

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

         // Les projectiles actifs : petits carrés jaunes centrés sur leur position
        SDL_SetRenderDrawColor(rendu, 255, 230, 90, 255);
        for (const Projectile &projectile : monde.getProjectiles())
        {
            if (!projectile.actif)
            {
                continue;
            }
            const SDL_FRect carre{projectile.position.x - projectile.rayon,
                                  projectile.position.y - projectile.rayon,
                                  2 * projectile.rayon, 2 * projectile.rayon};
            SDL_RenderFillRect(rendu, &carre);
        }

        // Le joueur (provisoire : des carrés, le sprite viendra dans affichage.cpp)
        const Joueur &joueur = monde.getJoueur();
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

        const std::string texteDebug =
            "Projectiles : " + std::to_string(monde.nombreDeProjectilesActifs());
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderDebugText(rendu, HUD_X, AIRE_Y, texteDebug.c_str());

        SDL_RenderPresent(rendu);
        SDL_Delay(1);
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}