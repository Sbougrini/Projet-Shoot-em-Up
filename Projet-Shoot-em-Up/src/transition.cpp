#include "transition.hpp"
#include "constantes.hpp"
#include <algorithm>

namespace
{
constexpr float VITESSE_TROU_NOIR = 120.0f;
constexpr float DUREE_RECENTRAGE = 1.0f;
constexpr float DUREE_DEPART = 2.0f;
constexpr float DUREE_NOIR = 1.5f;
constexpr float DUREE_PROJECTEUR = 0.6f;
constexpr int NOMBRE_PAIRES_PROJECTEURS = 3;
constexpr float DUREE_ARRIVEE_MIKU = 1.0f;
constexpr float ECART_MIKU_TROU_NOIR = 180.0f;
constexpr float ALPHA_NOIR_PAR_PAIRE = 0.15f;

constexpr float CENTRE_X = AIRE_X + AIRE_LARGEUR / 2;
constexpr float CENTRE_Y = AIRE_Y + AIRE_HAUTEUR / 2;

// Avancement de 0 à 1 sur une durée
float avancement(float minuteur, float duree)
{
    return std::min(minuteur / duree, 1.0f);
}

// Interpolation linéaire
float interpoler(float a, float b, float t)
{
    return a + (b - a) * t;
}

Vecteur2 interpoler(Vecteur2 a, Vecteur2 b, float t)
{
    return {interpoler(a.x, b.x, t), interpoler(a.y, b.y, t)};
}

} // namespace

void Transition::demarrer(Vecteur2 positionJoueur, Vecteur2 positionFinale)
{
    phase = PhaseTransition::ArriveeTrouNoir;
    minuteur = 0.0f;
    yTrouNoir = AIRE_Y - TAILLE_TROU_NOIR / 2;
    positionMiku = positionJoueur;
    positionDepart = positionJoueur;
    positionArrivee = positionFinale;
    echelleMiku = 1.0f;
    alphaNoir = 0.0f;
    projecteursAllumes = 0;
}

void Transition::changerPhase(PhaseTransition nouvellePhase)
{
    phase = nouvellePhase;
    minuteur = 0.0f;
    positionDepart = positionMiku;
}

void Transition::mettreAJour(float duree)
{
    minuteur += duree;

    switch (phase)
    {
    case PhaseTransition::ArriveeTrouNoir:
        yTrouNoir += VITESSE_TROU_NOIR * duree;
        if (yTrouNoir >= CENTRE_Y)
        {
            yTrouNoir = CENTRE_Y;
            changerPhase(PhaseTransition::Recentrage);
        }
        break;

    case PhaseTransition::Recentrage:
    {
        const float t = avancement(minuteur, DUREE_RECENTRAGE);
        positionMiku = interpoler(positionDepart, {CENTRE_X, CENTRE_Y + ECART_MIKU_TROU_NOIR}, t);
        if (t >= 1.0f)
        {
            changerPhase(PhaseTransition::Depart);
        }
        break;
    }

    case PhaseTransition::Depart:
    {
        const float t = avancement(minuteur, DUREE_DEPART);
        positionMiku = interpoler(positionDepart, {CENTRE_X, yTrouNoir}, t);
        echelleMiku = 1.0f - t;
        alphaNoir = t;
        if (t >= 1.0f)
        {
            changerPhase(PhaseTransition::Noir);
        }
        break;
    }

    case PhaseTransition::Noir:
        if (minuteur >= DUREE_NOIR)
        {
            changerPhase(PhaseTransition::Projecteurs);
        }
        break;

    case PhaseTransition::Projecteurs:
        if (minuteur >= DUREE_PROJECTEUR)
        {
            minuteur = 0.0f;
            ++projecteursAllumes;
            alphaNoir = 1.0f - ALPHA_NOIR_PAR_PAIRE * static_cast<float>(projecteursAllumes);
            if (projecteursAllumes >= NOMBRE_PAIRES_PROJECTEURS)
            {
                // Miku repart du bas de l'aire, à pleine taille
                positionMiku = {positionArrivee.x, AIRE_Y + AIRE_HAUTEUR + TAILLE_TROU_NOIR / 4};
                echelleMiku = 1.0f;
                changerPhase(PhaseTransition::ArriveeMiku);
            }
        }
        break;

    case PhaseTransition::ArriveeMiku:
    {
        const float t = avancement(minuteur, DUREE_ARRIVEE_MIKU);
        positionMiku = interpoler(positionDepart, positionArrivee, t);
        alphaNoir = interpoler(1.0f - ALPHA_NOIR_PAR_PAIRE * NOMBRE_PAIRES_PROJECTEURS, 0.0f, t);
        if (t >= 1.0f)
        {
            changerPhase(PhaseTransition::Finie);
        }
        break;
    }

    case PhaseTransition::Finie:
        break;
    }
}

PhaseTransition Transition::getPhase() const
{
    return phase;
}

bool Transition::estFinie() const
{
    return phase == PhaseTransition::Finie;
}

bool Transition::decorDefile() const
{
    return phase == PhaseTransition::ArriveeTrouNoir;
}

bool Transition::estSurScene() const
{
    return phase == PhaseTransition::Noir || phase == PhaseTransition::Projecteurs ||
           phase == PhaseTransition::ArriveeMiku || phase == PhaseTransition::Finie;
}

float Transition::getYTrouNoir() const
{
    return yTrouNoir;
}

Vecteur2 Transition::getPositionMiku() const
{
    return positionMiku;
}

float Transition::getEchelleMiku() const
{
    return echelleMiku;
}

float Transition::getAlphaNoir() const
{
    return alphaNoir;
}

int Transition::getProjecteursAllumes() const
{
    return projecteursAllumes;
}
