//#include "niveau.hpp"
//#include <vector>
//#include <string>
//#include <fstream>
//#include <stdexcept>
//
//std::vector<std::string> LireFichier(const std::string &cheminFichier)
//{
//    std::ifstream fichier(cheminFichier);
//
//	if (!fichier)
//    {
//        throw std::runtime_error("impossible d'ouvrir le fichier " + cheminFichier);
//    }
//
//    std::vector<std::string> lignes;
//    std::string ligne;
//    while (std::getline(fichier, ligne))
//    {
//        lignes.push_back(ligne);
//    }
//
//	return lignes;
//}

#include "niveau.hpp"
#include <SDL3/SDL.h>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

// Lit un fichier du dossier "niveaux" situé à côté de l'exécutable, ligne par ligne.
// Lance une exception si le fichier ne peut pas être ouvert.
std::vector<std::string> lireFichier(const std::string &nomFichier)
{
    // Le dossier de l'exécutable (x64\Debug\), avec le séparateur final.
    // C'est là que le post-build a copié le dossier niveaux.
    const char *dossierBase = SDL_GetBasePath();
    if (dossierBase == nullptr)
    {
        throw std::runtime_error(std::string("dossier du jeu introuvable : ") +
                                 SDL_GetError());
    }
    const std::string chemin = std::string(dossierBase) + "niveaux/" + nomFichier;

    std::ifstream fichier(chemin);
    if (!fichier)
    {
        throw std::runtime_error("impossible d'ouvrir le fichier : " + chemin);
    }

    std::vector<std::string> lignes;
    std::string ligne;
    while (std::getline(fichier, ligne))
    {
        lignes.push_back(ligne);
    }
    return lignes;
}