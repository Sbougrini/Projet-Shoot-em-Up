#pragma once
#include <SDL3/SDL.h>
enum class Ecran
{
    Menu,
    Commandes,
    Jeu,
    Pause,
    Victoire,
    Defaite,
    Credits,
    Transition
};

constexpr int NOMBRE_CHOIX_MENU = 4;
constexpr int NOMBRE_CHOIX_PAUSE = 2;

class Jeu
{
private:
    Ecran ecran = Ecran::Menu;
    int choixMenu = 0;
    int scoreFinal = 0;
    bool quitter = false;
    bool nouvellePartie = false;
    int choixPause = 0;

public:
    void gererTouche(SDL_Scancode touche);
    Ecran getEcran() const;
    int getChoixMenu() const;
    int getScoreFinal() const;
    bool doitQuitter() const;
    bool nouvellePartieDemandee() const;
    void partieLancee();
    void finDePartie(bool victoire, int score);
    int getChoixPause() const;
    void demarrerTransition();
    void finirTransition();
};