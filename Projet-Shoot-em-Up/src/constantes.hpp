#pragma once

// FENETRE ET AIRE DE JEU

constexpr int LARGEUR_FENETRE = 960;
constexpr int HAUTEUR_FENETRE = 720;
constexpr float MARGE = 24.0f;
constexpr float MARGE_COTE = 48.0f;
constexpr float AIRE_LARGEUR = 576.0f;
constexpr float AIRE_HAUTEUR = HAUTEUR_FENETRE - 2 * MARGE;
constexpr float AIRE_X = MARGE_COTE;
constexpr float AIRE_Y = MARGE;
constexpr float HUD_X = AIRE_X + AIRE_LARGEUR + MARGE;
constexpr float HUD_LARGEUR = LARGEUR_FENETRE - HUD_X - MARGE;

// COULOIRS D'ENTREE

constexpr int NOMBRE_COULOIRS = 8;
constexpr float LARGEUR_COULOIR = AIRE_LARGEUR / NOMBRE_COULOIRS;
constexpr float centreCouloir(int couloir)
{
    return AIRE_X + LARGEUR_COULOIR * static_cast<float>(couloir) +
           LARGEUR_COULOIR / 2.0f;
}
constexpr float MARGE_SORTIE = 64.0f;

// JOUEUR

constexpr float VITESSE_JOUEUR = 360.0f;
constexpr float VITESSE_FOCUS = 150.0f;
constexpr float RAYON_HITBOX_JOUEUR = 4.0f;
constexpr float TAILLE_SPRITE_JOUEUR = 40.0f;
constexpr int VIES_DEPART = 3;
constexpr float DUREE_INVULNERABILITE = 2.0f;

// TIRS

constexpr float CADENCE_TIR_JOUEUR = 12.0f;
constexpr float VITESSE_TIR_JOUEUR = 1000.0f;
constexpr float RAYON_TIR_JOUEUR = 4.0f;
constexpr float ECART_TIRS_JOUEUR = 8.0f;
constexpr float VITESSE_TIR_ENNEMI_DEFAUT = 180.0f;
constexpr int TAILLE_POOL_PROJECTILES = 2000;

// TEMPS ET DEFILEMENT

constexpr float PAS_FIXE = 1.0f / 120.0f;
constexpr float VITESSE_DEFILEMENT_DEFAUT = 120.0f;