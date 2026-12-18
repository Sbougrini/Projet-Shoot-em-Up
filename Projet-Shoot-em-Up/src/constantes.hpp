#pragma once
#include "vecteur.hpp"
#include <array>
#include <cstdint>
#include <numbers>

// Toutes les constantes du jeu, par catégorie. Aucune dépendance à SDL.

// Couleur RGBA (convertie en couleur SDL au moment de dessiner)
struct Couleur
{
    std::uint8_t r = 255;
    std::uint8_t g = 255;
    std::uint8_t b = 255;
    std::uint8_t a = 255;
};

// Point d'entrée d'un ennemi : position de départ et direction
struct PointEntree
{
    Vecteur2 position;
    Vecteur2 direction;
};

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

// CENTRE DE L'AIRE

constexpr float CENTRE_AIRE_X = AIRE_X + AIRE_LARGEUR / 2;
constexpr float CENTRE_AIRE_Y = AIRE_Y + AIRE_HAUTEUR / 2;

// DECOR (vitesses relatives de la parallaxe)

constexpr float FACTEUR_FOND = 0.25f;
constexpr float FACTEUR_BRUME = 0.6f;
constexpr float FACTEUR_SCENE = 1.0f;

// CHAMP ETOILES

constexpr float FOCALE = 1.0f;
constexpr float Z_MIN = 1.0f;
constexpr float Z_MAX = 4.0f;
constexpr int NOMBRE_ETOILES = 150;
constexpr float TAILLE_ETOILE_MAX = 4.0f;
constexpr Couleur COULEUR_ETOILE_PROCHE = {255, 255, 255, 255};
constexpr Couleur COULEUR_ETOILE_LOIN = {92, 102, 153, 255};

// ENTREES

constexpr int NOMBRE_ENTREES = 8;
constexpr float DECALAGE_ENTREES = 32.0f;
constexpr float MARGE_SORTIE = 64.0f;
constexpr float HAUTEUR_ENTREE_HAUTE = 60.0f;
constexpr float HAUTEUR_ENTREE_BASSE = 160.0f;
constexpr float X_GAUCHE = AIRE_X - DECALAGE_ENTREES;
constexpr float X_DROITE = AIRE_X + AIRE_LARGEUR + DECALAGE_ENTREES;
constexpr float Y_HAUT = AIRE_Y - DECALAGE_ENTREES;

