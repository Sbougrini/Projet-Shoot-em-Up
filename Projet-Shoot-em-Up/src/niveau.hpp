#pragma once
#include "apparition.hpp"
#include "constantes.hpp"
#include <string>
#include <vector>

enum class FinNiveau
{
    Vagues,
    Boss
};

struct Niveau
{
    std::string titre;
    float vitesse = VITESSE_DEFILEMENT_DEFAUT;
    FinNiveau fin = FinNiveau::Vagues;
    std::vector<Apparition> apparitions;
    float distanceBoss = -1.0f;
};

// Lit un fichier du dossier "niveaux" (à côté de l'exécutable), ligne par ligne
std::vector<std::string> lireFichier(const std::string &nomFichier);

// Lit et vérifie u fichier de niveau
Niveau chargerNiveau(const std::string &nomFichier);