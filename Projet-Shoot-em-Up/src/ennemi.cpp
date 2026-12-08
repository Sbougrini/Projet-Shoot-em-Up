#include "ennemi.hpp"
#include <cmath>
#include <algorithm>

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

    cible = {position.x + direction.x * DISTANCE_ENTREE,
             position.y + direction.y * DISTANCE_ENTREE};

    switch (type)
    {
    
    case TypeEnnemi::Droit:
        pv = PV_DROIT;
        points = POINTS_DROIT;
        vitesse = VITESSE_DROIT;
        rayon = RAYON_DROIT;
        intervalleTir = INTERVALLE_TIR_DROIT;
        break;
    case TypeEnnemi::Oscillant:
        pv = PV_DROIT;
        points = POINTS_DROIT;
        vitesse = VITESSE_DROIT;
        rayon = RAYON_DROIT;
        intervalleTir = INTERVALLE_TIR_OSCILLANT;
        break;
    case TypeEnnemi::Viseur:
        pv = PV_DROIT;
        points = POINTS_DROIT;
        vitesse = VITESSE_DROIT;
        rayon = RAYON_DROIT;
        intervalleTir = INTERVALLE_TIR_VISEUR;
        break;
    }
}

void Ennemi::mettreAJour(float duree)
{
    switch (phase)
    {
    case PhaseEnnemi::Entree: {
        // Avance vers la position de stationnement
        const float pas = vitesse * duree;
        const float restantX = cible.x - position.x;
        const float restantY = cible.y - position.y;
        const float distanceRestante =
            std::sqrt(restantX * restantX + restantY * restantY);
        if (distanceRestante <= pas)
        {
            // Arrivé : on le colle sur la cible (sinon il dépasserait et tremblerait)
            position = cible;
            phase = PhaseEnnemi::Stationnement;
            minuteurTir = DELAI_PREMIER_TIR;
            tempsPhase = 0.0f;
        }
        else
        {
            position.x += direction.x * pas;
            position.y += direction.y * pas;
        }
        break;
    }
    case PhaseEnnemi::Stationnement:
        // Reste sur place (c'est ici qu'il tirera), puis repart au bout de 8 s
        tempsPhase += duree;
        // Le minuteur de tir descend, sans passer sous 0
        minuteurTir = std::max(0.0f, minuteurTir - duree);
        if (tempsPhase >= DUREE_STATIONNEMENT)
        {
            phase = PhaseEnnemi::Sortie;
            tempsPhase = 0.0f;
        }
        break;
    case PhaseEnnemi::Sortie:
        // Repart vers le haut
        position.y -= vitesse * duree;
        break;
    }

    // Quelle que soit la phase : sorti de l'aire (de n'importe quel côté) = inactif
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

bool Ennemi::peutTirer() const
{
    if (actif && phase == PhaseEnnemi::Stationnement && minuteurTir <= 0)
    {
        return true;
    }
    return false;
}

void Ennemi::tirer()
{
    minuteurTir = intervalleTir;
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
