#pragma once
#include <numbers>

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

constexpr float HAUTEUR_BROUILLARD = 150.0f;

// Assombrissement du fond de jeu (lisibilité des balles et du HUD)
constexpr int FOND_JEU_R = 140;
constexpr int FOND_JEU_G = 140;
constexpr int FOND_JEU_B = 160;

// CHAMP ETOILES

constexpr float FOCALE = 1.0f;
constexpr float Z_MIN = 1.0f;
constexpr float Z_MAX = 4.0f;
constexpr int NOMBRE_ETOILES = 150;
constexpr float TAILLE_ETOILE_MAX = 4.0f;

// ENTREES

constexpr int NOMBRE_ENTREES = 8;
constexpr float DECALAGE_ENTREES = 32.0f;
constexpr float MARGE_SORTIE = 64.0f;

// JOUEUR

constexpr float VITESSE_JOUEUR = 360.0f;
constexpr float VITESSE_FOCUS = 150.0f;
constexpr float RAYON_HITBOX_JOUEUR = 4.0f;
constexpr float LARGEUR_CASE_JOUEUR = 32.0f;
constexpr float HAUTEUR_CASE_JOUEUR = 64.0f;
constexpr float TAILLE_SPRITE_JOUEUR = 24.0f;
constexpr float ECHELLE_SPRITE_JOUEUR = 2.0f;
constexpr float DECALAGE_X_POSE_DROITE = 4.0f;
constexpr int VIES_DEPART = 3;
constexpr float DUREE_INVULNERABILITE = 2.0f;

// TIRS

constexpr float CADENCE_TIR_JOUEUR = 12.0f;
constexpr float VITESSE_TIR_JOUEUR = 700.0f;
constexpr float RAYON_TIR_JOUEUR = 4.0f;
constexpr float ECART_TIRS_JOUEUR = 8.0f;
constexpr float VITESSE_TIR_ENNEMI_DEFAUT = 180.0f;
constexpr float RAYON_TIR_ENNEMI = 5.0f;
constexpr int TAILLE_POOL_PROJECTILES = 2000;

// TEMPS ET DEFILEMENT

constexpr float PAS_FIXE = 1.0f / 120.0f;
constexpr float VITESSE_DEFILEMENT_DEFAUT = 120.0f;

constexpr float PI = std::numbers::pi_v<float>;
constexpr float DEGRE = PI / 180.0f;

// BOSS

constexpr int POINTS_BOSS = 5000; // Score
constexpr float RAYON_AVERTISSEMENT = 60.0f;
constexpr float RAYON_ONDE_MAX = 700.0f;
constexpr int SEGMENTS_ONDE = 64;
constexpr float MARGE_GRILLE = 20.0f;
constexpr int NOMBRE_BALLES_GRAPPE = 14;
constexpr float ECART_GRAPPE = 2.5f * DEGRE;
constexpr float VITESSE_GRAPPE = 200.0f;
constexpr float DISTANCE_APPARITION_GRAPPE = 60.0f;
constexpr float DELAI_GRAPPE = 0.6f;
constexpr int NOMBRE_POINTS_NOTE = 27;
constexpr float DISTANCE_NOTE = 120.0f;
constexpr float VITESSE_RECUL_NOTE = 40.0f;
constexpr float VITESSE_LANCEMENT_NOTE = 260.0f;
// Phase 1
constexpr int NOMBRE_BALLES_PHASE_1 = 36;
constexpr float VITESSE_BALLES_PHASE_1 = 160.0f;
constexpr float LARGEUR_TROU_PHASE_1 = 40 * DEGRE;
// Phase 2
constexpr int NOMBRE_BALLES_PHASE_2 = 48;
constexpr float VITESSE_BALLES_PHASE_2 = 220.0f;
constexpr float LARGEUR_TROU_PHASE_2 = 30 * DEGRE;
constexpr float ESPACEMENT_GRILLE = 60.0f;
constexpr float EPAISSEUR_GRILLE = 6.0f;

// Rage
constexpr float ZONE_RAGE_X_MIN = AIRE_X + 60.0f;
constexpr float ZONE_RAGE_X_MAX = AIRE_X + AIRE_LARGEUR - 60.0f;
constexpr float ZONE_RAGE_Y_MIN = AIRE_Y + 80.0f;
constexpr float ZONE_RAGE_Y_MAX = AIRE_Y + 260.0f;

constexpr float TAILLE_TETE_BOSS = 96.0f;
constexpr float TAILLE_TETE_ENNEMI = 48.0f;

// Boss 2 phase 2
constexpr float VITESSE_CASCADE = 260.0f;
constexpr float GRAVITE_CASCADE = 300.0f;
constexpr float AMPLITUDE_BALAYAGE = 50.0f * DEGRE;
constexpr float VITESSE_BALAYAGE = 1.5f;

// Boss 2 rage
constexpr float VITESSE_FUSEE = 240.0f;
constexpr float DELAI_EXPLOSION = 0.6f;
constexpr int NOMBRE_ECLATS = 14;
constexpr float VITESSE_ECLATS = 110.0f;
constexpr float GRAVITE_ECLATS = 150.0f;

// TRANSITION

constexpr float TAILLE_TROU_NOIR = 288.0f; // trou_noir.png (48 px) x 6
