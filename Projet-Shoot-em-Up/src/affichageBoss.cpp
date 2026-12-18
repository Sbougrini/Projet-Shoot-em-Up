#include "affichageBoss.hpp"
#include "constantes.hpp"
#include <array>
#include <cmath>
#include <vector>

namespace
{
// La tête du boss selon son type et sa phase
SDL_Texture *choisirTeteBoss(const Boss &boss, const TexturesMonde &textures)
{
    const PhaseBoss phase = boss.getPhase();
    if (boss.getType() == TypeBoss::Boss1)
    {
        // En transition, les deux visages alternent
        const bool premiereMoitie = std::fmod(boss.getMinuteur(), 0.2f) < 0.1f;
        const bool visagePhase2 =
            phase == PhaseBoss::Phase2 || (phase == PhaseBoss::Transition && !premiereMoitie);
        return visagePhase2 ? textures.boss1Phase2 : textures.boss1Phase1;
    }
    if (phase == PhaseBoss::Transition)
    {
        return textures.boss2Transition;
    }
    return phase == PhaseBoss::Phase2 ? textures.boss2Phase2 : textures.boss2Phase1;
}

// Onde de choc pendant la transition de phase
void dessinerOnde(SDL_Renderer *rendu, const Boss &boss)
{
    const float progression = boss.getProgressionTransition();
    const float rayon = progression * RAYON_ONDE_MAX;
    const Vecteur2 centre = boss.getPosition();
    std::array<SDL_FPoint, SEGMENTS_ONDE + 1> points = {};
    for (int i = 0; i <= SEGMENTS_ONDE; ++i)
    {
        const float angle = static_cast<float>(i) * (2 * PI) / SEGMENTS_ONDE;
        points[i] = {centre.x + std::cos(angle) * rayon, centre.y + std::sin(angle) * rayon};
    }
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(rendu, 57, 197, 187, static_cast<Uint8>(255 * (1 - progression)));
    SDL_RenderLines(rendu, points.data(), SEGMENTS_ONDE + 1);
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
}

bool annonceUneSalve(const Boss &boss)
{
    const bool avertissement = boss.getEtatAttaque() == EtatAttaque::Avertissement;
    return (boss.getPhase() == PhaseBoss::Phase1 && avertissement) ||
           (boss.getType() == TypeBoss::Boss2 && boss.getPhase() == PhaseBoss::Phase2 &&
            avertissement) ||
           boss.annonceAnneauRage();
}

// Cercle pointillé qui annonce la salve (avec le trou de l'anneau pour le boss 1)
void dessinerAvertissement(SDL_Renderer *rendu, const Boss &boss)
{
    const bool enPhase2 = boss.getPhase() == PhaseBoss::Phase2;
    const int nombrePoints = enPhase2 ? NOMBRE_BALLES_PHASE_2 : NOMBRE_BALLES_PHASE_1;
    const float largeurTrou = (boss.getType() == TypeBoss::Boss2) ? 0.0f
                              : enPhase2                        ? LARGEUR_TROU_PHASE_2
                                                                : LARGEUR_TROU_PHASE_1;
    const Vecteur2 centre = boss.getPosition();
    const float ecart = 2 * PI / nombrePoints;
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 120);
    for (int i = 0; i < nombrePoints; ++i)
    {
        const float angle = static_cast<float>(i) * ecart;
        if (std::fabs(angle - boss.getAngleTrou()) < largeurTrou / 2)
        {
            continue;
        }
        const SDL_FRect point{centre.x + std::cos(angle) * RAYON_AVERTISSEMENT - 2.0f,
                              centre.y + std::sin(angle) * RAYON_AVERTISSEMENT - 2.0f, 4.0f,
                              4.0f};
        SDL_RenderFillRect(rendu, &point);
    }
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
}

// Positions des lignes de la grille sur un axe (en évitant les bords)
std::vector<float> lignesGrille(float debut, float longueur, float decalage)
{
    std::vector<float> lignes;
    for (float p = debut + decalage; p < debut + longueur; p += ESPACEMENT_GRILLE)
    {
        if (p >= debut + MARGE_GRILLE && p <= debut + longueur - MARGE_GRILLE)
        {
            lignes.push_back(p);
        }
    }
    return lignes;
}

// Les « bouches » au bout de chaque laser
void dessinerPortail(SDL_Renderer *rendu, SDL_Texture *texLaser, Uint64 caseLaser,
                     Vecteur2 centre, double angle)
{
    const float echelle = LARGEUR_LASER / HAUTEUR_TRANCHE_LASER;
    const float largeur = LARGEUR_BOUCHE_LASER * echelle;
    const float hauteur = HAUTEUR_CASE_LASER * echelle;
    const SDL_FRect source{static_cast<float>(caseLaser) * LARGEUR_CASE_LASER, 0.0f,
                           LARGEUR_BOUCHE_LASER, HAUTEUR_CASE_LASER};
    const SDL_FRect destination{centre.x - largeur / 2, centre.y - hauteur / 2, largeur,
                                hauteur};
    SDL_RenderTextureRotated(rendu, texLaser, &source, &destination, angle, nullptr,
                             SDL_FLIP_NONE);
}

