#include "ennemi.hpp"
#include <cmath>

Ennemi::Ennemi(TypeEnnemi typeEnnemi, Vecteur2 positionDepart, Vecteur2 directionEntree)
{
    type = typeEnnemi;
    position = positionDepart;
    actif = true;
    float longueur = std::sqrt(directionEntree.x * directionEntree.x +
                               directionEntree.y * directionEntree.y);
    if (longueur > 0)
    {
        direction = {directionEntree.x / longueur, directionEntree.y / longueur};
    }

    switch (type)
    {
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
    position.x += direction.x * vitesse * duree;
    position.y += direction.y * vitesse * duree;

    if (position.x < AIRE_X - MARGE_SORTIE ||
            position.x > AIRE_X + AIRE_LARGEUR + MARGE_SORTIE ||
            position.y < AIRE_Y - MARGE_SORTIE ||
            position.y > AIRE_Y + AIRE_HAUTEUR + MARGE_SORTIE)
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
