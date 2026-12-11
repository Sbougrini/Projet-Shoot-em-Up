#pragma once
#include <SDL3/SDL.h>
#include "monde.hpp"
#include "niveau.hpp"
#include "apparition.hpp"

void dessinerHUD(SDL_Renderer *rendu, const Monde &monde, const Niveau &niveau,
                 const Declencheur &declencheur);


