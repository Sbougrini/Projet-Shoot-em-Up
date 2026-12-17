#include "transition.hpp"
#include "constantes.hpp"
#include <algorithm>

namespace
{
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
        arriveeTrouNoir(duree);
        break;
    case PhaseTransition::Recentrage:
        recentrage();
        break;
    case PhaseTransition::Depart:
        depart();
        break;
    case PhaseTransition::Noir:
        if (minuteur >= DUREE_NOIR)
        {
            changerPhase(PhaseTransition::Projecteurs);
        }
        break;
    case PhaseTransition::Projecteurs:
        allumerProjecteurs();
        break;
    case PhaseTransition::ArriveeMiku:
        arriveeMiku();
        break;
    case PhaseTransition::Finie:
        break;
    }
}

// Le trou noir descend avec le décor jusqu'au centre de l'aire
void Transition::arriveeTrouNoir(float duree)
{
    yTrouNoir += VITESSE_TROU_NOIR * duree;
    if (yTrouNoir >= CENTRE_AIRE_Y)
    {
        yTrouNoir = CENTRE_AIRE_Y;
        changerPhase(PhaseTransition::Recentrage);
    }
}

// Miku glisse sous le trou noir
void Transition::recentrage()
{
    const float t = avancement(minuteur, DUREE_RECENTRAGE);
    positionMiku =
        interpoler(positionDepart, {CENTRE_AIRE_X, CENTRE_AIRE_Y + ECART_MIKU_TROU_NOIR}, t);
    if (t >= 1.0f)
    {
        changerPhase(PhaseTransition::Depart);
    }
}

// Miku est aspirée en rapetissant, l'écran passe au noir
void Transition::depart()
{
    const float t = avancement(minuteur, DUREE_DEPART);
    positionMiku = interpoler(positionDepart, {CENTRE_AIRE_X, yTrouNoir}, t);
    echelleMiku = 1.0f - t;
    alphaNoir = t;
    if (t >= 1.0f)
    {
        changerPhase(PhaseTransition::Noir);
    }
}

// Une paire de projecteurs de plus à chaque fois, la scène apparaît peu à peu
void Transition::allumerProjecteurs()
{
    if (minuteur < DUREE_PROJECTEUR)
    {
        return;
    }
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

// Miku monte depuis le bas jusqu'à sa place, le noir disparaît
void Transition::arriveeMiku()
{
    const float t = avancement(minuteur, DUREE_ARRIVEE_MIKU);
    positionMiku = interpoler(positionDepart, positionArrivee, t);
    alphaNoir = interpoler(1.0f - ALPHA_NOIR_PAR_PAIRE * NOMBRE_PAIRES_PROJECTEURS, 0.0f, t);
    if (t >= 1.0f)
    {
        changerPhase(PhaseTransition::Finie);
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
