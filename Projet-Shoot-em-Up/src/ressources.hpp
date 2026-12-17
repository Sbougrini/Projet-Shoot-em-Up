#pragma once
#include "affichage.hpp"
#include <SDL3/SDL.h>
#include <array>

// Toutes les textures du jeu, chargées une seule fois
struct Ressources
{
    // Décor
    SDL_Texture *fond = nullptr;
    SDL_Texture *brume = nullptr;
    SDL_Texture *brouillardHaut = nullptr;
    SDL_Texture *brouillardBas = nullptr;
    SDL_Texture *fondMenu = nullptr;
    SDL_Texture *fondJeu = nullptr;
    SDL_Texture *scene = nullptr;
    SDL_Texture *sceneBoss = nullptr;

    // Personnages et tirs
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

    // Écrans et cinématique
    SDL_Texture *miku = nullptr;
    SDL_Texture *trouNoir = nullptr;
    SDL_Texture *projecteurs = nullptr;

    bool charger(SDL_Renderer *rendu);
    void liberer();
    TexturesMonde texturesMonde() const;

private:
    void chargerDecor(SDL_Renderer *rendu);
    void chargerPersonnages(SDL_Renderer *rendu);
    void chargerEcrans(SDL_Renderer *rendu);
    std::array<SDL_Texture **, 23> toutes();
};
