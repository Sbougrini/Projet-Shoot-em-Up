#include "champEtoiles.hpp"
#include "constantes.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{

float auHasard(float min, float max)
{
    const float t = static_cast<float>(std::rand()) / RAND_MAX;
    return min + (max - min) * t;
}

} // namespace

void ChampEtoiles::initialiser(int nombre)
{
    etoiles.clear();
    etoiles.reserve(static_cast<size_t>(nombre));
    for (int i = 0; i < nombre; ++i)
    {
        const Etoile etoile{auHasard(AIRE_X, AIRE_X + AIRE_LARGEUR),
                            auHasard(AIRE_Y, AIRE_Y + AIRE_HAUTEUR),
                            auHasard(Z_MIN, Z_MAX)};
        etoiles.push_back(etoile);
    }
}

void ChampEtoiles::mettreAJour(float duree, float vitesse)
{
    for (Etoile &etoile : etoiles)
    {
        const float echelle = FOCALE / etoile.z;
        etoile.y += vitesse * echelle * duree;
        if (etoile.y > AIRE_Y + AIRE_HAUTEUR)
        {
            etoile.y -= AIRE_HAUTEUR;
            etoile.x = auHasard(AIRE_X, AIRE_X + AIRE_LARGEUR);
            etoile.z = auHasard(Z_MIN, Z_MAX);
        }
    }
}

void ChampEtoiles::dessiner(SDL_Renderer *rendu) const
{
    constexpr float PROCHE_R = 255.0f, PROCHE_G = 255.0f, PROCHE_B = 255.0f;
    constexpr float LOIN_R = 92.0f, LOIN_G = 102.0f, LOIN_B = 153.0f;
    const SDL_Rect zone{static_cast<int>(AIRE_X), static_cast<int>(AIRE_Y),
                        static_cast<int>(AIRE_LARGEUR), static_cast<int>(AIRE_HAUTEUR)};

    SDL_SetRenderClipRect(rendu, &zone);

    for (const Etoile &etoile : etoiles)
    {
        const float echelle = FOCALE / etoile.z;
        const float taille = std::max(1.0f, std::round(TAILLE_ETOILE_MAX * echelle));

        const float t = (Z_MAX - etoile.z) / (Z_MAX - Z_MIN);
        const Uint8 r = static_cast<Uint8>(LOIN_R + (PROCHE_R - LOIN_R) * t);
        const Uint8 v = static_cast<Uint8>(LOIN_G + (PROCHE_G - LOIN_G) * t);
        const Uint8 b = static_cast<Uint8>(LOIN_B + (PROCHE_B - LOIN_B) * t);
        SDL_SetRenderDrawColor(rendu, r, v, b, 255);

        const SDL_FRect carre{etoile.x - taille / 2, etoile.y - taille / 2, taille,
                              taille};
        SDL_RenderFillRect(rendu, &carre);
    }
    SDL_SetRenderClipRect(rendu, nullptr);
}
