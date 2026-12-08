#include "ennemi.hpp"

Ennemi::Ennemi(TypeEnnemi typeEnnemi, Vecteur2 positionDepart)
{
    type = typeEnnemi;
    position = positionDepart;
    actif = true;

    switch (type) {
    case TypeEnnemi::Oscillant:
    case TypeEnnemi::Viseur:
    case TypeEnnemi::Droit:
        pv = PV_DROIT;
        points = POINTS_DROIT;
        vitesse = VITESSE_DROIT;
        rayon = RAYON_DROIT;
        break;        
    }
}

void Ennemi::mettreAJour(float duree)
{
    position.y += vitesse * duree;
    if (position.y > AIRE_Y + AIRE_HAUTEUR + MARGE_SORTIE)
    {
        actif = false;
    }
}

bool Ennemi::toucher()
{
    if (!actif)
    {
        return false;
    }
    --pv;
    if (pv <= 0)
    {
        actif = false;
        return true;
    }
    else
    {
        return false;
    }
}

bool Ennemi::estActif() const
{
    return actif;
}

Vecteur2 Ennemi::getPosition() const
{
    return position;
}

float Ennemi::getRayon() const
{
    return rayon;
}

int Ennemi::getPoints() const
{
    return points;
}

TypeEnnemi Ennemi::getType() const
{
    return type;
}

