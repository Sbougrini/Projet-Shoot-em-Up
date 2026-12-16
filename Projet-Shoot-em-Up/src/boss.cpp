#include "boss.hpp"
#include <algorithm>
#include <cmath>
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

Vecteur2 nouvelleDestinationRage()
{
    return {auHasard(ZONE_RAGE_X_MIN, ZONE_RAGE_X_MAX),
            auHasard(ZONE_RAGE_Y_MIN, ZONE_RAGE_Y_MAX)};
}

} // namespace

void Boss::activer(TypeBoss type)
{
    typeBoss = type;
    position = {AIRE_X + AIRE_LARGEUR / 2, AIRE_Y - RAYON_BOSS};
    cible = {AIRE_X + AIRE_LARGEUR / 2, AIRE_Y + 140};
    pv = PV_BOSS;
    pvMax = PV_BOSS;
    phase = PhaseBoss::Entree;
    etatAttaque = EtatAttaque::Avertissement;
    minuteur = 0.0f;
    actif = true;
    attaqueEnCours = AttaqueBoss2::Champ;
}

void Boss::mettreAJour(float duree)
{
    if (!actif)
    {
        return;
    }
    minuteur += duree;
    minuteurChamp = std::max(0.0f, minuteurChamp - duree);
    minuteurGrappe = std::max(0.0f, minuteurGrappe - duree);
    minuteurCascade = std::max(0.0f, minuteurCascade - duree);
    minuteurFusee = std::max(0.0f, minuteurFusee - duree);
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
            if (typeBoss == TypeBoss::Boss1 && phase == PhaseBoss::Phase2 &&
                minuteur >= DUREE_GRILLE)
            {
                etatAttaque = EtatAttaque::Repos;
                angleTrou = nouvelAngleTrou();
                anneauRageTire = false;
                minuteur = 0.0f;
            }
            // Boss 2, phase 2 : la cascade dure DUREE_CASCADE
            if (typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase2 &&
                minuteur >= DUREE_CASCADE)
            {
                etatAttaque = EtatAttaque::Repos;
                minuteur = 0.0f;
            }
            if (typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase1 &&
                ((attaqueEnCours == AttaqueBoss2::Champ && minuteur >= DUREE_CHAMP) ||
                 (attaqueEnCours == AttaqueBoss2::Grappes &&
                  grappesTirees >= NOMBRE_GRAPPES)))
            {
                etatAttaque = EtatAttaque::Repos;
                minuteur = 0.0f;
            }
            // Boss 2, phase 1 : l'attaque "Note" (4 notes : dessin -> recul -> lancement)
            if (typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase1 &&
                attaqueEnCours == AttaqueBoss2::Note)
            {
                minuteurNote += duree;

                if (etapeNote == EtapeNote::Dessin && pointsPoses >= NOMBRE_POINTS_NOTE)
                {
                    // Les 27 points sont posés : la note recule (Monde calcule la
                    // direction)
                    etapeNote = EtapeNote::Recul;
                    minuteurNote = 0.0f;
                    reculDemande = true;
                }
                else if (etapeNote == EtapeNote::Recul &&
                         minuteurNote >= DUREE_RECUL_NOTE)
                {
                    // Fin du recul : on lance CETTE note (on retient son groupe AVANT de
                    // passer à la note suivante, qui aura un nouveau numéro)
                    groupeALancer = numeroGroupe;
                    lancementDemande = true;
                    ++notesLancees;

                    if (notesLancees < NOMBRE_NOTES)
                    {
                        // Note suivante : nouveau groupe, nouveau dessin
                        etapeNote = EtapeNote::Dessin;
                        pointsPoses = 0;
                        minuteurNote = 0.0f;
                        ++numeroGroupe;
                    }
                    else
                    {
                        // Les 4 notes sont parties : fin de l'attaque
                        etatAttaque = EtatAttaque::Repos;
                        minuteur = 0.0f;
                    }
                }
            }
            break;
        case EtatAttaque::Repos:
            if (minuteur >= (estEnRage() ? DUREE_REPOS_RAGE : DUREE_REPOS))
            {
                if (typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase1)
                {
                    attaqueEnCours = static_cast<AttaqueBoss2>(
                        (static_cast<int>(attaqueEnCours) + 1) % 3);
                }
                commencerAttaque();
            }
            break;
        }
        break;
    case PhaseBoss::Transition:
        if (minuteur >= DUREE_TRANSITION)
        {
            phase = PhaseBoss::Phase2;
            if (typeBoss == TypeBoss::Boss1)
            {
                destinationRage = nouvelleDestinationRage();
            }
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
    if (!actif || etatAttaque != EtatAttaque::Salve || phase != PhaseBoss::Phase1)
    {
        return false;
    }
    if (typeBoss == TypeBoss::Boss2)
    {
        return false;
    }
    return true;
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

bool Boss::peutTirerChamp() const
{
    if (typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase1 &&
        etatAttaque == EtatAttaque::Salve && attaqueEnCours == AttaqueBoss2::Champ &&
        minuteurChamp <= 0)
    {
        return true;
    }
    return false;
}

void Boss::tirerChamp()
{
    minuteurChamp = INTERVALLE_CHAMP;
}

bool Boss::peutTirerCascade() const
{
    return typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase2 &&
           etatAttaque == EtatAttaque::Salve && minuteurCascade <= 0;
}

void Boss::tirerCascade()
{
    minuteurCascade = INTERVALLE_CASCADE;
}

bool Boss::peutLancerFusee() const
{
    return typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase2 &&
           etatAttaque == EtatAttaque::Salve && pvSousLeQuart() && minuteurFusee <= 0;
}

void Boss::lancerFusee()
{
    minuteurFusee = INTERVALLE_FUSEE;
}

bool Boss::peutTirerGrappe() const
{
    if (typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase1 &&
        etatAttaque == EtatAttaque::Salve && attaqueEnCours == AttaqueBoss2::Grappes &&
        minuteurGrappe <= 0 && grappesTirees < NOMBRE_GRAPPES)
    {
        return true;
    }
    return false;
}

void Boss::tirerGrappe()
{
    minuteurGrappe = INTERVALLE_GRAPPES;
    ++grappesTirees;
}

bool Boss::peutPoserPointNote() const
{
    if (typeBoss == TypeBoss::Boss2 && phase == PhaseBoss::Phase1 &&
        etatAttaque == EtatAttaque::Salve && attaqueEnCours == AttaqueBoss2::Note &&
        pointsPoses < NOMBRE_POINTS_NOTE &&
        minuteurNote >= pointsPoses * INTERVALLE_POINT_NOTE &&
        etapeNote == EtapeNote::Dessin)
    {
        return true;
    }
    return false;
}

void Boss::poserPointNote()
{
    ++pointsPoses;
}

bool Boss::reculEstDemande() const
{
    return reculDemande;
}

void Boss::reculFait()
{
    reculDemande = false;
}

bool Boss::lancementEstDemande() const
{
    return lancementDemande;
}

void Boss::lancementFait()
{
    lancementDemande = false;
}

int Boss::getNumeroGroupe() const
{
    return numeroGroupe;
}

int Boss::getGroupeALancer() const
{
    return groupeALancer;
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
    return typeBoss == TypeBoss::Boss1 && phase == PhaseBoss::Phase2 && pvSousLeQuart();
}

bool Boss::pvSousLeQuart() const
{
    return pv <= pvMax / 4;
}

Vecteur2 Boss::getDecalageGrille() const
{
    return decalageGrille;
}

float Boss::getProgressionTransition() const
{
    return std::min(1.0f, minuteur / DUREE_TRANSITION);
}

int Boss::getPointsPoses() const
{
    return pointsPoses;
}

void Boss::commencerAttaque()
{
    etatAttaque = EtatAttaque::Avertissement;
    minuteur = 0.0f;
    angleTrou = nouvelAngleTrou();
    decalageGrille = {auHasard(0, ESPACEMENT_GRILLE), auHasard(0, ESPACEMENT_GRILLE)};
    grappesTirees = 0;
    minuteurGrappe = 0.0f;
    minuteurCascade = 0.0f;
    minuteurFusee = 0.0f;

    // Remise à zéro de l'attaque "Note" (et un nouveau groupe pour sa première note)
    etapeNote = EtapeNote::Dessin;
    notesLancees = 0;
    pointsPoses = 0;
    minuteurNote = 0.0f;
    ++numeroGroupe;
    reculDemande = false;
    lancementDemande = false;
}
