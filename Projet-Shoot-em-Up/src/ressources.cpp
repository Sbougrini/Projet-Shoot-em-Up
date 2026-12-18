#include "ressources.hpp"
#include "constantes.hpp"
#include <SDL3_image/SDL_image.h>
#include <string>

namespace
{
// Charge un PNG du dossier "assets" (à côté de l'exécutable)
SDL_Texture *chargerImage(SDL_Renderer *rendu, const char *nom, SDL_ScaleMode mode)
{
    const char *dossierBase = SDL_GetBasePath();
    if (dossierBase == nullptr)
    {
        SDL_Log("Impossible de recuperer le chemin de base : %s", SDL_GetError());
        return nullptr;
    }

    const std::string chemin = std::string(dossierBase) + "assets/" + nom;
    SDL_Texture *image = IMG_LoadTexture(rendu, chemin.c_str());
    if (image == nullptr)
    {
        SDL_Log("Impossible de charger %s : %s", chemin.c_str(), SDL_GetError());
        return nullptr;
    }
    SDL_SetTextureScaleMode(image, mode);
    return image;
}

} // namespace

bool Ressources::charger(SDL_Renderer *rendu)
{
    chargerDecor(rendu);
    chargerPersonnages(rendu);
    chargerEcrans(rendu);
    for (SDL_Texture **texture : toutes())
    {
        if (*texture == nullptr)
        {
            return false;
        }
    }
    // Réglages propres à certaines textures
    SDL_SetTextureAlphaMod(notesJoueur, 150);
    SDL_SetTextureBlendMode(laser, SDL_BLENDMODE_ADD);
    SDL_SetTextureColorMod(fondJeu, static_cast<Uint8>(FOND_JEU_R),
                           static_cast<Uint8>(FOND_JEU_G), static_cast<Uint8>(FOND_JEU_B));
    return true;
}

void Ressources::chargerDecor(SDL_Renderer *rendu)
{
    fond = chargerImage(rendu, "fond.png", SDL_SCALEMODE_LINEAR);
    brume = chargerImage(rendu, "brume.png", SDL_SCALEMODE_LINEAR);
    brouillardHaut = chargerImage(rendu, "brouillard_haut.png", SDL_SCALEMODE_LINEAR);
    brouillardBas = chargerImage(rendu, "brouillard_bas.png", SDL_SCALEMODE_LINEAR);
    fondMenu = chargerImage(rendu, "fond_menu.png", SDL_SCALEMODE_LINEAR);
    fondJeu = chargerImage(rendu, "fond_jeu.png", SDL_SCALEMODE_LINEAR);
    scene = chargerImage(rendu, "scene.png", SDL_SCALEMODE_NEAREST);
    sceneBoss = chargerImage(rendu, "scene_boss.png", SDL_SCALEMODE_NEAREST);
}

// Pixel art en NEAREST (net), photos et laser en LINEAR (lissé)
void Ressources::chargerPersonnages(SDL_Renderer *rendu)
{
    const SDL_ScaleMode pixel = SDL_SCALEMODE_NEAREST;
    joueur = chargerImage(rendu, "joueur.png", pixel);
    notesJoueur = chargerImage(rendu, "note.png", pixel);
    notesEnnemis = chargerImage(rendu, "notes-ennemis.png", pixel);
    laser = chargerImage(rendu, "laser.png", SDL_SCALEMODE_LINEAR);
    boss1Phase1 = chargerImage(rendu, "boss_1_phase_1.png", pixel);
    boss1Phase2 = chargerImage(rendu, "boss_1_phase_2.png", pixel);
    boss2Phase1 = chargerImage(rendu, "boss_2_phase_1.png", pixel);
    boss2Transition = chargerImage(rendu, "boss_2_transition.png", pixel);
    boss2Phase2 = chargerImage(rendu, "boss_2_phase_2.png", pixel);
    ennemiViseur = chargerImage(rendu, "ennemi_1.png", SDL_SCALEMODE_LINEAR);
    ennemiDroit = chargerImage(rendu, "ennemi_2.png", SDL_SCALEMODE_LINEAR);
    ennemiOscillant = chargerImage(rendu, "ennemi_3.png", SDL_SCALEMODE_LINEAR);
}

void Ressources::chargerEcrans(SDL_Renderer *rendu)
{
    miku = chargerImage(rendu, "Miku_win_lose_.png", SDL_SCALEMODE_NEAREST);
    trouNoir = chargerImage(rendu, "trou_noir.png", SDL_SCALEMODE_NEAREST);
    projecteurs = chargerImage(rendu, "projecteurs.png", SDL_SCALEMODE_NEAREST);
}

// Toutes les textures, pour les vérifier ou les détruire en une boucle
std::array<SDL_Texture **, 23> Ressources::toutes()
{
    return {&fond,        &brume,        &brouillardHaut, &brouillardBas, &fondMenu,
            &fondJeu,     &scene,        &sceneBoss,      &joueur,        &notesJoueur,
            &notesEnnemis, &laser,       &boss1Phase1,    &boss1Phase2,   &boss2Phase1,
            &boss2Transition, &boss2Phase2, &ennemiViseur, &ennemiDroit,  &ennemiOscillant,
            &miku,        &trouNoir,     &projecteurs};
}

void Ressources::liberer()
{
    for (SDL_Texture **texture : toutes())
    {
        SDL_DestroyTexture(*texture); // ne fait rien sur nullptr
        *texture = nullptr;
    }
}

TexturesMonde Ressources::texturesMonde() const
{
    return {joueur,      notesJoueur, notesEnnemis,    laser,
            boss1Phase1, boss1Phase2, boss2Phase1,     boss2Transition,
            boss2Phase2, ennemiViseur, ennemiDroit,    ennemiOscillant};
}
