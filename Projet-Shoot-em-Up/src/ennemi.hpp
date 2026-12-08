#pragma once
#include "constantes.hpp"
#include "vecteur.hpp"

enum class TypeEnnemi
{
    Droit,
    Oscillant,
    Viseur
};

class Ennemi
{
public:
    Ennemi(TypeEnnemi typeEnnemi, Vecteur2 positionDepart, Vecteur2 directionEntree);
    void mettreAJour(float duree);
    bool toucher();

    bool estActif() const;
    Vecteur2 getPosition() const;
    float getRayon() const;
    int getPoints() const;
    TypeEnnemi getType() const;

private:
    TypeEnnemi type = TypeEnnemi::Droit;
    Vecteur2 position = {};
    Vecteur2 direction = {0.0f, 1.0f};
    int pv = 0;
    int points = 0;
    float vitesse = 0.0f;
    float rayon = 0.0f;
    bool actif = false;

    static constexpr int PV_DROIT = 3;
    static constexpr int POINTS_DROIT = 100;
    static constexpr float VITESSE_DROIT = 120.0f;
    static constexpr float RAYON_DROIT = 16.0f;
};