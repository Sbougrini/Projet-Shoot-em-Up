#include "boss.hpp"
#include <cmath>
#include <cstdlib>
#include <algorithm>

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

Vecteur2 nouvelleDestinationRage()
{
    return {auHasard(ZONE_RAGE_X_MIN, ZONE_RAGE_X_MAX),
            auHasard(ZONE_RAGE_Y_MIN, ZONE_RAGE_Y_MAX)};
}

} // namespace

void Boss::activer(TypeBoss typeBoss)
{
    typeBoss = TypeBoss::Boss1;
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
        if (estEnRage())
        {
            const float dx = destinationRage.x - position.x;
            const float dy = destinationRage.y - position.y;
            const float distance = std::sqrt(dx * dx + dy * dy);
            const float pas = VITESSE_RAGE * duree;

            if (distance <= pas)
            {
                position = destinationRage;
                destinationRage = nouvelleDestinationRage();
            }
            else
            {
                position.x += dx / distance * pas;
                position.y += dy / distance * pas;
            }
        }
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
                angleTrou = nouvelAngleTrou();
                anneauRageTire = false;
                minuteur = 0.0f;
            }
            break;
        case EtatAttaque::Repos:
            if (minuteur >= (estEnRage() ? DUREE_REPOS_RAGE : DUREE_REPOS))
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
            destinationRage = nouvelleDestinationRage();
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

bool Boss::annonceAnneauRage() const
{
    return estEnRage() && etatAttaque == EtatAttaque::Repos && !anneauRageTire;
}

bool Boss::peutTirerAnneauRage() const
{
    return annonceAnneauRage() && minuteur >= DUREE_ANNONCE_RAGE;
}

void Boss::tirerAnneauRage()
{
    anneauRageTire = true;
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

TypeBoss Boss::getType() const
{
    return typeBoss;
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

float Boss::getProgressionTransition() const
{
    return std::min(1.0f, minuteur / DUREE_TRANSITION);
}

void Boss::commencerAttaque()
{
    etatAttaque = EtatAttaque::Avertissement;
    minuteur = 0.0f;
    angleTrou = nouvelAngleTrou();
    decalageGrille = {auHasard(0, ESPACEMENT_GRILLE), auHasard(0, ESPACEMENT_GRILLE)};
}
