#include "affichage.hpp"
#include "affichageBoss.hpp"
#include "constantes.hpp"
#include "joueur.hpp"
#include <cmath>

namespace
{
// La tête d'un ennemi selon son type
SDL_Texture *choisirTeteEnnemi(const Ennemi &ennemi, const TexturesMonde &textures)
{
    switch (ennemi.getType())
    {
    case TypeEnnemi::Oscillant:
        return textures.ennemiOscillant;
    case TypeEnnemi::Viseur:
        return textures.ennemiViseur;
    case TypeEnnemi::Droit:
        break;
    }
    return textures.ennemiDroit;
}

void dessinerEnnemis(SDL_Renderer *rendu, const Monde &monde, const TexturesMonde &textures)
{
    for (const std::unique_ptr<Ennemi> &ennemi : monde.getEnnemis())
    {
        if (ennemi->estActif())
        {
            dessinerTete(rendu, choisirTeteEnnemi(*ennemi, textures), ennemi->getPosition(),
                         TAILLE_TETE_ENNEMI, false);
        }
    }
}

// Tir du joueur : une note animée (en vol)
void dessinerNoteJoueur(SDL_Renderer *rendu, const Projectile &projectile, Uint64 image,
                        SDL_Texture *texture)
{
    const int caseVol = CASES_VOL_NOTE[image % CASES_VOL_NOTE.size()];
    const SDL_FRect source{caseVol * TAILLE_CASE_NOTE, 0.0f, TAILLE_CASE_NOTE,
                           TAILLE_CASE_NOTE};
    const SDL_FRect destination{projectile.position.x - TAILLE_CASE_NOTE / 2,
                                projectile.position.y - TAILLE_CASE_NOTE / 2, TAILLE_CASE_NOTE,
                                TAILLE_CASE_NOTE};
    SDL_RenderTexture(rendu, texture, &source, &destination);
}

// Tir ennemi : une note de la couleur du projectile, agrandie
void dessinerNoteEnnemie(SDL_Renderer *rendu, const Projectile &projectile, Uint64 image,
                         SDL_Texture *texture)
{
    const Uint64 groupe = static_cast<Uint64>(projectile.couleur);
    const Uint64 caseNote = groupe * IMAGES_PAR_GROUPE + image % IMAGES_PAR_GROUPE;
    const SDL_FRect source{static_cast<float>(caseNote) * TAILLE_CASE_NOTE_ENNEMI, 0.0f,
                           TAILLE_CASE_NOTE_ENNEMI, TAILLE_CASE_NOTE_ENNEMI};
    const float taille = TAILLE_CASE_NOTE_ENNEMI * ECHELLE_NOTE_ENNEMI;
    const SDL_FRect destination{projectile.position.x - taille / 2,
                                projectile.position.y - taille / 2, taille, taille};
    SDL_RenderTexture(rendu, texture, &source, &destination);
}

void dessinerProjectiles(SDL_Renderer *rendu, const Monde &monde,
                         const TexturesMonde &textures)
{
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
            dessinerNoteJoueur(rendu, projectile, image, textures.notesJoueur);
        }
        else
        {
            dessinerNoteEnnemie(rendu, projectile, image, textures.notesEnnemis);
        }
    }
}

// Miku (clignote quand elle est invulnérable) et sa hitbox en focus
void dessinerJoueur(SDL_Renderer *rendu, const Joueur &joueur, SDL_Texture *texture)
{
    const Vecteur2 position = joueur.getPosition();
    const bool cachee = joueur.estInvulnerable() && (SDL_GetTicks() / 100) % 2 == 0;
    if (!cachee)
    {
        const float direction = joueur.getDirectionX();
        const SDL_FRect source{direction == 0 ? 0.0f : LARGEUR_CASE_JOUEUR, 0.0f,
                               LARGEUR_CASE_JOUEUR, HAUTEUR_CASE_JOUEUR};
        const float largeur = LARGEUR_CASE_JOUEUR * ECHELLE_SPRITE_JOUEUR;
        const float hauteur = HAUTEUR_CASE_JOUEUR * ECHELLE_SPRITE_JOUEUR;
        const float decalageX = (direction == 0.0f) ? DECALAGE_X_POSE_DROITE : 0.0f;
        const SDL_FRect destination{position.x - largeur / 2 + decalageX,
                                    position.y - hauteur / 2 + 8.0f, largeur, hauteur};
        SDL_RenderTextureRotated(rendu, texture, &source, &destination, 0.0f, nullptr,
                                 direction > 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    }
    if (joueur.estEnFocus())
    {
        const SDL_FRect hitbox{position.x - RAYON_HITBOX_JOUEUR, position.y - RAYON_HITBOX_JOUEUR,
                               2 * RAYON_HITBOX_JOUEUR, 2 * RAYON_HITBOX_JOUEUR};
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        SDL_RenderFillRect(rendu, &hitbox);
    }
}

} // namespace

void dessinerMonde(SDL_Renderer *rendu, const Monde &monde, const TexturesMonde &textures)
{
    const SDL_Rect zone{static_cast<int>(AIRE_X), static_cast<int>(AIRE_Y),
                        static_cast<int>(AIRE_LARGEUR), static_cast<int>(AIRE_HAUTEUR)};
    SDL_SetRenderClipRect(rendu, &zone);
    dessinerEnnemis(rendu, monde, textures);
    dessinerBoss(rendu, monde.getBoss(), textures);
    dessinerProjectiles(rendu, monde, textures);
    dessinerJoueur(rendu, monde.getJoueur(), textures.joueur);
    SDL_SetRenderClipRect(rendu, nullptr);
}
