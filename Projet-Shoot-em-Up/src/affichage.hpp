#pragma once
#include "monde.hpp"
#include <SDL3/SDL.h>

struct TexturesMonde
{
    SDL_Texture *joueur = nullptr;
    SDL_Texture *notesJoueur = nullptr;
    SDL_Texture *notesEnnemis = nullptr;
    SDL_Texture *laser = nullptr;
    SDL_Texture *boss1Phase1 = nullptr;
    SDL_Texture *boss1Phase2 = nullptr;
    SDL_Texture *boss2Phase1 = nullptr;
    SDL_Texture *boss2Transition = nullptr;
    SDL_Texture *boss2Phase2 = nullptr;
    SDL_Texture *ennemiViseur = nullptr;
    SDL_Texture *ennemiDroit = nullptr;
    SDL_Texture *ennemiOscillant = nullptr;
};

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde, const TexturesMonde &textures);