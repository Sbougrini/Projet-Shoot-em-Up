#include "affichage.hpp"
#include "apparition.hpp"
#include "audio.hpp"
#include "champEtoiles.hpp"
#include "constantes.hpp"
#include "interface.hpp"
#include "jeu.hpp"
#include "monde.hpp"
#include "niveau.hpp"
#include "parallaxe.hpp"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cstdlib>
#include <string>

// EN ATTENDANT ASTOR
// ================================================================================
// Charge un PNG rangé dans le dossier "assets" à côté de l'exécutable.
// Renvoie la texture, ou nullptr si le chargement a échoué.
SDL_Texture *chargerImage(SDL_Renderer *rendu, const char *nom)
{
    // Le dossier de l'exécutable (x64\Debug\), avec le séparateur final.
    // C'est là que le post-build a copié le dossier assets.
    const char *dossierBase = SDL_GetBasePath();
    if (dossierBase == nullptr)
    {
        SDL_Log("Impossible de recuperer le chemin de base : %s", SDL_GetError());
        return nullptr;
    }

    // Chemin complet : dossier de l'exe + "assets/" + nom du fichier
    const std::string chemin = std::string(dossierBase) + "assets/" + nom;

    // Lit le PNG, le décode et l'envoie à la carte graphique
    SDL_Texture *image = IMG_LoadTexture(rendu, chemin.c_str());
    if (!image)
    {
        SDL_Log("Impossible de charger %s : %s", chemin.c_str(), SDL_GetError());
    }
    return image;
}

