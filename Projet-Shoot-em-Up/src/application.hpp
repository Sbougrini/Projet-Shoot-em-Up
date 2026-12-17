#pragma once
#include "audio.hpp"
#include "jeu.hpp"
#include "partie.hpp"
#include "ressources.hpp"
#include <SDL3/SDL.h>

// Le programme : SDL, fenêtre, ressources, et la boucle de jeu à pas fixe
class Application
{
public:
    int executer();

private:
    bool initialiser();
    void boucle();
    void mettreAJour();
    void jouerSonMenu();
    void signalerErreurNiveau();
    void dessiner();
    void mesurerRendu(float dureeMs);
    void liberer();

    SDL_Window *fenetre = nullptr;
    SDL_Renderer *rendu = nullptr;
    Audio audio;
    Ressources ressources;
    Jeu jeu;
    Partie partie;
    bool afficherDebug = false;
    float reserve = 0.0f;
    Uint64 precedent = 0;

    // Mesure du temps de rendu (debug F1)
    float sommeRendu = 0.0f;
    float maxRendu = 0.0f;
    int imagesMesurees = 0;
    Uint64 debutMesure = 0;
    float moyenneAffichee = 0.0f;
    float maxAffiche = 0.0f;
};
