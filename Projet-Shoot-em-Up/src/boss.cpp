#include "boss.hpp"
#include <cstdlib>

namespace
{

float auHasard(float min, float max)
{
    const float t = static_cast<float>(std::rand()) / RAND_MAX;
    return min + (max - min) * t;
}

float nouvelAngleTrou()
{
    return auHasard(45.0f * DEGRE, 135.0f * DEGRE);
}

} // namespace

void Boss::activer()
{
    position = {AIRE_X + AIRE_LARGEUR / 2, AIRE_Y - RAYON_BOSS};
    cible = {AIRE_X + AIRE_LARGEUR / 2, AIRE_Y + 140};
    pv = PV_BOSS;
    pvMax = PV_BOSS;
    phase = PhaseBoss::Entree;
    etatAttaque = EtatAttaque::Avertissement;
    minuteur = 0.0f;
    actif = true;
}

void Boss::mettreAJour(float duree)
{
    if (!actif)
    {
        return;
    }
    minuteur += duree;
    switch (phase)
    {
    case PhaseBoss::Entree:
        position.y += VITESSE_ENTREE_BOSS * duree;
        if (position.y >= cible.y)
        {
            position.y = cible.y;
            phase = PhaseBoss::Phase1;
            commencerAttaque();
        }
        break;
    case PhaseBoss::Phase1:
    case PhaseBoss::Phase2:
        switch (etatAttaque)
        {
        case EtatAttaque::Avertissement:
            if (minuteur >= DUREE_AVERTISSEMENT)
            {
                etatAttaque = EtatAttaque::Salve;
                minuteur = 0.0f;
            }
            break;
        case EtatAttaque::Salve:
            if (phase == PhaseBoss::Phase2 && minuteur >= DUREE_GRILLE)
            {
                etatAttaque = EtatAttaque::Repos;
                minuteur = 0.0f;
            }
            break;
        case EtatAttaque::Repos:
            if (minuteur >= DUREE_REPOS)
            {
                commencerAttaque();
            }
            break;
        }
        break;
    case PhaseBoss::Transition:
        if (minuteur >= DUREE_TRANSITION)
        {
            phase = PhaseBoss::Phase2;
            commencerAttaque();
        }
        break;
    case PhaseBoss::Detruit:
        break;
    }
}

bool Boss::toucher()
{
    if (!estVulnerable())
    {
        return false;
    }

    --pv;

    if (pv <= 0)
    {
        pv = 0;
        phase = PhaseBoss::Detruit;
        actif = false;
        return true;
    }
    else if (phase == PhaseBoss::Phase1 && pv <= pvMax / 2)
    {
        phase = PhaseBoss::Transition;
        minuteur = 0.0f;
    }

    return false;
}

bool Boss::peutTirer() const
{
    if (actif && etatAttaque == EtatAttaque::Salve && phase == PhaseBoss::Phase1)
    {
        return true;
    }
    return false;
}

void Boss::tirer()
{
    etatAttaque = EtatAttaque::Repos;
    minuteur = 0.0f;
}

bool Boss::estActif() const
{
    return actif;
}

bool Boss::estDetruit() const
{
    return phase == PhaseBoss::Detruit;
}

bool Boss::estVulnerable() const
{
    return actif && (phase == PhaseBoss::Phase1 || phase == PhaseBoss::Phase2);
}

Vecteur2 Boss::getPosition() const
{
    return position;
}

float Boss::getRayon() const
{
    return RAYON_BOSS;
}

int Boss::getPv() const
{
    return pv;
}

int Boss::getPvMax() const
{
    return pvMax;
}

PhaseBoss Boss::getPhase() const
{
    return phase;
}

EtatAttaque Boss::getEtatAttaque() const
{
    return etatAttaque;
}

float Boss::getAngleTrou() const
{
    return angleTrou;
}

float Boss::getMinuteur() const
{
    return minuteur;
}

bool Boss::estEnRage() const
{
    return phase == PhaseBoss::Phase2 && pv <= pvMax / 4;
}

Vecteur2 Boss::getDecalageGrille() const
{
    return decalageGrille;
}

void Boss::commencerAttaque()
{
    etatAttaque = EtatAttaque::Avertissement;
    minuteur = 0.0f;
    angleTrou = nouvelAngleTrou();
    decalageGrille = {auHasard(0, ESPACEMENT_GRILLE), auHasard(0, ESPACEMENT_GRILLE)};
}
