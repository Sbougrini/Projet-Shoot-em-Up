#include "ennemi.hpp"
#include <algorithm>
#include <cmath>

// ---------------------------------------------------------------- Ennemi (mère)

Ennemi::Ennemi(TypeEnnemi typeEnnemi, Vecteur2 positionDepart, Vecteur2 directionEntree,
               float intervalle)
    : position(positionDepart), type(typeEnnemi), intervalleTir(intervalle)
{
    const float longueur = std::sqrt(directionEntree.x * directionEntree.x +
                                     directionEntree.y * directionEntree.y);
    if (longueur > 0)
    {
        direction = {directionEntree.x / longueur, directionEntree.y / longueur};
    }
    cible = {position.x + direction.x * DISTANCE_ENTREE,
             position.y + direction.y * DISTANCE_ENTREE};
}

void Ennemi::mettreAJour(float duree)
{
    switch (phase)
    {
    case PhaseEnnemi::Entree:
        avancerVersPlace(duree);
        break;
    case PhaseEnnemi::Stationnement:
        stationner(duree);
        break;
    case PhaseEnnemi::Sortie:
        position.y -= VITESSE_ENNEMI * duree; // repart vers le haut
        break;
    }
    // Sorti de l'aire (de n'importe quel côté) : inactif
    if (position.x < AIRE_X - MARGE_SORTIE || position.x > AIRE_X + AIRE_LARGEUR + MARGE_SORTIE ||
        position.y < AIRE_Y - MARGE_SORTIE || position.y > AIRE_Y + AIRE_HAUTEUR + MARGE_SORTIE)
    {
        actif = false;
    }
}

// Avance vers sa place de stationnement
void Ennemi::avancerVersPlace(float duree)
{
    const float pas = VITESSE_ENNEMI * duree;
    const float restantX = cible.x - position.x;
    const float restantY = cible.y - position.y;
    if (std::sqrt(restantX * restantX + restantY * restantY) <= pas)
    {
        position = cible;
        phase = PhaseEnnemi::Stationnement;
        minuteurTir = DELAI_PREMIER_TIR;
        tempsPhase = 0.0f;
        return;
    }
    position.x += direction.x * pas;
    position.y += direction.y * pas;
}

// Reste en place (ou oscille) et tire, puis repart
void Ennemi::stationner(float duree)
{
    tempsPhase += duree;
    minuteurTir = std::max(0.0f, minuteurTir - duree);
    deplacerEnStationnement(duree);
    if (tempsPhase >= DUREE_STATIONNEMENT)
    {
        phase = PhaseEnnemi::Sortie;
        tempsPhase = 0.0f;
    }
}

// Par défaut, un ennemi ne bouge pas en stationnement
void Ennemi::deplacerEnStationnement(float)
{
}

// Vrai seulement pour le coup qui le détruit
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
    return false;
}

bool Ennemi::peutTirer() const
{
    return actif && phase == PhaseEnnemi::Stationnement && minuteurTir <= 0;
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
    return RAYON_ENNEMI;
}

int Ennemi::getPoints() const
{
    return POINTS_ENNEMI;
}

TypeEnnemi Ennemi::getType() const
{
    return type;
}

// ---------------------------------------------------------------- Droit

EnnemiDroit::EnnemiDroit(Vecteur2 positionDepart, Vecteur2 directionEntree)
    : Ennemi(TypeEnnemi::Droit, positionDepart, directionEntree, INTERVALLE_TIR_DROIT)
{
}

MotifTir EnnemiDroit::getMotif(Vecteur2) const
{
    return {MotifTir::Forme::Eventail, PI / 2, 3, 8.0f * DEGRE, CouleurNote::Turquoise};
}

// ---------------------------------------------------------------- Oscillant

EnnemiOscillant::EnnemiOscillant(Vecteur2 positionDepart, Vecteur2 directionEntree)
    : Ennemi(TypeEnnemi::Oscillant, positionDepart, directionEntree,
             INTERVALLE_TIR_OSCILLANT)
{
}

void EnnemiOscillant::deplacerEnStationnement(float)
{
    position.x = cible.x + AMPLITUDE_OSCILLATION * std::sin(VITESSE_OSCILLATION * tempsPhase);
}

MotifTir EnnemiOscillant::getMotif(Vecteur2) const
{
    return {MotifTir::Forme::Anneau, 0.0f, 12, 0.0f, CouleurNote::Orange};
}

// ---------------------------------------------------------------- Viseur

EnnemiViseur::EnnemiViseur(Vecteur2 positionDepart, Vecteur2 directionEntree)
    : Ennemi(TypeEnnemi::Viseur, positionDepart, directionEntree, INTERVALLE_TIR_VISEUR)
{
}

MotifTir EnnemiViseur::getMotif(Vecteur2 positionJoueur) const
{
    const float angle =
        std::atan2(positionJoueur.y - position.y, positionJoueur.x - position.x);
    return {MotifTir::Forme::Eventail, angle, 5, 12.0f * DEGRE, CouleurNote::Bleu};
}

// ---------------------------------------------------------------- Fabrique

std::unique_ptr<Ennemi> creerEnnemi(TypeEnnemi type, Vecteur2 positionDepart,
                                    Vecteur2 directionEntree)
{
    switch (type)
    {
    case TypeEnnemi::Oscillant:
        return std::make_unique<EnnemiOscillant>(positionDepart, directionEntree);
    case TypeEnnemi::Viseur:
        return std::make_unique<EnnemiViseur>(positionDepart, directionEntree);
    case TypeEnnemi::Droit:
        break;
    }
    return std::make_unique<EnnemiDroit>(positionDepart, directionEntree);
}
