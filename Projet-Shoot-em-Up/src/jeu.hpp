#pragma once
#include <SDL3/SDL.h>

// Les écrans du jeu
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

// Son que le menu demande à l'application de jouer
enum class SonMenu
{
    Aucun,
    Deplacer,
    Valider,
    Jouer
};

// Machine à états des écrans : ce que fait une touche dépend de l'écran affiché
class Jeu
{
public:
    void gererTouche(SDL_Scancode touche);
    void partieLancee();
    void finDePartie(bool victoire, int score);
    void demarrerTransition();
    void finirTransition();
    void retourMenu();

    Ecran getEcran() const;
    int getChoixMenu() const;
    int getChoixPause() const;
    int getChoixFin() const;
    int getScoreFinal() const;
    Uint64 getDebutCredits() const;
    bool doitQuitter() const;
    bool nouvellePartieDemandee() const;
    SonMenu prendreSonDemande();

private:
    void gererMenu(SDL_Scancode touche);
    void gererPause(SDL_Scancode touche);
    void gererFinDePartie(SDL_Scancode touche);
    void lancerPartie();
    void choisir(int &choix, int nombre, SDL_Scancode touche);

    Ecran ecran = Ecran::Menu;
    int choixMenu = 0;
    int choixPause = 0;
    int choixFin = 0;
    int scoreFinal = 0;
    bool quitter = false;
    bool nouvellePartie = false;
    SonMenu sonDemande = SonMenu::Aucun;
    Uint64 debutCredits = 0;
};
