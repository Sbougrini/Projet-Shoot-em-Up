#include "niveau.hpp"
#include <vector>
#include <string>
#include <fstream>
#include <stdexcept>

std::vector<std::string> LireFichier(const std::string &cheminFichier)
{
    std::ifstream fichier(cheminFichier);

	if (!fichier)
    {
        throw std::runtime_error("impossible d'ouvrir le fichier" + cheminFichier);
    }

    std::vector<std::string> lignes;
    std::string ligne;
    while (std::getline(fichier, ligne))
    {
        lignes.push_back(ligne);
    }

	return lignes;
}
