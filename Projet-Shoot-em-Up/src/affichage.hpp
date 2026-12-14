#pragma once
#include "monde.hpp"
#include <SDL3/SDL.h>

struct TexturesMonde
{
    SDL_Texture *joueur = nullptr;
    SDL_Texture *notesJoueur = nullptr;
    SDL_Texture *notesEnnemis = nullptr;
    SDL_Texture *laser = nullptr;
};

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde, const TexturesMonde &textures);