// Grille active : une tranche du laser étirée, avec un portail à chaque bout
void dessinerLasers(SDL_Renderer *rendu, Vecteur2 decalage, SDL_Texture *laser)
{
    const Uint64 caseLaser = (SDL_GetTicks() / 50) % NOMBRE_CASES_LASER;
    const SDL_FRect tranche{static_cast<float>(caseLaser) * LARGEUR_CASE_LASER + X_TRANCHE_LASER,
                            Y_TRANCHE_LASER, 1.0f, HAUTEUR_TRANCHE_LASER};
    const float demiPortail = LARGEUR_BOUCHE_LASER * (LARGEUR_LASER / HAUTEUR_TRANCHE_LASER) / 2;
    const float longueurVerticale = AIRE_HAUTEUR - 2 * demiPortail;
    for (const float x : lignesGrille(AIRE_X, AIRE_LARGEUR, decalage.x))
    {
        const SDL_FRect laserVertical{x - longueurVerticale / 2,
                                      CENTRE_AIRE_Y - LARGEUR_LASER / 2, longueurVerticale,
                                      LARGEUR_LASER};
        SDL_RenderTextureRotated(rendu, laser, &tranche, &laserVertical, 90.0, nullptr,
                                 SDL_FLIP_NONE);
        dessinerPortail(rendu, laser, caseLaser, {x, AIRE_Y + demiPortail}, 90.0);
        dessinerPortail(rendu, laser, caseLaser, {x, AIRE_Y + AIRE_HAUTEUR - demiPortail}, 270.0);
    }
    for (const float y : lignesGrille(AIRE_Y, AIRE_HAUTEUR, decalage.y))
    {
        const SDL_FRect laserHorizontal{AIRE_X + demiPortail, y - LARGEUR_LASER / 2,
                                        AIRE_LARGEUR - 2 * demiPortail, LARGEUR_LASER};
        SDL_RenderTexture(rendu, laser, &tranche, &laserHorizontal);
        dessinerPortail(rendu, laser, caseLaser, {AIRE_X + demiPortail, y}, 0.0);
        dessinerPortail(rendu, laser, caseLaser, {AIRE_X + AIRE_LARGEUR - demiPortail, y}, 180.0);
    }
}

// Avertissement : de fines lignes rouges là où les lasers vont apparaître
void dessinerLignesGrille(SDL_Renderer *rendu, Vecteur2 decalage)
{
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(rendu, 255, 80, 80, 90);
    for (const float x : lignesGrille(AIRE_X, AIRE_LARGEUR, decalage.x))
    {
        const SDL_FRect ligneVerticale{x - 0.5f, AIRE_Y, 1.0f, AIRE_HAUTEUR};
        SDL_RenderFillRect(rendu, &ligneVerticale);
    }
    for (const float y : lignesGrille(AIRE_Y, AIRE_HAUTEUR, decalage.y))
    {
        const SDL_FRect ligneHorizontale{AIRE_X, y - 0.5f, AIRE_LARGEUR, 1.0f};
        SDL_RenderFillRect(rendu, &ligneHorizontale);
    }
    SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
}

// Grille du boss 1 en phase 2 : annoncée, puis active pendant la salve
void dessinerGrille(SDL_Renderer *rendu, const Boss &boss, SDL_Texture *laser)
{
    const EtatAttaque etat = boss.getEtatAttaque();
    if (boss.getType() != TypeBoss::Boss1 || boss.getPhase() != PhaseBoss::Phase2 ||
        etat == EtatAttaque::Repos)
    {
        return;
    }
    if (etat == EtatAttaque::Salve)
    {
        dessinerLasers(rendu, boss.getDecalageGrille(), laser);
    }
    else
    {
        dessinerLignesGrille(rendu, boss.getDecalageGrille());
    }
}

} // namespace

void dessinerTete(SDL_Renderer *rendu, SDL_Texture *tete, Vecteur2 centre, float taille,
                  bool grisee)
{
    if (grisee)
    {
        SDL_SetTextureColorMod(tete, 140, 140, 140);
    }
    const SDL_FRect destination{centre.x - taille / 2, centre.y - taille / 2, taille, taille};
    SDL_RenderTexture(rendu, tete, nullptr, &destination);
    SDL_SetTextureColorMod(tete, 255, 255, 255);
}

void dessinerBoss(SDL_Renderer *rendu, const Boss &boss, const TexturesMonde &textures)
{
    if (!boss.estActif())
    {
        return;
    }
    // Pendant l'entrée, le boss est invulnérable : tête grisée
    dessinerTete(rendu, choisirTeteBoss(boss, textures), boss.getPosition(), TAILLE_TETE_BOSS,
                 boss.getPhase() == PhaseBoss::Entree);
    if (boss.getPhase() == PhaseBoss::Transition)
    {
        dessinerOnde(rendu, boss);
    }
    if (annonceUneSalve(boss))
    {
        dessinerAvertissement(rendu, boss);
    }
    dessinerGrille(rendu, boss, textures.laser);
}
