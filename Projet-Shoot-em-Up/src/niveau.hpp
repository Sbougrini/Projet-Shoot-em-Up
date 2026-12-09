#pragma once
#include <string>
#include <vector>

// Lit un fichier du dossier "niveaux" (à côté de l'exécutable), ligne par ligne
std::vector<std::string> lireFichier(const std::string &nomFichier);