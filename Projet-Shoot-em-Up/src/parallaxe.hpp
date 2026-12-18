#pragma once
#include <SDL3/SDL.h>
#include <vector>

struct Calque
{
    SDL_Texture *texture = nullptr;
    float facteur = 0.0f;
};

class Parallaxe
{
public:
    void ajouterCalque(SDL_Texture *texture, float facteur);
    void mettreAJour(float duree, float vitesse);
    void dessiner(SDL_Renderer *rendu) const;

private:
    std::vector<Calque> calques;
    float defilement = 0.0f;
};