int main(int, char **)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        SDL_Log("Initialisation : %s", SDL_GetError());
        return 1;
    }

    SDL_Window *fenetre = nullptr;
    SDL_Renderer *rendu = nullptr;
    if (!SDL_CreateWindowAndRenderer("Shoot'em Up", LARGEUR_FENETRE, HAUTEUR_FENETRE, 0,
                                     &fenetre, &rendu))
    {
        SDL_Log("Creation de la fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Audio audio;

    if (!audio.initialiser())
    {
        SDL_Log("Le jeu continue sans son");
    }

    const SDL_FRect aireDeJeu{AIRE_X, AIRE_Y, AIRE_LARGEUR, AIRE_HAUTEUR};

    // Les textures du décor (PROVISOIRE : chargées ici en attendant ressources)
    SDL_Texture *texFond = chargerImage(rendu, "fond.png");
    SDL_Texture *texBrume = chargerImage(rendu, "brume.png");
    SDL_Texture *texParticules = chargerImage(rendu, "particules.png");
    SDL_Texture *texBrouillardHaut = chargerImage(rendu, "brouillard_haut.png");
    SDL_Texture *texBrouillardBas = chargerImage(rendu, "brouillard_bas.png");
    SDL_Texture *texJoueur = chargerImage(rendu, "joueur.png");
    SDL_SetTextureScaleMode(texJoueur, SDL_SCALEMODE_NEAREST);
    SDL_Texture *texProjectileJoueur = chargerImage(rendu, "note.png");
    SDL_SetTextureScaleMode(texProjectileJoueur, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureAlphaMod(texProjectileJoueur, 150);
    SDL_Texture *texNotesEnnemis = chargerImage(rendu, "notes-ennemis.png");
    SDL_SetTextureScaleMode(texNotesEnnemis, SDL_SCALEMODE_NEAREST);
    SDL_Texture *texLaserGrille = chargerImage(rendu, "laser.png");
    SDL_SetTextureBlendMode(texLaserGrille, SDL_BLENDMODE_ADD);
    SDL_Texture *texBoss1Phase1 = chargerImage(rendu, "boss 1 phase 1.png");
    SDL_Texture *texBoss1Phase2 = chargerImage(rendu, "boss 1 phase 2.png");
    SDL_SetTextureScaleMode(texBoss1Phase1, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(texBoss1Phase2, SDL_SCALEMODE_NEAREST);
    SDL_Texture *texBoss2Phase1 = chargerImage(rendu, "boss 2 phase 1.png");
    SDL_Texture *texBoss2Transition = chargerImage(rendu, "boss 2 transition.png");
    SDL_Texture *texBoss2Phase2 = chargerImage(rendu, "boss 2 phase 2.png");
    SDL_SetTextureScaleMode(texBoss2Phase1, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(texBoss2Transition, SDL_SCALEMODE_NEAREST);
    SDL_SetTextureScaleMode(texBoss2Phase2, SDL_SCALEMODE_NEAREST);
    SDL_Texture *texEnnemiViseur = chargerImage(rendu, "ennemi_1.png");
    SDL_SetTextureScaleMode(texEnnemiViseur, SDL_SCALEMODE_LINEAR);
    SDL_Texture *texEnnemiDroit = chargerImage(rendu, "ennemi_2.png");
    SDL_Texture *texEnnemiOscillant = chargerImage(rendu, "ennemi_3.png");
    SDL_SetTextureScaleMode(texEnnemiDroit, SDL_SCALEMODE_LINEAR);
    SDL_SetTextureScaleMode(texEnnemiOscillant, SDL_SCALEMODE_LINEAR);
    SDL_Texture *texFondMenu = chargerImage(rendu, "fond_menu.png");
    SDL_Texture *texFondJeu = chargerImage(rendu, "fond_jeu.png");
    SDL_SetTextureColorMod(texFondJeu, static_cast<Uint8>(FOND_JEU_R),
                           static_cast<Uint8>(FOND_JEU_G),
                           static_cast<Uint8>(FOND_JEU_B));

    if (texFond == nullptr || texBrume == nullptr || texParticules == nullptr ||
        texBrouillardHaut == nullptr || texBrouillardBas == nullptr ||
        texJoueur == nullptr || texProjectileJoueur == nullptr ||
        texNotesEnnemis == nullptr || texLaserGrille == nullptr ||
        texBoss1Phase1 == nullptr || texBoss1Phase2 == nullptr ||
        texBoss2Phase1 == nullptr || texBoss2Transition == nullptr ||
        texBoss2Phase2 == nullptr || texEnnemiViseur == nullptr ||
        texEnnemiDroit == nullptr || texEnnemiOscillant == nullptr ||
        texFondMenu == nullptr || texFondJeu == nullptr)
    {
        // SDL_DestroyTexture(nullptr) ne fait rien : on peut tout détruire sans vérifier
        SDL_DestroyTexture(texFond);
        SDL_DestroyTexture(texBrume);
        SDL_DestroyTexture(texParticules);
        SDL_DestroyTexture(texBrouillardHaut);
        SDL_DestroyTexture(texBrouillardBas);
        SDL_DestroyTexture(texJoueur);
        SDL_DestroyTexture(texProjectileJoueur);
        SDL_DestroyTexture(texNotesEnnemis);
        SDL_DestroyTexture(texLaserGrille);
        SDL_DestroyTexture(texBoss1Phase1);
        SDL_DestroyTexture(texBoss1Phase2);
        SDL_DestroyTexture(texBoss2Phase1);
        SDL_DestroyTexture(texBoss2Transition);
        SDL_DestroyTexture(texBoss2Phase2);
        SDL_DestroyTexture(texEnnemiViseur);
        SDL_DestroyTexture(texEnnemiDroit);
        SDL_DestroyTexture(texEnnemiOscillant);
        SDL_DestroyTexture(texFondMenu);
        SDL_DestroyTexture(texFondJeu);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        audio.liberer();
        SDL_Quit();
        return 1;
    }

    const TexturesMonde textures{
        texJoueur,      texProjectileJoueur, texNotesEnnemis, texLaserGrille,
        texBoss1Phase1, texBoss1Phase2,      texBoss2Phase1,  texBoss2Transition,
        texBoss2Phase2, texEnnemiViseur,     texEnnemiDroit,  texEnnemiOscillant};

    // Le décor : du plus loin (lent) au plus proche (rapide)
    constexpr float FACTEUR_FOND = 0.25f;
    constexpr float FACTEUR_BRUME = 0.6f;
    constexpr float FACTEUR_PARTICULES = 1.0f;
    Parallaxe parallaxe;
    parallaxe.ajouterCalque(texFond, FACTEUR_FOND);
    parallaxe.ajouterCalque(texBrume, FACTEUR_BRUME);

    ChampEtoiles champEtoiles;
    champEtoiles.initialiser(NOMBRE_ETOILES);

    Monde monde;

    Niveau niveau;

    try
    {
        niveau = chargerNiveau("niveau1.txt");
    }
    catch (const std::exception &e)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Erreur de chargement du niveau",
                                 e.what(), fenetre);
        SDL_DestroyTexture(texFond);
        SDL_DestroyTexture(texBrume);
        SDL_DestroyTexture(texParticules);
        SDL_DestroyTexture(texBrouillardHaut);
        SDL_DestroyTexture(texBrouillardBas);
        SDL_DestroyTexture(texJoueur);
        SDL_DestroyTexture(texProjectileJoueur);
        SDL_DestroyTexture(texNotesEnnemis);
        SDL_DestroyTexture(texLaserGrille);
        SDL_DestroyTexture(texBoss1Phase1);
        SDL_DestroyTexture(texBoss1Phase2);
        SDL_DestroyTexture(texBoss2Phase1);
        SDL_DestroyTexture(texBoss2Transition);
        SDL_DestroyTexture(texBoss2Phase2);
        SDL_DestroyTexture(texEnnemiViseur);
        SDL_DestroyTexture(texEnnemiDroit);
        SDL_DestroyTexture(texEnnemiOscillant);
        SDL_DestroyTexture(texFondMenu);
        SDL_DestroyTexture(texFondJeu);
        SDL_DestroyRenderer(rendu);
        SDL_DestroyWindow(fenetre);
        audio.liberer();
        SDL_Quit();
        return 1;
    }

    // Les écrans (menu, pause, fin de partie...) : machine à états de Jeu
    Jeu jeu;

    // Enchaînement des boss dans le niveau : 0 = pas encore de boss, 1 = boss 1, 2 = boss
    // 2
    constexpr float DELAI_BOSS_SUIVANT = 3.0f; // pause entre les deux boss
    int numeroBoss = 0;
    float minuteurBossSuivant = 0.0f;

    Declencheur declencheur;
    declencheur.charger(niveau.apparitions);

    float reserve = 0.0f;
    Uint64 precedent = SDL_GetTicksNS();

    bool enCours = true;
    while (enCours)
    {
        SDL_Event evenement;
        while (SDL_PollEvent(&evenement))
        {
            if (evenement.type == SDL_EVENT_QUIT)
            {
                enCours = false;
            }
            if (evenement.type == SDL_EVENT_KEY_DOWN && !evenement.key.repeat)
            {
                // Toutes les touches passent par Jeu : c'est lui qui sait quoi en faire
                // selon l'écran (Échap = pause en jeu, retour dans les sous-menus...)
                jeu.gererTouche(evenement.key.scancode);

                // TOUCHES DE TEST (seulement pendant le jeu) : à retirer au nettoyage
                if (jeu.getEcran() == Ecran::Jeu)
                {
                    // E = un ennemi au hasard
                    if (evenement.key.scancode == SDL_SCANCODE_E)
                    {
                        monde.faireApparaitre(static_cast<TypeEnnemi>(std::rand() % 3),
                                              std::rand() % NOMBRE_ENTREES);
                    }
                    // B = boss 1, V = boss 2 (contournent numeroBoss : pas de victoire)
                    if (evenement.key.scancode == SDL_SCANCODE_B)
                    {
                        monde.faireApparaitreBoss(TypeBoss::Boss1);
                    }
                    if (evenement.key.scancode == SDL_SCANCODE_V)
                    {
                        monde.faireApparaitreBoss(TypeBoss::Boss2);
                    }
                }
            }
        }
        // "Quitter" choisi dans le menu
        if (jeu.doitQuitter())
        {
            enCours = false;
        }
        if (!enCours)
            break;

        // "Jouer" choisi dans le menu : partie neuve (remplace l'ancienne touche R)
        if (jeu.nouvellePartieDemandee())
        {
            monde = Monde{}; // monde neuf : joueur, score, ennemis, pool, boss
            declencheur.charger(niveau.apparitions); // les apparitions repartent de 0
            numeroBoss = 0;
            minuteurBossSuivant = 0.0f;
            jeu.partieLancee();
        }

        const Uint64 maintenant = SDL_GetTicksNS();
        reserve += std::min((maintenant - precedent) / 1.0e9f, 0.1f);
        precedent = maintenant;

        const bool *touches = SDL_GetKeyboardState(nullptr);
        const float dx = static_cast<float>(touches[SDL_SCANCODE_RIGHT]) -
                         static_cast<float>(touches[SDL_SCANCODE_LEFT]);
        const float dy = static_cast<float>(touches[SDL_SCANCODE_DOWN]) -
                         static_cast<float>(touches[SDL_SCANCODE_UP]);
        const bool focusActif = touches[SDL_SCANCODE_LSHIFT];
        const bool tirActif = touches[SDL_SCANCODE_SPACE];
        Entrees entrees = {dx, dy, focusActif, tirActif};

        while (reserve >= PAS_FIXE)
        {
            // Le monde n'avance QUE sur l'écran Jeu : menu, pause et fin de partie = figé
            if (jeu.getEcran() == Ecran::Jeu)
            {
                declencheur.mettreAJour(PAS_FIXE, niveau.vitesse, monde);

                // Boss 1 : quand la distance du niveau est atteinte
                if (numeroBoss == 0 && niveau.distanceBoss >= 0.0f &&
                    declencheur.getDistance() >= niveau.distanceBoss)
                {
                    monde.faireApparaitreBoss(TypeBoss::Boss1);
                    numeroBoss = 1;
                }

                // Boss 2 : quelques secondes après la mort du boss 1
                const Boss &boss = monde.getBoss();
                if (numeroBoss == 1 && boss.estDetruit())
                {
                    minuteurBossSuivant += PAS_FIXE;
                    if (minuteurBossSuivant >= DELAI_BOSS_SUIVANT)
                    {
                        monde.faireApparaitreBoss(TypeBoss::Boss2);
                        numeroBoss = 2;
                    }
                }

                monde.mettreAJour(PAS_FIXE, entrees);

                const EvenementsMonde &evenements = monde.getEvenements();
                if (evenements.tirJoueur)
                {
                    audio.jouer(Son::Tir);
                }
                if (evenements.ennemiDetruit)
                {
                    audio.jouer(Son::Impact);
                }
                if (evenements.viePerdue)
                {
                    audio.jouer(Son::Degat);
                }
                if (evenements.ennemiTouche)
                {
                    audio.jouer(Son::Touche);
                }

                parallaxe.mettreAJour(PAS_FIXE, niveau.vitesse);
                champEtoiles.mettreAJour(PAS_FIXE, niveau.vitesse);

                // Fin de partie : on change d'écran, donc le monde se fige tout seul
                if (monde.estPerdu())
                {
                    jeu.finDePartie(false, monde.getScore());
                }
                else if (numeroBoss == 2 && monde.getBoss().estDetruit())
                {
                    jeu.finDePartie(true, monde.getScore());
                }
            }
            // Toujours consommer la réserve, sinon cette boucle ne finit jamais
            reserve -= PAS_FIXE;
        }

        SDL_SetRenderDrawColor(rendu, 12, 12, 24, 255);
        SDL_RenderClear(rendu);

        const Ecran ecran = jeu.getEcran();
        if (ecran == Ecran::Menu)
        {
            dessinerMenu(rendu, jeu, texFondMenu);
        }
        else if (ecran == Ecran::Commandes)
        {
            dessinerCommandes(rendu, texFondMenu);
        }
        else if (ecran == Ecran::Credits)
        {
            // EN ATTENDANT dessinerCredits : le fond du menu seul
            SDL_RenderTexture(rendu, texFondMenu, nullptr, nullptr);
        }
        else
        {
            // Jeu, Pause, Victoire, Defaite : le jeu est dessiné (figé hors de Jeu)

            // 1. Le décor de fond sur toute la fenêtre (sous l'aire et le HUD)
            SDL_RenderTexture(rendu, texFondJeu, nullptr, nullptr);

            // 2. La "fenêtre" de jeu, sombre, posée par-dessus
            SDL_SetRenderDrawColor(rendu, 12, 12, 24, 255);
            SDL_RenderFillRect(rendu, &aireDeJeu);

            // 3. Le contenu de l'aire (comme avant)
            SDL_SetRenderDrawColor(rendu, 28, 36, 64, 255);
            parallaxe.dessiner(rendu);
            champEtoiles.dessiner(rendu);

            const SDL_FRect brouillardHaut{AIRE_X, AIRE_Y, AIRE_LARGEUR,
                                           HAUTEUR_BROUILLARD};
            const SDL_FRect brouillardBas{AIRE_X,
                                          AIRE_Y + AIRE_HAUTEUR - HAUTEUR_BROUILLARD,
                                          AIRE_LARGEUR, HAUTEUR_BROUILLARD};
            SDL_RenderTexture(rendu, texBrouillardHaut, nullptr, &brouillardHaut);
            SDL_RenderTexture(rendu, texBrouillardBas, nullptr, &brouillardBas);

            dessinerMonde(rendu, monde, textures);
            SDL_SetRenderDrawColor(rendu, 57, 197, 187, 255);
            SDL_RenderRect(rendu, &aireDeJeu);
            dessinerHUD(rendu, monde, niveau, declencheur);

            const std::string texteProjectiles =
                "Projectiles : " + std::to_string(monde.nombreDeProjectilesActifs());

            SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
            SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 100, texteProjectiles.c_str());

            const std::string texteDistance =
                "Distance : " +
                std::to_string(static_cast<int>(declencheur.getDistance()));
            const std::string texteEnnemis =
                "Ennemis : " + std::to_string(monde.getEnnemis().size());
            SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 116, texteDistance.c_str());
            SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 132, texteEnnemis.c_str());

            // Debug (CDC) : la prochaine apparition prévue, ou "aucune" à la fin du
            // niveau
            const float distanceProchaine = declencheur.getDistanceProchaine();
            const std::string texteProchaine =
                distanceProchaine >= 0.0f
                    ? "Prochaine : " + std::to_string(static_cast<int>(distanceProchaine))
                    : "Prochaine : aucune";
            SDL_RenderDebugText(rendu, HUD_X, AIRE_Y + 148, texteProchaine.c_str());

            if (ecran == Ecran::Pause)
            {
                dessinerPause(rendu, jeu);
            }
            else if (ecran == Ecran::Victoire || ecran == Ecran::Defaite)
            {
                // PROVISOIRE (en attendant dessinerFinDePartie) : texte au centre de
                // l'aire, 8 px par lettre
                const std::string titre =
                    (ecran == Ecran::Victoire) ? "VICTOIRE !" : "PERDU";
                const std::string score =
                    "Score : " + std::to_string(jeu.getScoreFinal());
                const std::string aide = "Entree : menu";
                const float centreX = AIRE_X + AIRE_LARGEUR / 2;
                const float centreY = AIRE_Y + AIRE_HAUTEUR / 2;
                SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
                SDL_RenderDebugText(rendu,
                                    centreX - static_cast<float>(titre.size()) * 8.0f / 2,
                                    centreY - 16.0f, titre.c_str());
                SDL_RenderDebugText(rendu,
                                    centreX - static_cast<float>(score.size()) * 8.0f / 2,
                                    centreY, score.c_str());
                SDL_RenderDebugText(rendu,
                                    centreX - static_cast<float>(aide.size()) * 8.0f / 2,
                                    centreY + 24.0f, aide.c_str());
            }
        }

        SDL_RenderPresent(rendu);
        SDL_Delay(1);
    }
    SDL_DestroyTexture(texFond);
    SDL_DestroyTexture(texBrume);
    SDL_DestroyTexture(texParticules);
    SDL_DestroyTexture(texBrouillardHaut);
    SDL_DestroyTexture(texBrouillardBas);
    SDL_DestroyTexture(texJoueur);
    SDL_DestroyTexture(texProjectileJoueur);
    SDL_DestroyTexture(texNotesEnnemis);
    SDL_DestroyTexture(texLaserGrille);
    SDL_DestroyTexture(texBoss1Phase1);
    SDL_DestroyTexture(texBoss1Phase2);
    SDL_DestroyTexture(texBoss2Phase1);
    SDL_DestroyTexture(texBoss2Transition);
    SDL_DestroyTexture(texBoss2Phase2);
    SDL_DestroyTexture(texEnnemiViseur);
    SDL_DestroyTexture(texEnnemiDroit);
    SDL_DestroyTexture(texEnnemiOscillant);
    SDL_DestroyTexture(texFondMenu);
    SDL_DestroyTexture(texFondJeu);

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    audio.liberer();
    SDL_Quit();
    return 0;
}
