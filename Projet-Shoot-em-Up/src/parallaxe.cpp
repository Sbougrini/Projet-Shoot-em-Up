#include "parallaxe.hpp"
#include "constantes.hpp"
#include <cmath>

void Parallaxe::ajouterCalque(SDL_Texture *texture, float facteur)
{
    calques.push_back({texture, facteur});
}

void Parallaxe::mettreAJour(float duree, float vitesse)
{
    defilement += vitesse * duree;
}

void Parallaxe::dessiner(SDL_Renderer *rendu) const
{
    SDL_Rect zone{static_cast<int>(AIRE_X), static_cast<int>(AIRE_Y),
                  static_cast<int>(AIRE_LARGEUR), static_cast<int>(AIRE_HAUTEUR)};
    SDL_SetRenderClipRect(rendu, &zone);
    for (const Calque &calque : calques)
    {
        const float decalage = std::fmod(defilement * calque.facteur, AIRE_HAUTEUR);
        SDL_FRect destination{AIRE_X, AIRE_Y + decalage, AIRE_LARGEUR, AIRE_HAUTEUR};
        SDL_RenderTexture(rendu, calque.texture, nullptr, &destination);
        destination.y -= AIRE_HAUTEUR;
        SDL_RenderTexture(rendu, calque.texture, nullptr, &destination);
    }
    SDL_SetRenderClipRect(rendu, nullptr);
}
