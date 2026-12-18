#pragma once
#include "apparition.hpp"
#include "jeu.hpp"
#include "monde.hpp"
#include "niveau.hpp"
#include "partie.hpp"
#include "ressources.hpp"
#include "transition.hpp"
#include <SDL3/SDL.h>

void dessinerHUD(SDL_Renderer *rendu, const Monde &monde, const Niveau &niveau,
                 const Declencheur &declencheur);

void dessinerMenu(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *fond);

void dessinerPause(SDL_Renderer *rendu, const Jeu &jeu);

void dessinerCommandes(SDL_Renderer *rendu, SDL_Texture *fond);

void dessinerCredits(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *fond);

void dessinerFinDePartie(SDL_Renderer *rendu, const Jeu &jeu, SDL_Texture *miku);

void dessinerTransition(SDL_Renderer *rendu, const Transition &transition,
                        SDL_Texture *joueur, SDL_Texture *trouNoir, SDL_Texture *projecteurs);

void dessinerDebug(SDL_Renderer *rendu, const Monde &monde, const Declencheur &declencheur);

// L'écran affiché (menu, jeu, pause, fin...) : point d'entrée du dessin
void dessinerEcran(SDL_Renderer *rendu, const Ressources &ressources, const Jeu &jeu,
                   const Partie &partie, bool afficherDebug);

void dessinerTempsRendu(SDL_Renderer *rendu, float moyenneMs, float maxMs);