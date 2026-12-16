#pragma once
#include "constantes.hpp"
#include "vecteur.hpp"

enum class Camp
{
    Joueur,
    Ennemi
};

enum class CouleurNote
{
    Turquoise,
    Orange,
    Rose,
    Bleu
};

struct Projectile
{
    Vecteur2 position = {};
    Vecteur2 vitesse = {};
    float rayon = 0.0f;

    Camp camp = Camp::Joueur;

    bool actif = false;
    CouleurNote couleur = CouleurNote::Turquoise;
    float delaiLancement = 0.0f;
    Vecteur2 vitesseDifferee = {};
    int groupe = 0;
    Vecteur2 acceleration = {};
    float minuteurExplosion = 0.0f;
    bool explose = false;

    void avancer(float duree);
    bool estSorti() const;
};