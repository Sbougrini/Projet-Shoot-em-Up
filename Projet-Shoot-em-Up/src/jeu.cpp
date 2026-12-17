#include "jeu.hpp"
#include <SDL3/SDL.h>

void Jeu::gererTouche(SDL_Scancode touche)
{
    switch (ecran)
    {
    case Ecran::Menu:
        if (touche == SDL_SCANCODE_UP)
        {
            choixMenu = (choixMenu + NOMBRE_CHOIX_MENU - 1) % NOMBRE_CHOIX_MENU;
        }

        else if (touche == SDL_SCANCODE_DOWN)
        {
            choixMenu = (choixMenu + 1) % NOMBRE_CHOIX_MENU;
        }

        else if (touche == SDL_SCANCODE_SPACE)
        {
            switch (choixMenu)
            {
            case 0:
                nouvellePartie = true;
                ecran = Ecran::Jeu;
                break;
            case 1:
                ecran = Ecran::Commandes;
                break;
            case 2:
                ecran = Ecran::Credits;
                break;
            case 3:
                quitter = true;
                break;
            }
        }
        break;
    case Ecran::Commandes:
    case Ecran::Credits:
        if (touche == SDL_SCANCODE_ESCAPE)
        {
            ecran = Ecran::Menu;
        }
        break;
    case Ecran::Jeu:
        if (touche == SDL_SCANCODE_ESCAPE)
        {
            choixPause = 0;
            ecran = Ecran::Pause;
        }
        break;
    case Ecran::Pause:
        if (touche == SDL_SCANCODE_UP)
        {
            choixPause = (choixPause + NOMBRE_CHOIX_PAUSE - 1) % NOMBRE_CHOIX_PAUSE;
        }

        else if (touche == SDL_SCANCODE_DOWN)
        {
            choixPause = (choixPause + 1) % NOMBRE_CHOIX_PAUSE;
        }

        else if (touche == SDL_SCANCODE_SPACE)
        {
            if (choixPause == 0)
            {
                ecran = Ecran::Jeu;
            }

            else
            {
                choixMenu = 0;
                ecran = Ecran::Menu;
            }
        }

        else if (touche == SDL_SCANCODE_ESCAPE)
        {
            ecran = Ecran::Jeu;
        }
        break;
    case Ecran::Transition:
        break;
    case Ecran::Victoire:
    case Ecran::Defaite:
        if (touche == SDL_SCANCODE_ESCAPE)
        {
            choixMenu = 0;
            ecran = Ecran::Menu;          
        }
        break;
    }
}

Ecran Jeu::getEcran() const
{
   return ecran;
}

int Jeu::getChoixMenu() const
{
    return choixMenu;
}

int Jeu::getScoreFinal() const
{
    return scoreFinal;
}

bool Jeu::doitQuitter() const
{
    return quitter;
}

bool Jeu::nouvellePartieDemandee() const
{
    return nouvellePartie;
}

void Jeu::partieLancee()
{
    nouvellePartie = false;
}

void Jeu::finDePartie(bool victoire, int score)
{
    scoreFinal = score;
    ecran = victoire ? Ecran::Victoire : Ecran::Defaite;
}

int Jeu::getChoixPause() const
{
    return choixPause;
}

void Jeu::demarrerTransition()
{
    ecran = Ecran::Transition;
}

void Jeu::finirTransition()
{
    ecran = Ecran::Jeu;
}
