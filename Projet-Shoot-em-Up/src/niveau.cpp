#include "niveau.hpp"
#include <SDL3/SDL.h>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
std::runtime_error erreur(const std::string &nomFichier, int ligne,
                          const std::string &cause)
{
    return std::runtime_error(nomFichier + ", ligne " + std::to_string(ligne) + " : " +
                              cause);
}

TypeEnnemi lireType(const std::string &typeLu, const std::string &nomFichier, int ligne)
{
    if (typeLu == "droit")
    {
        return TypeEnnemi::Droit;
    }
    if (typeLu == "oscillant")
    {
        return TypeEnnemi::Oscillant;
    }
    if (typeLu == "viseur")
    {
        return TypeEnnemi::Viseur;
    }
    throw erreur(nomFichier, ligne, "type d'ennemi inconnu \"" + typeLu + "\"");
}
} // namespace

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

Niveau chargerNiveau(const std::string &nomFichier)
{
    std::vector<std::string> lignes = lireFichier(nomFichier);
    Niveau niveau;
    bool titreLu = false;
    bool vitesseLue = false;
    bool finLue = false;

    for (size_t i = 0; i < lignes.size(); ++i)
    {
        int numero = static_cast<int>(i) + 1;
        std::istringstream flux(lignes[i]);
        std::string motCle;

        if (!(flux >> motCle))
        {
            continue;
        }
        if (motCle[0] == '#')
        {
            continue;
        }

        // Test pour le titre dans le fichier niveau
        if (motCle == "TITRE")
        {
            flux >> std::ws;
            std::getline(flux, niveau.titre);
            if (niveau.titre.empty())
            {
                throw erreur(nomFichier, numero, "titre vide");
            }
            titreLu = true;
        }
        // Test pour la vitesse dans le fichier niveau
        else if (motCle == "VITESSE")
        {
            if (!(flux >> niveau.vitesse))
            {
                throw erreur(nomFichier, numero, "vitesse invalide");
            }
            if (niveau.vitesse <= 0)
            {
                throw erreur(nomFichier, numero, "la vitesse doit etre positive");
            }
            vitesseLue = true;
        }
        // Test pour la fin dans le fichier niveau
        else if (motCle == "FIN")
        {
            std::string motFin;
            if (!(flux >> motFin))
            {
                throw erreur(nomFichier, numero, "fin manquante");
            }
            if (motFin == "vagues")
            {
                niveau.fin = FinNiveau::Vagues;
            }
            else if (motFin == "boss")
            {
                niveau.fin = FinNiveau::Boss;
            }
            else
            {
                throw erreur(nomFichier, numero, "fin inconnue \"" + motFin + "\"");
            }
            finLue = true;
        }
        // Test pour les ennemis dans le fichier niveau
        else if (motCle == "ENNEMI")
        {
            std::string typeLu;
            float distance;
            int entree;

            if (!(flux >> typeLu >> distance >> entree))
            {
                throw erreur(nomFichier, numero, "ENNEMI attend : type distance entree");
            }
            if (distance < 0)
            {
                throw erreur(nomFichier, numero, "distance negative");
            }
            if (entree < 0 || entree > NOMBRE_ENTREES - 1)
            {
                throw erreur(nomFichier, numero,
                             "entree hors limites (0 a " +
                                 std::to_string(NOMBRE_ENTREES - 1) + ")");
            }

            Apparition apparition{lireType(typeLu, nomFichier, numero), distance, entree,
                                  numero};
            niveau.apparitions.push_back(apparition);
        }
        // Test pour le boss dans le fichier niveau (format : BOSS distance)
        else if (motCle == "BOSS")
        {
            if (niveau.distanceBoss >= 0.0f)
            {
                throw erreur(nomFichier, numero, "BOSS en double");
            }
            if (!(flux >> niveau.distanceBoss))
            {
                throw erreur(nomFichier, numero, "BOSS attend : distance");
            }
            if (niveau.distanceBoss < 0.0f)
            {
                throw erreur(nomFichier, numero, "distance du boss negative");
            }
        }
        else
        {
            throw erreur(nomFichier, numero, "mot cle inconnu : \"" + motCle + "\"");
        }
    }
    if (!titreLu)
    {
        throw std::runtime_error(nomFichier + " : TITRE manquant");
    }
    if (!vitesseLue)
    {
        throw std::runtime_error(nomFichier + " : VITESSE manquante");
    }
    if (!finLue)
    {
        throw std::runtime_error(nomFichier + " : FIN manquante");
    }
    if (niveau.fin == FinNiveau::Boss && niveau.distanceBoss < 0.0f)
    {
        throw std::runtime_error(nomFichier + " : FIN boss sans ligne BOSS");
    }
    if (niveau.fin == FinNiveau::Vagues && niveau.distanceBoss >= 0.0f)
    {
        throw std::runtime_error(nomFichier + " : ligne BOSS avec FIN vagues");
    }
    return niveau;
}