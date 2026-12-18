#pragma once
#include <SDL3/SDL.h>
#include <vector>

struct Etoile
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

class ChampEtoiles
{
public:
    void initialiser(int nombre);
    void mettreAJour(float duree, float vitesse);
    void dessiner(SDL_Renderer *rendu) const;

private:
    std::vector<Etoile> etoiles;
};