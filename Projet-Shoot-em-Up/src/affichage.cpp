#include "affichage.hpp"
#include "constantes.hpp"
#include "joueur.hpp"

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
        (positionJoueur.x - (LARGEUR_CASE_JOUEUR * ECHELLE_SPRITE_JOUEUR) / 2) + decalageX,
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
