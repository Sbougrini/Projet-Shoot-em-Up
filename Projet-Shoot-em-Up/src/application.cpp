#include "application.hpp"
#include "constantes.hpp"
#include "evenements.hpp"
#include "interface.hpp"
#include <algorithm>

int Application::executer()
{
    const bool pret = initialiser();
    if (pret)
    {
        boucle();
    }
    liberer();
    return pret ? 0 : 1;
}

bool Application::initialiser()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return false;
    }
    if (!SDL_CreateWindowAndRenderer("Shoot'em Up", LARGEUR_FENETRE, HAUTEUR_FENETRE, 0,
                                     &fenetre, &rendu))
    {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        return false;
    }
    if (!audio.initialiser())
    {
        SDL_Log("Le jeu continue sans son");
    }
    if (!ressources.charger(rendu))
    {
        return false;
    }
    partie.initialiser(ressources);
    precedent = SDL_GetTicksNS();
    return true;
}

void Application::boucle()
{
    while (gererEvenements(jeu, afficherDebug))
    {
        jouerSonMenu();
        mettreAJour();
        dessiner();
        SDL_Delay(1);
    }
}

// Dessin de l'image, chronométré pour le debug
void Application::dessiner()
{
    const Uint64 debut = SDL_GetTicksNS();
    dessinerEcran(rendu, ressources, jeu, partie, afficherDebug);
    if (afficherDebug)
    {
        dessinerTempsRendu(rendu, moyenneAffichee, maxAffiche);
    }
    SDL_RenderPresent(rendu);
    mesurerRendu((SDL_GetTicksNS() - debut) / 1.0e6f);
}

// Temps de rendu : moyenne et pire image, recalculés toutes les PERIODE_MESURE_RENDU
// secondes
void Application::mesurerRendu(float dureeMs)
{
    sommeRendu += dureeMs;
    maxRendu = std::max(maxRendu, dureeMs);
    imagesMesurees++;

    const Uint64 maintenant = SDL_GetTicksNS();
    if ((maintenant - debutMesure) / 1.0e9f >= PERIODE_MESURE_RENDU)
    {
        moyenneAffichee = sommeRendu / imagesMesurees;
        maxAffiche = maxRendu;
        sommeRendu = 0.0f;
        maxRendu = 0.0f;
        imagesMesurees = 0;
        debutMesure = maintenant;
    }
}

// Les sons des menus demandés par Jeu
void Application::jouerSonMenu()
{
    switch (jeu.prendreSonDemande())
    {
    case SonMenu::Deplacer:
        audio.jouer(Son::MenuDeplacer);
        break;
    case SonMenu::Valider:
        audio.jouer(Son::MenuValider);
        break;
    case SonMenu::Jouer:
        audio.jouer(Son::MenuJouer);
        break;
    case SonMenu::Aucun:
        break;
    }
}

void Application::mettreAJour()
{
    // "Jouer" : partie neuve (le niveau est relu, un fichier corrigé est pris en compte)
    if (jeu.nouvellePartieDemandee())
    {
        jeu.partieLancee();
        if (!partie.commencer())
        {
            signalerErreurNiveau();
        }
    }

    // Pas fixe : la simulation ne dépend pas du nombre d'images par seconde
    const Uint64 maintenant = SDL_GetTicksNS();
    reserve += std::min((maintenant - precedent) / 1.0e9f, 0.1f);
    precedent = maintenant;

    const Entrees entrees = lireEntrees();
    while (reserve >= PAS_FIXE)
    {
        if (!partie.mettreAJour(PAS_FIXE, entrees, jeu, audio))
        {
            signalerErreurNiveau();
        }
        reserve -= PAS_FIXE;
    }
}

// Erreur de niveau : message (fichier, ligne, cause) puis retour au menu
void Application::signalerErreurNiveau()
{
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Erreur de chargement du niveau",
                             partie.getErreur().c_str(), fenetre);
    jeu.retourMenu();
}

void Application::liberer()
{
    ressources.liberer();
    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    audio.liberer();
    SDL_Quit();
}
