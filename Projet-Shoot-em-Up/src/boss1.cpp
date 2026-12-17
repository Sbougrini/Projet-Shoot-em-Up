#include "boss1.hpp"
#include "outils.hpp"
#include <cmath>

namespace
{
Vecteur2 nouvelleDestinationRage()
{
    return {auHasard(ZONE_RAGE_X_MIN, ZONE_RAGE_X_MAX),
            auHasard(ZONE_RAGE_Y_MIN, ZONE_RAGE_Y_MAX)};
}

} // namespace

Boss1::Boss1(bool estActif) : Boss(TypeBoss::Boss1, estActif)
{
}

// En rage : se déplace d'un point au hasard à un autre
void Boss1::deplacer(float duree)
{
    if (!estEnRage())
    {
        return;
    }
    const float dx = destinationRage.x - position.x;
    const float dy = destinationRage.y - position.y;
    const float distance = std::sqrt(dx * dx + dy * dy);
    const float pas = VITESSE_RAGE * duree;
    if (distance <= pas)
    {
        position = destinationRage;
        destinationRage = nouvelleDestinationRage();
        return;
    }
    position.x += dx / distance * pas;
    position.y += dy / distance * pas;
}

// Phase 2 : la grille de lasers dure DUREE_GRILLE (en phase 1, l'anneau finit la salve)
void Boss1::mettreAJourSalve(float)
{
    if (phase == PhaseBoss::Phase2 && minuteur >= DUREE_GRILLE)
    {
        finirSalve();
        angleTrou = auHasard(45.0f * DEGRE, 135.0f * DEGRE);
        anneauRageTire = false;
    }
}

float Boss1::dureeRepos() const
{
    return estEnRage() ? DUREE_REPOS_RAGE : DUREE_REPOS;
}

void Boss1::entrerPhase2()
{
    destinationRage = nouvelleDestinationRage();
}

void Boss1::tirer(Tireur &tireur)
{
    // Phase 1 : un anneau troué, puis repos
    if (etatAttaque == EtatAttaque::Salve && phase == PhaseBoss::Phase1)
    {
        tireur.tirerAnneauTroue(position, NOMBRE_BALLES_PHASE_1, VITESSE_BALLES_PHASE_1,
                                angleTrou, LARGEUR_TROU_PHASE_1, CouleurNote::Turquoise);
        finirSalve();
    }
    // Rage : un anneau plus dense pendant le repos, après une annonce
    if (annonceAnneauRage() && minuteur >= DUREE_ANNONCE_RAGE)
    {
        tireur.tirerAnneauTroue(position, NOMBRE_BALLES_PHASE_2, VITESSE_BALLES_PHASE_2,
                                angleTrou, LARGEUR_TROU_PHASE_2, CouleurNote::Turquoise);
        anneauRageTire = true;
    }
}

bool Boss1::annonceAnneauRage() const
{
    return estEnRage() && etatAttaque == EtatAttaque::Repos && !anneauRageTire;
}

bool Boss1::estEnRage() const
{
    return phase == PhaseBoss::Phase2 && pvSousLeQuart();
}
