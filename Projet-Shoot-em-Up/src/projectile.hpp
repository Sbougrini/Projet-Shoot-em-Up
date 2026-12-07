#pragma once
#include "constantes.hpp"
#include "vecteur.hpp"

enum class Camp
{
    Joueur,
    Ennemi
};

struct Projectile
{
    Vecteur2 position = {};
    Vecteur2 vitesse = {};
    float rayon = 0.0f;

    Camp camp = Camp::Joueur;
        
    bool actif = false;

    void avancer(float duree);
    bool estSorti() const;
};