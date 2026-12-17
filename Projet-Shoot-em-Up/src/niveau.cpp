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

// Une ligne du fichier, avec ce qu'il faut pour signaler une erreur précise
struct Ligne
{
    std::istringstream &flux;
    const std::string &nomFichier;
    int numero;
};

// Ce qui a déjà été lu (TITRE, VITESSE et FIN sont obligatoires)
struct Obligatoires
{
    bool titre = false;
    bool vitesse = false;
    bool fin = false;
};

void lireTitre(Ligne ligne, Niveau &niveau)
{
    ligne.flux >> std::ws;
    std::getline(ligne.flux, niveau.titre);
    if (niveau.titre.empty())
    {
        throw erreur(ligne.nomFichier, ligne.numero, "titre vide");
    }
}

void lireVitesse(Ligne ligne, Niveau &niveau)
{
    if (!(ligne.flux >> niveau.vitesse))
    {
        throw erreur(ligne.nomFichier, ligne.numero, "vitesse invalide");
    }
    if (niveau.vitesse <= 0)
    {
        throw erreur(ligne.nomFichier, ligne.numero, "la vitesse doit etre positive");
    }
}

void lireFin(Ligne ligne, Niveau &niveau)
{
    std::string motFin;
    if (!(ligne.flux >> motFin))
    {
        throw erreur(ligne.nomFichier, ligne.numero, "fin manquante");
    }
    if (motFin != "vagues" && motFin != "boss")
    {
        throw erreur(ligne.nomFichier, ligne.numero, "fin inconnue \"" + motFin + "\"");
    }
    niveau.fin = (motFin == "boss") ? FinNiveau::Boss : FinNiveau::Vagues;
}

// Format : ENNEMI type distance entree
void lireEnnemi(Ligne ligne, Niveau &niveau)
{
    std::string typeLu;
    float distance;
    int entree;
    if (!(ligne.flux >> typeLu >> distance >> entree))
    {
        throw erreur(ligne.nomFichier, ligne.numero, "ENNEMI attend : type distance entree");
    }
    if (distance < 0)
    {
        throw erreur(ligne.nomFichier, ligne.numero, "distance negative");
    }
    if (entree < 0 || entree > NOMBRE_ENTREES - 1)
    {
        throw erreur(ligne.nomFichier, ligne.numero,
                     "entree hors limites (0 a " + std::to_string(NOMBRE_ENTREES - 1) + ")");
    }
    niveau.apparitions.push_back(
        {lireType(typeLu, ligne.nomFichier, ligne.numero), distance, entree, ligne.numero});
}

// Format : BOSS distance
void lireBoss(Ligne ligne, Niveau &niveau)
{
    if (niveau.distanceBoss >= 0.0f)
    {
        throw erreur(ligne.nomFichier, ligne.numero, "BOSS en double");
    }
    if (!(ligne.flux >> niveau.distanceBoss))
    {
        throw erreur(ligne.nomFichier, ligne.numero, "BOSS attend : distance");
    }
    if (niveau.distanceBoss < 0.0f)
    {
        throw erreur(ligne.nomFichier, ligne.numero, "distance du boss negative");
    }
}

// Une ligne : on regarde son mot-clé et on lit la suite
void lireLigne(Ligne ligne, const std::string &motCle, Niveau &niveau, Obligatoires &lus)
{
    if (motCle == "TITRE")
    {
        lireTitre(ligne, niveau);
        lus.titre = true;
    }
    else if (motCle == "VITESSE")
    {
        lireVitesse(ligne, niveau);
        lus.vitesse = true;
    }
    else if (motCle == "FIN")
    {
        lireFin(ligne, niveau);
        lus.fin = true;
    }
    else if (motCle == "ENNEMI")
    {
        lireEnnemi(ligne, niveau);
    }
    else if (motCle == "BOSS")
    {
        lireBoss(ligne, niveau);
    }
    else
    {
        throw erreur(ligne.nomFichier, ligne.numero, "mot cle inconnu : \"" + motCle + "\"");
    }
}

// Vérifications sur le fichier entier
void verifierNiveau(const Niveau &niveau, const Obligatoires &lus, const std::string &nom)
{
    if (!lus.titre)
    {
        throw std::runtime_error(nom + " : TITRE manquant");
    }
    if (!lus.vitesse)
    {
        throw std::runtime_error(nom + " : VITESSE manquante");
    }
    if (!lus.fin)
    {
        throw std::runtime_error(nom + " : FIN manquante");
    }
    if (niveau.fin == FinNiveau::Boss && niveau.distanceBoss < 0.0f)
    {
        throw std::runtime_error(nom + " : FIN boss sans ligne BOSS");
    }
    if (niveau.fin == FinNiveau::Vagues && niveau.distanceBoss >= 0.0f)
    {
        throw std::runtime_error(nom + " : ligne BOSS avec FIN vagues");
    }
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

// Lit et vérifie un fichier de niveau ; lance une exception (fichier, ligne, cause)
Niveau chargerNiveau(const std::string &nomFichier)
{
    const std::vector<std::string> lignes = lireFichier(nomFichier);
    Niveau niveau;
    Obligatoires lus;
    for (size_t i = 0; i < lignes.size(); ++i)
    {
        std::istringstream flux(lignes[i]);
        std::string motCle;
        if (!(flux >> motCle) || motCle[0] == '#')
        {
            continue; // ligne vide ou commentaire
        }
        lireLigne({flux, nomFichier, static_cast<int>(i) + 1}, motCle, niveau, lus);
    }
    verifierNiveau(niveau, lus, nomFichier);
    return niveau;
}
