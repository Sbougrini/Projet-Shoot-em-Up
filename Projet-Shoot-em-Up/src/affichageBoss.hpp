#pragma once
#include "affichage.hpp"
#include "boss.hpp"
#include <SDL3/SDL.h>

// Le boss : sa tête, l'onde de choc, l'annonce des salves et la grille de lasers
void dessinerBoss(SDL_Renderer *rendu, const Boss &boss, const TexturesMonde &textures);

// Une tête (photo) carrée centrée sur une position, grisée si besoin
void dessinerTete(SDL_Renderer *rendu, SDL_Texture *tete, Vecteur2 centre, float taille,
                  bool grisee);