// Les 8 entrées (« vagues » 0 à 7 du CDC), de gauche à droite en passant par le haut
constexpr std::array<PointEntree, NOMBRE_ENTREES> POINTS_ENTREE = {{
    {{X_GAUCHE, AIRE_Y + HAUTEUR_ENTREE_BASSE}, {1.0f, 0.3f}},
    {{X_GAUCHE, AIRE_Y + HAUTEUR_ENTREE_HAUTE}, {1.0f, 0.5f}},
    {{AIRE_X + AIRE_LARGEUR * 1.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{AIRE_X + AIRE_LARGEUR * 3.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{AIRE_X + AIRE_LARGEUR * 5.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{AIRE_X + AIRE_LARGEUR * 7.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{X_DROITE, AIRE_Y + HAUTEUR_ENTREE_HAUTE}, {-1.0f, 0.5f}},
    {{X_DROITE, AIRE_Y + HAUTEUR_ENTREE_BASSE}, {-1.0f, 0.3f}},
}};

// ENNEMIS

constexpr int PV_ENNEMI = 3;
constexpr int POINTS_ENNEMI = 100;
constexpr float VITESSE_ENNEMI = 120.0f;
constexpr float RAYON_ENNEMI = 16.0f;
constexpr float DISTANCE_ENTREE = 140.0f;
constexpr float DUREE_STATIONNEMENT = 8.0f;
constexpr float DELAI_PREMIER_TIR = 0.3f;
constexpr float INTERVALLE_TIR_DROIT = 1.2f;
constexpr float INTERVALLE_TIR_OSCILLANT = 1.6f;
constexpr float INTERVALLE_TIR_VISEUR = 1.0f;
constexpr float AMPLITUDE_OSCILLATION = AIRE_LARGEUR / 8; // un couloir d'entrée
constexpr float VITESSE_OSCILLATION = 1.5f;               // rad/s

// JOUEUR

constexpr float DISTANCE_BAS_DEPART = 64.0f;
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

constexpr float PERIODE_MESURE_RENDU = 0.5f;

// BOSS (commun)

constexpr int POINTS_BOSS = 5000; // Score
constexpr int PV_BOSS = 300;
constexpr float RAYON_BOSS = 40.0f;
constexpr float VITESSE_ENTREE_BOSS = 80.0f;
constexpr float Y_POSITION_BOSS = AIRE_Y + 140.0f;
constexpr float DUREE_AVERTISSEMENT = 0.8f;
constexpr float DUREE_REPOS = 1.0f;
constexpr float DUREE_TRANSITION = 1.5f;
constexpr float RAYON_AVERTISSEMENT = 60.0f;
constexpr float RAYON_ONDE_MAX = 700.0f;
constexpr int SEGMENTS_ONDE = 64;
constexpr float MARGE_GRILLE = 20.0f;

// BOSS 2 : phase 1 (champ, grappes, note)

constexpr float DUREE_CHAMP = 4.0f;
constexpr float INTERVALLE_CHAMP = 0.15f;
constexpr int NOMBRE_GRAPPES = 4;
constexpr float INTERVALLE_GRAPPES = 0.5f;
constexpr float INTERVALLE_POINT_NOTE = 0.04f;
constexpr int NOMBRE_NOTES = 4;
constexpr float DUREE_RECUL_NOTE = 0.4f;
constexpr int NOMBRE_BALLES_GRAPPE = 14;
constexpr float ECART_GRAPPE = 2.5f * DEGRE;
constexpr float VITESSE_GRAPPE = 200.0f;
constexpr float DISTANCE_APPARITION_GRAPPE = 60.0f;
constexpr float DELAI_GRAPPE = 0.6f;
constexpr int NOMBRE_POINTS_NOTE = 27;
constexpr float DISTANCE_NOTE = 120.0f;
constexpr float VITESSE_RECUL_NOTE = 40.0f;
constexpr float VITESSE_LANCEMENT_NOTE = 260.0f;

// Forme de la grande note (points autour de son centre)
constexpr std::array<Vecteur2, NOMBRE_POINTS_NOTE> FORME_NOTE = {
    {{-24, 48}, {-24, 36}, {-12, 24}, {0, 24},   {12, 36},  {12, 48},  {0, 60},
     {-12, 60}, {-12, 48}, {0, 36},   {0, 48},   {-12, 36}, {12, 24},  {12, 12},
     {12, 0},   {12, -12}, {12, -24}, {12, -36}, {12, -48}, {12, -60}, {12, -72},
     {24, -60}, {36, -48}, {36, -36}, {48, -24}, {48, -12}, {36, 0}}};

// BOSS 1 : anneaux, grille, rage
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
constexpr float DUREE_GRILLE = 1.0f;

// Rage (boss 1)
constexpr float DUREE_ANNONCE_RAGE = 0.6f;
constexpr float DUREE_REPOS_RAGE = 2.0f;
constexpr float VITESSE_RAGE = 150.0f;
constexpr float ZONE_RAGE_X_MIN = AIRE_X + 60.0f;
constexpr float ZONE_RAGE_X_MAX = AIRE_X + AIRE_LARGEUR - 60.0f;
constexpr float ZONE_RAGE_Y_MIN = AIRE_Y + 80.0f;
constexpr float ZONE_RAGE_Y_MAX = AIRE_Y + 260.0f;

constexpr float TAILLE_TETE_BOSS = 96.0f;
constexpr float TAILLE_TETE_ENNEMI = 48.0f;

// BOSS 2 : phase 2 (cascade) et rage (feu d'artifice)
constexpr float DUREE_CASCADE = 4.0f;
constexpr float INTERVALLE_CASCADE = 0.08f;
constexpr float INTERVALLE_FUSEE = 0.8f;
constexpr float VITESSE_CASCADE = 260.0f;
constexpr float GRAVITE_CASCADE = 300.0f;
constexpr float AMPLITUDE_BALAYAGE = 50.0f * DEGRE;
constexpr float VITESSE_BALAYAGE = 1.5f;

constexpr float VITESSE_FUSEE = 240.0f;
constexpr float DELAI_EXPLOSION = 0.6f;
constexpr int NOMBRE_ECLATS = 14;
constexpr float VITESSE_ECLATS = 110.0f;
constexpr float GRAVITE_ECLATS = 150.0f;

// TRANSITION

constexpr float TAILLE_TROU_NOIR = 288.0f; // trou_noir.png (48 px) x 6
constexpr float VITESSE_TROU_NOIR = 120.0f;
constexpr float DUREE_RECENTRAGE = 1.0f;
constexpr float DUREE_DEPART = 2.0f;
constexpr float DUREE_NOIR = 1.5f;
constexpr float DUREE_PROJECTEUR = 0.6f;
constexpr int NOMBRE_PAIRES_PROJECTEURS = 3;
constexpr float DUREE_ARRIVEE_MIKU = 1.0f;
constexpr float ECART_MIKU_TROU_NOIR = 180.0f;
constexpr float ALPHA_NOIR_PAR_PAIRE = 0.15f;

// AFFICHAGE : notes (tirs)

constexpr std::array<int, 11> CASES_VOL_NOTE{0, 1, 2, 3, 4, 13, 14, 15, 16, 17, 18};
constexpr std::uint64_t IMAGES_PAR_SECONDE_NOTE = 12;
constexpr float TAILLE_CASE_NOTE = 32.0f;
constexpr float TAILLE_CASE_NOTE_ENNEMI = 16.0f;
constexpr int IMAGES_PAR_GROUPE = 4;
constexpr float ECHELLE_NOTE_ENNEMI = 2.5f;

// AFFICHAGE : lasers de la grille

constexpr float LARGEUR_CASE_LASER = 318.0f;
constexpr std::uint64_t NOMBRE_CASES_LASER = 12;
constexpr float X_TRANCHE_LASER = 250.f;
constexpr float Y_TRANCHE_LASER = 35.0f;
constexpr float HAUTEUR_TRANCHE_LASER = 75.0f;
constexpr float LARGEUR_LASER = 12.0f;
constexpr float LARGEUR_BOUCHE_LASER = 160.0f;
constexpr float HAUTEUR_CASE_LASER = 145.0f;

// INTERFACE : texte et couleurs

constexpr float TAILLE_LETTRE = 8.0f; // SDL_RenderDebugText : 8 px par lettre
constexpr float ECHELLE_TEXTE = 2.0f;
constexpr float ECHELLE_TITRE = 4.0f;
constexpr const char *TITRE_JEU = "MIKU SHOOT"; // sans accents
constexpr std::uint8_t ALPHA_PANNEAU = 160;
constexpr Couleur COULEUR_TITRE_MENU = {40, 40, 70, 255};       // bleu nuit
constexpr Couleur COULEUR_TEXTE_MENU = {70, 70, 100, 255};      // gris-bleu
constexpr Couleur COULEUR_SELECTION_MENU = {220, 60, 150, 255}; // rose
constexpr Couleur COULEUR_BLANC = {255, 255, 255, 255};
constexpr Couleur COULEUR_TURQUOISE = {57, 197, 187, 255};
constexpr Couleur COULEUR_GRIS = {128, 128, 128, 255};
constexpr Couleur COULEUR_ROUGE = {255, 0, 0, 255};

// INTERFACE : menu, commandes, crédits

constexpr int NOMBRE_CHOIX_MENU = 4;  // Jouer, Commandes, Credits, Quitter
constexpr int NOMBRE_CHOIX_PAUSE = 2; // Continuer, Retour au menu
constexpr int NOMBRE_CHOIX_FIN = 2;   // Rejouer, Menu

constexpr float Y_TITRE_MENU = 190.0f;
constexpr float Y_CHOIX_MENU = 300.0f;
constexpr float Y_AIDE_MENU = 520.0f;
constexpr float ECHELLE_CHOIX_MENU = 3.0f;
constexpr int NOMBRE_LIGNES_COMMANDES = 4;
constexpr float Y_LIGNES_COMMANDES = 300.0f;
constexpr float ESPACEMENT_COMMANDES = 32.0f;
constexpr int NOMBRE_CREDITS = 13;
constexpr float Y_TITRE_CREDITS = 60.0f;
constexpr float Y_HAUT_CREDITS = 120.0f; // zone de défilement, sous le titre
constexpr float Y_BAS_CREDITS = 640.0f;  // et au-dessus de l'aide
constexpr float ESPACEMENT_CREDITS = 56.0f;
constexpr float VITESSE_CREDITS = 40.0f;          // pixels par seconde
constexpr float DECALAGE_CONTENU_CREDITS = 14.0f; // le contenu juste sous sa rubrique
constexpr float Y_AIDE_CREDITS = 660.0f;
constexpr float HAUTEUR_LIGNE_CREDITS = 30.0f; // rubrique + contenu

// Crédits : rubrique et contenu, même indice (SANS accents : texte de debug ASCII)
constexpr std::array<const char *, NOMBRE_CREDITS> RUBRIQUES_CREDITS = {
    "DEVELOPPEMENT",
    "PHOTOS DES VISAGES",
    "VOIX DES BOSS",
    "SPRITES DE MIKU",
    "DECOUPAGE DES SPRITES",
    "RETOUCHES DES SPRITES",
    "HATSUNE MIKU",
    "PLANETES ET TROU NOIR",
    "SCENE DU CONCERT",
    "FONDS",
    "LASER",
    "SONS ET VOIX",
    "BRUITAGES"};
constexpr std::array<const char *, NOMBRE_CREDITS> CONTENUS_CREDITS = {
    "Sami Bougrini et Astor",
    "Rayan, Nathan, Andy, Gilio, Benjamin",
    "Nathan et Rayan",
    "Kaede Higuchi, XmayGrrr, TooneGeminiElf",
    "Maxime (Miku et notes)",
    "Sami Bougrini (Miku joie / tristesse)",
    "(c) Crypton Future Media, INC. - piapro.net",
    "Helianthus Games",
    "Futuristic Concert Arena - Cute SCKR",
    "(c) SEGA / (c) Colorful Palette / (c) Crypton",
    "Marvel vs Capcom 2 (Capcom), via ArctusDracon",
    "crees avec Hatsune Miku V6 (VOCALOID)",
    "Nathan (menu), Pixabay (interrupteur)"};

// INTERFACE : fin de partie (Miku) et cinématique (projecteurs, trou noir)

constexpr float LARGEUR_CASE_MIKU = 64.0f;
constexpr float HAUTEUR_CASE_MIKU = 92.0f;
constexpr float ECHELLE_MIKU = 2.0f;
constexpr std::uint64_t DUREE_IMAGE_MIKU = 400; // ms par image de l'animation
constexpr float LARGEUR_CASE_PROJECTEUR = 48.0f;
constexpr float HAUTEUR_CASE_PROJECTEUR = 96.0f;
constexpr float ECHELLE_PROJECTEUR = 2.0f;
constexpr float MARGE_PROJECTEURS = 20.0f;
constexpr float ECART_PROJECTEURS = 80.0f;
constexpr std::array<int, 3> CASES_PROJECTEURS = {0, 1, 5}; // vert d'eau, rose, violet
constexpr double VITESSE_ROTATION_TROU_NOIR = 0.09;         // degrés par ms

// AUDIO

constexpr std::array<const char *, 14> FICHIERS_SONS{
    "tir.wav",        "impact.wav",        "degat.wav",
    "touche.wav",     "rire.wav",          "entree_boss.wav",
    "mort_boss.wav",  "entree_boss1.wav",  "transition_boss1.wav",
    "mort_boss1.wav", "menu_deplacer.wav", "menu_valider.wav",
    "menu_jouer.wav", "projecteur.wav"};
constexpr std::array<float, 5> GAMME_TIRS{1.000f, 1.122f, 1.260f, 1.498f, 1.682f};
constexpr std::array<float, 14> VOLUMES_SONS{0.15f, 0.8f, 1.0f, 0.03f, 0.8f, 0.8f, 0.8f,
                                             0.8f,  0.8f, 0.8f, 0.5f,  0.6f, 0.8f, 0.8f};

// NIVEAUX

constexpr std::array<const char *, 2> FICHIERS_NIVEAUX = {"niveau1.txt", "niveau2.txt"};
