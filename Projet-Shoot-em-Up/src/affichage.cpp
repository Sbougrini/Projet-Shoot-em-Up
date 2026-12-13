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
constexpr float ECHELLE_NOTE_ENNEMI = 1.5f;
} // namespace

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde, SDL_Texture *texJoueur,
                   SDL_Texture *texProjectileJoueur, SDL_Texture *texNotesEnnemis)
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

    // PROVISOIRE : le boss en carré coloré selon sa phase (remplacé plus tard par un
    // sprite)
    const Boss &boss = monde.getBoss();
    if (boss.estActif())
    {
        // Pendant la transition, il clignote : dessiné 0,1 s sur 0,2 s
        const bool visible = boss.getPhase() != PhaseBoss::Transition ||
                             std::fmod(boss.getMinuteur(), 0.2f) < 0.1f;
        const Vecteur2 positionBoss = boss.getPosition();
        const float rayonBoss = boss.getRayon();
        if (visible)
        {
            switch (boss.getPhase())
            {
            case PhaseBoss::Entree:
                SDL_SetRenderDrawColor(rendu, 140, 140, 140, 255); // gris : invulnérable
                break;
            case PhaseBoss::Phase2:
                SDL_SetRenderDrawColor(rendu, 230, 40, 90, 255); // rouge : phase 2
                break;
            default:
                SDL_SetRenderDrawColor(rendu, 180, 80, 220,
                                       255); // violet : phase 1, transition
                break;
            }

            const SDL_FRect carreBoss{positionBoss.x - rayonBoss,
                                      positionBoss.y - rayonBoss, 2 * rayonBoss,
                                      2 * rayonBoss};
            SDL_RenderFillRect(rendu, &carreBoss);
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
            boss.annonceAnneauRage())
        {

            const bool enPhase2 = boss.getPhase() == PhaseBoss::Phase2;
            const int nombrePoints =
                enPhase2 ? NOMBRE_BALLES_BOSS_2 : NOMBRE_BALLES_BOSS_1;
            const float largeurTrou =
                enPhase2 ? LARGEUR_TROU_BOSS_2 : LARGEUR_TROU_BOSS_1;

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

        if (boss.getPhase() == PhaseBoss::Phase2 &&
            (boss.getEtatAttaque() == EtatAttaque::Avertissement ||
             boss.getEtatAttaque() == EtatAttaque::Salve))
        {
            const bool grilleActive = boss.getEtatAttaque() == EtatAttaque::Salve;
            const float epaisseur = grilleActive ? EPAISSEUR_GRILLE : 1.0f;
            const Uint8 alpha = grilleActive ? 255 : 90;

            SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_BLEND);
            if (grilleActive)
            {
                SDL_SetRenderDrawColor(rendu, 230, 30, 60, alpha); // rouge vif : danger
            }
            else
            {
                SDL_SetRenderDrawColor(rendu, 255, 80, 80, alpha); // rouge pâle : annonce
            }

            const Vecteur2 decalage = boss.getDecalageGrille();

            for (float x = AIRE_X + decalage.x; x < AIRE_X + AIRE_LARGEUR;
                 x += ESPACEMENT_GRILLE)
            {
                const SDL_FRect ligneVerticale{x - epaisseur / 2, AIRE_Y, epaisseur,
                                               AIRE_HAUTEUR};
                SDL_RenderFillRect(rendu, &ligneVerticale);
            }

            for (float y = AIRE_Y + decalage.y; y < AIRE_Y + AIRE_HAUTEUR;
                 y += ESPACEMENT_GRILLE)
            {
                const SDL_FRect ligneHorizontale{AIRE_X, y - epaisseur / 2, AIRE_LARGEUR,
                                                 epaisseur};
                SDL_RenderFillRect(rendu, &ligneHorizontale);
            }
            SDL_SetRenderDrawBlendMode(rendu, SDL_BLENDMODE_NONE);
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
            SDL_RenderTexture(rendu, texProjectileJoueur, &source, &destination);
            continue;
        }
        const Uint64 groupe = static_cast<Uint64>(projectile.couleur);
        const Uint64 caseNote = groupe * IMAGES_PAR_GROUPE + image % IMAGES_PAR_GROUPE;
        const SDL_FRect source{static_cast<float>(caseNote) * TAILLE_CASE_NOTE_ENNEMI,
                               0.0f, TAILLE_CASE_NOTE_ENNEMI, TAILLE_CASE_NOTE_ENNEMI};

        const float tailleDessin = TAILLE_CASE_NOTE_ENNEMI * ECHELLE_NOTE_ENNEMI;
        const SDL_FRect destination{projectile.position.x - tailleDessin / 2,
                                    projectile.position.y - tailleDessin / 2,
                                    tailleDessin * ECHELLE_NOTE_ENNEMI,
                                    tailleDessin * ECHELLE_NOTE_ENNEMI};

        SDL_RenderTexture(rendu, texNotesEnnemis, &source, &destination);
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
    SDL_RenderTextureRotated(rendu, texJoueur, &source, &destination, 0.0f, nullptr,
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
