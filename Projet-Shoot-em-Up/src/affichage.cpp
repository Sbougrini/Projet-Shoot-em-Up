#include "affichage.hpp"
#include "constantes.hpp"
#include "joueur.hpp"
#include <array>
#include <cmath>

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde, SDL_Texture *texJoueur)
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

            std::array<SDL_FPoint, SEGMENTS_ONDE + 1> points;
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

    // Les projectiles actifs : petits carrés jaunes centrés sur leur position

    for (const Projectile &projectile : monde.getProjectiles())
    {
        if (!projectile.actif)
        {
            continue;
        }
        const SDL_FRect carre{projectile.position.x - projectile.rayon,
                              projectile.position.y - projectile.rayon,
                              2 * projectile.rayon, 2 * projectile.rayon};

        // Le joueur reconnaît immédiatement ses tirs et ceux des ennemis (exigé par le
        // CDC)
        if (projectile.camp == Camp::Joueur)
        {
            SDL_SetRenderDrawColor(rendu, 255, 230, 90, 255); // jaune
        }
        else
        {
            SDL_SetRenderDrawColor(rendu, 255, 70, 200, 255); // rose vif
        }
        SDL_RenderFillRect(rendu, &carre);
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
