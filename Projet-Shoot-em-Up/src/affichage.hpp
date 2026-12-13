#pragma once
#include "monde.hpp"
#include <SDL3/SDL.h>

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde, SDL_Texture *texJoueur,
                   SDL_Texture *texProjectileJoueur, SDL_Texture *texNotesEnnemis);