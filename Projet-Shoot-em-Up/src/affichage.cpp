#include "affichage.hpp"
#include "constantes.hpp"
#include "joueur.hpp"
#include <array>
#include <cmath>

namespace
{
constexpr std::array<int, 11> CASES_VOL_NOTE{0, 1, 2, 3, 4, 13, 14, 15, 16, 17, 18};
constexpr Uint64 IMAGES_PAR_SECONDE_NOTE = 12;
constexpr float TAILLE_CASE_NOTE = 32.0f;
constexpr float TAILLE_CASE_NOTE_ENNEMI = 16.0f;
constexpr int IMAGES_PAR_GROUPE = 4;
constexpr float ECHELLE_NOTE_ENNEMI = 2.5f;
constexpr float LARGEUR_CASE_LASER = 318.0f;
constexpr Uint64 NOMBRE_CASES_LASER = 12;
constexpr float X_TRANCHE_LASER = 250.f;
constexpr float Y_TRANCHE_LASER = 35.0f;
constexpr float HAUTEUR_TRANCHE_LASER = 75.0f;
constexpr float LARGEUR_LASER = 12.0f;
constexpr float LARGEUR_BOUCHE_LASER = 160.0f;
constexpr float HAUTEUR_CASE_LASER = 145.0f;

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

} // namespace

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde, const TexturesMonde &textures)
{
    const SDL_Rect zone{static_cast<int>(AIRE_X), static_cast<int>(AIRE_Y),
                        static_cast<int>(AIRE_LARGEUR), static_cast<int>(AIRE_HAUTEUR)};
    SDL_SetRenderClipRect(rendu, &zone);

    // Les ennemis actifs : carrés rouges
    for (const Ennemi &ennemi : monde.getEnnemis())
    {
        if (!ennemi.estActif())
        {
            continue;
        }
        const Vecteur2 positionEnnemi = ennemi.getPosition();
        const float rayonEnnemi = ennemi.getRayon();

        // Le Viseur a un visage : on dessine la photo à la place du carré
        if (ennemi.getType() == TypeEnnemi::Viseur)
        {
            const SDL_FRect destinationTete{positionEnnemi.x - TAILLE_TETE_ENNEMI / 2,
                                            positionEnnemi.y - TAILLE_TETE_ENNEMI / 2,
                                            TAILLE_TETE_ENNEMI, TAILLE_TETE_ENNEMI};
            SDL_RenderTexture(rendu, textures.ennemiViseur, nullptr, &destinationTete);
            continue; // on saute le carré de couleur
        }

        const SDL_FRect carre{positionEnnemi.x - rayonEnnemi,
                              positionEnnemi.y - rayonEnnemi, 2 * rayonEnnemi,
                              2 * rayonEnnemi};

        // Une couleur par type, pour reconnaître les ennemis (CDC : silhouettes
        // reconnaissables)
        switch (ennemi.getType())
        {
        case TypeEnnemi::Droit:
            SDL_SetRenderDrawColor(rendu, 230, 60, 60, 255); // rouge
            break;
        case TypeEnnemi::Oscillant:
            SDL_SetRenderDrawColor(rendu, 70, 200, 90, 255); // vert
            break;
        case TypeEnnemi::Viseur:
            SDL_SetRenderDrawColor(rendu, 255, 150, 40, 255); // orange
            break;
        }
        SDL_RenderFillRect(rendu, &carre);
    }

    const Boss &boss = monde.getBoss();
    if (boss.estActif())
    {
        const PhaseBoss phaseBoss = boss.getPhase();
        const Vecteur2 positionBoss = boss.getPosition();
        const float rayonBoss = boss.getRayon();

        const bool premiereMoitie = std::fmod(boss.getMinuteur(), 0.2f) < 0.1f;

        if (boss.getType() == TypeBoss::Boss1)
        {
            // Boss 1 : la tête change avec la phase
            SDL_Texture *tete = textures.boss1Phase1;
            if (phaseBoss == PhaseBoss::Phase2 ||
                (phaseBoss == PhaseBoss::Transition && !premiereMoitie))
            {
                tete = textures.boss1Phase2; // en transition : les deux visages alternent
            }

            // Pendant l'entrée, le boss est invulnérable : tête grisée
            if (phaseBoss == PhaseBoss::Entree)
            {
                SDL_SetTextureColorMod(tete, 140, 140, 140);
            }

            const SDL_FRect destinationTete{positionBoss.x - TAILLE_TETE_BOSS / 2,
                                            positionBoss.y - TAILLE_TETE_BOSS / 2,
                                            TAILLE_TETE_BOSS, TAILLE_TETE_BOSS};
            SDL_RenderTexture(rendu, tete, nullptr,
                              &destinationTete); // nullptr : toute l'image

            SDL_SetTextureColorMod(tete, 255, 255, 255); // on remet la couleur normale
        }
        else
        {
            // Boss 2 : une expression par moment du combat
            SDL_Texture *tete = textures.boss2Phase1;
            if (phaseBoss == PhaseBoss::Transition)
            {
                tete = textures.boss2Transition;
            }
            else if (phaseBoss == PhaseBoss::Phase2)
            {
                tete = textures.boss2Phase2;
            }

            // Pendant l'entrée, le boss est invulnérable : tête grisée
            if (phaseBoss == PhaseBoss::Entree)
            {
                SDL_SetTextureColorMod(tete, 140, 140, 140);
            }

            const SDL_FRect destinationTete{positionBoss.x - TAILLE_TETE_BOSS / 2,
                                            positionBoss.y - TAILLE_TETE_BOSS / 2,
                                            TAILLE_TETE_BOSS, TAILLE_TETE_BOSS};
            SDL_RenderTexture(rendu, tete, nullptr, &destinationTete);

            SDL_SetTextureColorMod(tete, 255, 255, 255); // on remet la couleur normale
        }

        if (boss.getPhase() == PhaseBoss::Transition)
        {
            const float progression = boss.getProgressionTransition();
            const float rayon = progression * RAYON_ONDE_MAX;
            const Uint8 alpha = static_cast<Uint8>(255 * (1 - progression));

            std::array<SDL_FPoint, SEGMENTS_ONDE + 1> points = {};
            for (int i = 0; i <= SEGMENTS_ONDE; ++i)
            {
                const float angle = static_cast<float>(i) * (2 * PI) / SEGMENTS_ONDE;
                points[i].x = positionBoss.x + std::cos(angle) * rayon;
                points[i].y = positionBoss.y + std::sin(angle) * rayon;
            }
            SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(rendu, 57, 197, 187, alpha);
            SDL_RenderLines(rendu, points.data(), SEGMENTS_ONDE + 1);
            SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
        }

        if ((boss.getPhase() == PhaseBoss::Phase1 &&
             boss.getEtatAttaque() == EtatAttaque::Avertissement) ||
            (boss.getType() == TypeBoss::Boss2 && boss.getPhase() == PhaseBoss::Phase2 &&
             boss.getEtatAttaque() == EtatAttaque::Avertissement) ||
            boss.annonceAnneauRage())
        {

            const bool enPhase2 = boss.getPhase() == PhaseBoss::Phase2;
            const int nombrePoints =
                enPhase2 ? NOMBRE_BALLES_BOSS_2 : NOMBRE_BALLES_BOSS_1;
            const float largeurTrou =
                (boss.getType() == TypeBoss::Boss2)
                    ? 0.0f
                    : (enPhase2 ? LARGEUR_TROU_BOSS_2 : LARGEUR_TROU_BOSS_1);

            SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(rendu, 255, 255, 255, 120);

            const Vecteur2 centre = boss.getPosition();
            const float ecart = 2 * PI / nombrePoints;

            for (int i = 0; i < nombrePoints; ++i)
            {
                const float angle = static_cast<float>(i) * ecart;
                if (std::fabs(angle - boss.getAngleTrou()) < largeurTrou / 2)
                {
                    continue;
                }
                const float x = centre.x + std::cos(angle) * RAYON_AVERTISSEMENT;
                const float y = centre.y + std::sin(angle) * RAYON_AVERTISSEMENT;
                const SDL_FRect point{x - 2.0f, y - 2.0f, 4.0f, 4.0f};
                SDL_RenderFillRect(rendu, &point);
            }
            SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
        }

        if (boss.getType() == TypeBoss::Boss1 && boss.getPhase() == PhaseBoss::Phase2 &&
            (boss.getEtatAttaque() == EtatAttaque::Avertissement ||
             boss.getEtatAttaque() == EtatAttaque::Salve))
        {
            const bool grilleActive = boss.getEtatAttaque() == EtatAttaque::Salve;
            const Vecteur2 decalage = boss.getDecalageGrille();

            if (grilleActive)
            {
                const Uint64 caseLaser = (SDL_GetTicks() / 50) % NOMBRE_CASES_LASER;

                const SDL_FRect tranche{
                    static_cast<float>(caseLaser) * LARGEUR_CASE_LASER + X_TRANCHE_LASER,
                    Y_TRANCHE_LASER, 1.0f, HAUTEUR_TRANCHE_LASER};

                const float demiPortail =
                    LARGEUR_BOUCHE_LASER * (LARGEUR_LASER / HAUTEUR_TRANCHE_LASER) / 2;
                const float longueurHorizontale = AIRE_LARGEUR - 2 * demiPortail;
                const float longueurVerticale = AIRE_HAUTEUR - 2 * demiPortail;

                for (float x = AIRE_X + decalage.x; x < AIRE_X + AIRE_LARGEUR;
                     x += ESPACEMENT_GRILLE)
                {
                    if (x < AIRE_X + MARGE_GRILLE ||
                        x > AIRE_X + AIRE_LARGEUR - MARGE_GRILLE)
                    {
                        continue;
                    }
                    const SDL_FRect laserVertical{x - longueurVerticale / 2,
                                                  AIRE_Y + AIRE_HAUTEUR / 2 -
                                                      LARGEUR_LASER / 2,
                                                  longueurVerticale, LARGEUR_LASER};
                    SDL_RenderTextureRotated(rendu, textures.laser, &tranche,
                                             &laserVertical, 90.0, nullptr,
                                             SDL_FLIP_NONE);

                    dessinerPortail(rendu, textures.laser, caseLaser,
                                    {x, AIRE_Y + demiPortail}, 90.0);
                    dessinerPortail(rendu, textures.laser, caseLaser,
                                    {x, AIRE_Y + AIRE_HAUTEUR - demiPortail}, 270.0);
                }

                for (float y = AIRE_Y + decalage.y; y < AIRE_Y + AIRE_HAUTEUR;
                     y += ESPACEMENT_GRILLE)
                {
                    if (y < AIRE_Y + MARGE_GRILLE ||
                        y > AIRE_Y + AIRE_HAUTEUR - MARGE_GRILLE)
                    {
                        continue;
                    }
                    const SDL_FRect laserHorizontal{AIRE_X + demiPortail,
                                                    y - LARGEUR_LASER / 2,
                                                    longueurHorizontale, LARGEUR_LASER};
                    SDL_RenderTexture(rendu, textures.laser, &tranche, &laserHorizontal);
                    dessinerPortail(rendu, textures.laser, caseLaser,
                                    {AIRE_X + demiPortail, y}, 0.0);
                    dessinerPortail(rendu, textures.laser, caseLaser,
                                    {AIRE_X + AIRE_LARGEUR - demiPortail, y}, 180.0);
                }
            }
            else
            {
                SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(rendu, 255, 80, 80, 90);

                for (float x = AIRE_X + decalage.x; x < AIRE_X + AIRE_LARGEUR;
                     x += ESPACEMENT_GRILLE)
                {
                    if (x < AIRE_X + MARGE_GRILLE ||
                        x > AIRE_X + AIRE_LARGEUR - MARGE_GRILLE)
                    {
                        continue;
                    }
                    const SDL_FRect ligneVerticale{x - 0.5f, AIRE_Y, 1.0f, AIRE_HAUTEUR};
                    SDL_RenderFillRect(rendu, &ligneVerticale);
                }
                for (float y = AIRE_Y + decalage.y; y < AIRE_Y + AIRE_HAUTEUR;
                     y += ESPACEMENT_GRILLE)
                {
                    if (y < AIRE_Y + MARGE_GRILLE ||
                        y > AIRE_Y + AIRE_HAUTEUR - MARGE_GRILLE)
                    {
                        continue;
                    }
                    const SDL_FRect ligneHorizontale{AIRE_X, y - 0.5f, AIRE_LARGEUR,
                                                     1.0f};
                    SDL_RenderFillRect(rendu, &ligneHorizontale);
                }

                SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
            }
        }
    }

    // Les projectiles : joueur (sprites notes), ennemis (carré cyan)

    const std::vector<Projectile> &projectiles = monde.getProjectiles();
    const Uint64 temps = SDL_GetTicks();

    for (size_t i = 0; i < projectiles.size(); ++i)
    {
        const Projectile &projectile = projectiles[i];
        if (!projectile.actif)
        {
            continue;
        }
        const Uint64 image = temps * IMAGES_PAR_SECONDE_NOTE / 1000 + i;
        if (projectile.camp == Camp::Joueur)
        {
            const int caseVol = CASES_VOL_NOTE[image % CASES_VOL_NOTE.size()];
            const SDL_FRect source{caseVol * TAILLE_CASE_NOTE, 0.0f, TAILLE_CASE_NOTE,
                                   TAILLE_CASE_NOTE};
            const SDL_FRect destination{projectile.position.x - TAILLE_CASE_NOTE / 2,
                                        projectile.position.y - TAILLE_CASE_NOTE / 2,
                                        TAILLE_CASE_NOTE, TAILLE_CASE_NOTE};
            SDL_RenderTexture(rendu, textures.notesJoueur, &source, &destination);
            continue;
        }
        const Uint64 groupe = static_cast<Uint64>(projectile.couleur);
        const Uint64 caseNote = groupe * IMAGES_PAR_GROUPE + image % IMAGES_PAR_GROUPE;
        const SDL_FRect source{static_cast<float>(caseNote) * TAILLE_CASE_NOTE_ENNEMI,
                               0.0f, TAILLE_CASE_NOTE_ENNEMI, TAILLE_CASE_NOTE_ENNEMI};

        const float tailleDessin = TAILLE_CASE_NOTE_ENNEMI * ECHELLE_NOTE_ENNEMI;
        const SDL_FRect destination{projectile.position.x - tailleDessin / 2,
                                    projectile.position.y - tailleDessin / 2,
                                    tailleDessin, tailleDessin};

        SDL_RenderTexture(rendu, textures.notesEnnemis, &source, &destination);
    }

    // Le joueur
    const Joueur &joueur = monde.getJoueur();
    const Vecteur2 positionJoueur = joueur.getPosition();

    // Le corps : centré sur la position (coin = centre - demi-taille)
    const float direction = joueur.getDirectionX();
    const float caseX = (direction == 0) ? 0.0f : LARGEUR_CASE_JOUEUR;
    const SDL_FRect source{caseX, 0.0f, LARGEUR_CASE_JOUEUR, HAUTEUR_CASE_JOUEUR};
    const SDL_FlipMode retournement = direction > 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;
    const float decalageX = (direction == 0.0f) ? DECALAGE_X_POSE_DROITE : 0.0f;
    const SDL_FRect destination{
        (positionJoueur.x - (LARGEUR_CASE_JOUEUR * ECHELLE_SPRITE_JOUEUR) / 2) +
            decalageX,
        (positionJoueur.y - (HAUTEUR_CASE_JOUEUR * ECHELLE_SPRITE_JOUEUR) / 2) + 8.0f,
        LARGEUR_CASE_JOUEUR * ECHELLE_SPRITE_JOUEUR,
        HAUTEUR_CASE_JOUEUR * ECHELLE_SPRITE_JOUEUR};
    SDL_RenderTextureRotated(rendu, textures.joueur, &source, &destination, 0.0f, nullptr,
                             retournement);

    // La hitbox, seulement en focus : petit carré blanc par-dessus le corps
    if (joueur.estEnFocus())
    {
        const SDL_FRect hitbox{positionJoueur.x - RAYON_HITBOX_JOUEUR,
                               positionJoueur.y - RAYON_HITBOX_JOUEUR,
                               2 * RAYON_HITBOX_JOUEUR, 2 * RAYON_HITBOX_JOUEUR};
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderFillRect(rendu, &hitbox);
    }
    SDL_SetRenderClipRect(rendu, nullptr);
}
