#pragma once
#include "constantes.hpp"
#include "projectile.hpp"
#include "vecteur.hpp"
#include <memory>

enum class TypeEnnemi
{
    Droit,
    Oscillant,
    Viseur
};

enum class PhaseEnnemi
{
    Entree,
    Stationnement,
    Sortie
};

// Ce que tire un ennemi : Monde crée les balles à partir de cette description
struct MotifTir
{
    enum class Forme
    {
        Eventail,
        Anneau
    };
    Forme forme = Forme::Eventail;
    float angle = 0.0f;
    int nombreBalles = 1;
    float ecart = 0.0f;
    CouleurNote couleur = CouleurNote::Turquoise;
};

// Classe mère : entrée, stationnement, sortie, points de vie, cadence de tir
class Ennemi
{
public:
    virtual ~Ennemi() = default;

    void mettreAJour(float duree);
    bool toucher();
    bool peutTirer() const;
    void tirer();
    virtual MotifTir getMotif(Vecteur2 positionJoueur) const = 0;

    bool estActif() const;
    Vecteur2 getPosition() const;
    float getRayon() const;
    int getPoints() const;
    TypeEnnemi getType() const;

protected:
    Ennemi(TypeEnnemi typeEnnemi, Vecteur2 positionDepart, Vecteur2 directionEntree,
           float intervalle);
    virtual void deplacerEnStationnement(float duree);
    void avancerVersPlace(float duree);
    void stationner(float duree);

    Vecteur2 position = {};
    Vecteur2 cible = {};
    float tempsPhase = 0.0f;

private:
    TypeEnnemi type = TypeEnnemi::Droit;
    PhaseEnnemi phase = PhaseEnnemi::Entree;
    Vecteur2 direction = {0.0f, 1.0f};
    int pv = PV_ENNEMI;
    float minuteurTir = 0.0f;
    float intervalleTir = 0.0f;
    bool actif = true;

};

// Avance en ligne droite et tire un petit éventail vers le bas
class EnnemiDroit : public Ennemi
{
public:
    EnnemiDroit(Vecteur2 positionDepart, Vecteur2 directionEntree);
    MotifTir getMotif(Vecteur2 positionJoueur) const override;
};

// Oscille de gauche à droite entre les couloirs d'entrée et tire un anneau
class EnnemiOscillant : public Ennemi
{
public:
    EnnemiOscillant(Vecteur2 positionDepart, Vecteur2 directionEntree);
    MotifTir getMotif(Vecteur2 positionJoueur) const override;

protected:
    void deplacerEnStationnement(float duree) override;
};

// Vise la position du joueur au moment du tir
class EnnemiViseur : public Ennemi
{
public:
    EnnemiViseur(Vecteur2 positionDepart, Vecteur2 directionEntree);
    MotifTir getMotif(Vecteur2 positionJoueur) const override;
};

std::unique_ptr<Ennemi> creerEnnemi(TypeEnnemi type, Vecteur2 positionDepart,
                                    Vecteur2 directionEntree);
