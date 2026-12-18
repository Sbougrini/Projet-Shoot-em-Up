#include "jeu.hpp"
#include "constantes.hpp"

namespace
{
// Haut / Bas : choix précédent / suivant, en boucle
void deplacerChoix(int &choix, int nombre, SDL_Scancode touche)
{
    if (touche == SDL_SCANCODE_UP)
    {
        choix = (choix + nombre - 1) % nombre; // + nombre : -1 % n vaut -1 en C++
    }
    else if (touche == SDL_SCANCODE_DOWN)
    {
        choix = (choix + 1) % nombre;
    }
}

} // namespace

void Jeu::gererTouche(SDL_Scancode touche)
{
    switch (ecran)
    {
    case Ecran::Menu:
        gererMenu(touche);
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
        gererPause(touche);
        break;
    case Ecran::Victoire:
    case Ecran::Defaite:
        gererFinDePartie(touche);
        break;
    case Ecran::Transition:
        break;
    }
}

// Jouer, Commandes, Crédits, Quitter
void Jeu::gererMenu(SDL_Scancode touche)
{
    choisir(choixMenu, NOMBRE_CHOIX_MENU, touche);
    if (touche != SDL_SCANCODE_SPACE)
    {
        return;
    }
    sonDemande = SonMenu::Valider; // remplacé par Jouer dans lancerPartie
    switch (choixMenu)
    {
    case 0:
        lancerPartie();
        break;
    case 1:
        ecran = Ecran::Commandes;
        break;
    case 2:
        ecran = Ecran::Credits;
        debutCredits = SDL_GetTicks(); // le défilement repart du début
        break;
    default:
        quitter = true;
        break;
    }
}

// Continuer ou retour au menu ; Échap reprend directement
void Jeu::gererPause(SDL_Scancode touche)
{
    choisir(choixPause, NOMBRE_CHOIX_PAUSE, touche);
    if (touche == SDL_SCANCODE_SPACE)
    {
        sonDemande = SonMenu::Valider;
    }
    if (touche == SDL_SCANCODE_ESCAPE ||
        (touche == SDL_SCANCODE_SPACE && choixPause == 0))
    {
        ecran = Ecran::Jeu;
    }
    else if (touche == SDL_SCANCODE_SPACE)
    {
        retourMenu();
    }
}

// Rejouer ou retour au menu (CDC) ; Échap revient au menu
void Jeu::gererFinDePartie(SDL_Scancode touche)
{
    choisir(choixFin, NOMBRE_CHOIX_FIN, touche);
    if (touche == SDL_SCANCODE_SPACE && choixFin == 0)
    {
        lancerPartie();
    }
    else if (touche == SDL_SCANCODE_SPACE || touche == SDL_SCANCODE_ESCAPE)
    {
        if (touche == SDL_SCANCODE_SPACE)
        {
            sonDemande = SonMenu::Valider;
        }
        retourMenu();
    }
}

void Jeu::lancerPartie()
{
    nouvellePartie = true;
    ecran = Ecran::Jeu;
    sonDemande = SonMenu::Jouer;
}

// Haut / Bas, avec le son de déplacement si le choix a changé
void Jeu::choisir(int &choix, int nombre, SDL_Scancode touche)
{
    const int avant = choix;
    deplacerChoix(choix, nombre, touche);
    if (choix != avant)
    {
        sonDemande = SonMenu::Deplacer;
    }
}

// Le son demandé, une seule fois : il est effacé après lecture
SonMenu Jeu::prendreSonDemande()
{
    const SonMenu son = sonDemande;
    sonDemande = SonMenu::Aucun;
    return son;
}

void Jeu::partieLancee()
{
    nouvellePartie = false;
}

void Jeu::finDePartie(bool victoire, int score)
{
    scoreFinal = score;
    choixFin = 0;
    ecran = victoire ? Ecran::Victoire : Ecran::Defaite;
}

void Jeu::demarrerTransition()
{
    ecran = Ecran::Transition;
}

void Jeu::finirTransition()
{
    ecran = Ecran::Jeu;
}

void Jeu::retourMenu()
{
    choixMenu = 0;
    ecran = Ecran::Menu;
}

Ecran Jeu::getEcran() const
{
    return ecran;
}

int Jeu::getChoixMenu() const
{
    return choixMenu;
}

int Jeu::getChoixPause() const
{
    return choixPause;
}

int Jeu::getChoixFin() const
{
    return choixFin;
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

Uint64 Jeu::getDebutCredits() const
{
    return debutCredits;
}