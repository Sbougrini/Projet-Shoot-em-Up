#include "affichage.hpp"

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde)
{
    // Les ennemis actifs : carrés rouges
    SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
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
        SDL_RenderFillRect(rendu, &carre);
    }

    // Les projectiles actifs : petits carrés jaunes centrés sur leur position
    SDL_SetRenderDrawColor(rendu, 255, 230, 90, 255);
    for (const Projectile &projectile : monde.getProjectiles())
    {
        if (!projectile.actif)
        {
            continue;
        }
        const SDL_FRect carre{projectile.position.x - projectile.rayon,
                              projectile.position.y - projectile.rayon,
                              2 * projectile.rayon, 2 * projectile.rayon};
        SDL_RenderFillRect(rendu, &carre);
    }

    // Le joueur
    const Joueur &joueur = monde.getJoueur();
    const Vecteur2 positionJoueur = joueur.getPosition();
    const float demiSprite = TAILLE_SPRITE_JOUEUR / 2;

    // Le corps : centré sur la position (coin = centre - demi-taille)
    const SDL_FRect corps{positionJoueur.x - demiSprite, positionJoueur.y - demiSprite,
                          TAILLE_SPRITE_JOUEUR, TAILLE_SPRITE_JOUEUR};
    if (joueur.estInvulnerable())
    {
        // rouge clair : invulnérable
        SDL_SetRenderDrawColor(rendu, 255, 120, 120, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(rendu, 90, 170, 255, 255); // bleu : normal
    }
    SDL_RenderFillRect(rendu, &corps);

    // La hitbox, seulement en focus : petit carré blanc par-dessus le corps
    if (joueur.estEnFocus())
    {
        const SDL_FRect hitbox{positionJoueur.x - RAYON_HITBOX_JOUEUR,
                               positionJoueur.y - RAYON_HITBOX_JOUEUR,
                               2 * RAYON_HITBOX_JOUEUR, 2 * RAYON_HITBOX_JOUEUR};
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderFillRect(rendu, &hitbox);
    }
}
