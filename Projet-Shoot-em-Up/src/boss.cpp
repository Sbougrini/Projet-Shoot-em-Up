#include "boss.hpp"
#include "boss1.hpp"
#include "boss2.hpp"
#include "outils.hpp"
#include <algorithm>

Boss::Boss(TypeBoss typeBoss, bool estActif)
    : position{CENTRE_AIRE_X, AIRE_Y - RAYON_BOSS}, type(typeBoss),
      cible{CENTRE_AIRE_X, Y_POSITION_BOSS}, actif(estActif)
{
}

void Boss::mettreAJour(float duree, Tireur &tireur)
{
    if (!actif)
    {
        return;
    }
    minuteur += duree;
    avancerMinuteurs(duree);
    switch (phase)
    {
    case PhaseBoss::Entree:
        mettreAJourEntree(duree);
        break;
    case PhaseBoss::Phase1:
    case PhaseBoss::Phase2:
        mettreAJourCombat(duree);
        break;
    case PhaseBoss::Transition:
        mettreAJourTransition();
        break;
    case PhaseBoss::Detruit:
        break;
    }
    tirer(tireur);
}

// Descend jusqu'à sa place, puis commence à attaquer
void Boss::mettreAJourEntree(float duree)
{
    position.y += VITESSE_ENTREE_BOSS * duree;
    if (position.y >= cible.y)
    {
        position.y = cible.y;
        phase = PhaseBoss::Phase1;
        commencerAttaque();
    }
}

// Cycle d'attaque : avertissement, salve, repos
void Boss::mettreAJourCombat(float duree)
{
    deplacer(duree);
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
        mettreAJourSalve(duree);
        break;
    case EtatAttaque::Repos:
        if (minuteur >= dureeRepos())
        {
            attaqueSuivante();
            commencerAttaque();
        }
        break;
    }
}

void Boss::mettreAJourTransition()
{
    if (minuteur >= DUREE_TRANSITION)
    {
        phase = PhaseBoss::Phase2;
        entrerPhase2();
        commencerAttaque();
    }
}

void Boss::commencerAttaque()
{
    etatAttaque = EtatAttaque::Avertissement;
    minuteur = 0.0f;
    angleTrou = auHasard(45.0f * DEGRE, 135.0f * DEGRE);
    decalageGrille = {auHasard(0, ESPACEMENT_GRILLE), auHasard(0, ESPACEMENT_GRILLE)};
    reinitialiserAttaque();
}

void Boss::finirSalve()
{
    etatAttaque = EtatAttaque::Repos;
    minuteur = 0.0f;
}

// Vrai seulement pour le coup qui le détruit ; à 50 % : transition vers la phase 2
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
    if (phase == PhaseBoss::Phase1 && pv <= pvMax / 2)
    {
        phase = PhaseBoss::Transition;
        minuteur = 0.0f;
    }
    return false;
}

// Comportements par défaut (une classe fille les remplace si besoin)
void Boss::avancerMinuteurs(float)
{
}

void Boss::deplacer(float)
{
}

float Boss::dureeRepos() const
{
    return DUREE_REPOS;
}

void Boss::attaqueSuivante()
{
}

void Boss::entrerPhase2()
{
}

void Boss::reinitialiserAttaque()
{
}

bool Boss::annonceAnneauRage() const
{
    return false;
}

bool Boss::pvSousLeQuart() const
{
    return pv <= pvMax / 4;
}

bool Boss::estVulnerable() const
{
    return actif && (phase == PhaseBoss::Phase1 || phase == PhaseBoss::Phase2);
}

bool Boss::estActif() const
{
    return actif;
}

bool Boss::estDetruit() const
{
    return phase == PhaseBoss::Detruit;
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
    return type;
}

float Boss::getAngleTrou() const
{
    return angleTrou;
}

float Boss::getMinuteur() const
{
    return minuteur;
}

Vecteur2 Boss::getDecalageGrille() const
{
    return decalageGrille;
}

float Boss::getProgressionTransition() const
{
    return std::min(1.0f, minuteur / DUREE_TRANSITION);
}

std::unique_ptr<Boss> creerBoss(TypeBoss type)
{
    if (type == TypeBoss::Boss2)
    {
        return std::make_unique<Boss2>(true);
    }
    return std::make_unique<Boss1>(true);
}

std::unique_ptr<Boss> creerBossInactif()
{
    return std::make_unique<Boss1>(false);
}
