#include "partie.hpp"
#include "affichage.hpp"
#include "constantes.hpp"
#include "interface.hpp"
#include <algorithm>
#include <exception>

namespace
{

constexpr SDL_FRect AIRE_DE_JEU{AIRE_X, AIRE_Y, AIRE_LARGEUR, AIRE_HAUTEUR};

// Joue le son si l'évènement a eu lieu
void jouerSi(bool evenement, Son son, Audio &audio)
{
    if (evenement)
    {
        audio.jouer(son);
    }
}

// Un son par évènement du monde
void jouerSons(const EvenementsMonde &evenements, Audio &audio)
{
    jouerSi(evenements.tirJoueur, Son::Tir, audio);
    jouerSi(evenements.ennemiDetruit, Son::Impact, audio);
    jouerSi(evenements.viePerdue, Son::Degat, audio);
    jouerSi(evenements.ennemiTouche, Son::Touche, audio);
    jouerSi(evenements.rireBoss, Son::Rire, audio);
    jouerSi(evenements.mortBoss, Son::MortBoss, audio);
    jouerSi(evenements.transitionBoss1, Son::TransitionBoss1, audio);
    jouerSi(evenements.mortBoss1, Son::MortBoss1, audio);
}

} // namespace

void Partie::initialiser(const Ressources &ressources)
{
    parallaxeEspace.ajouterCalque(ressources.fond, FACTEUR_FOND);
    parallaxeEspace.ajouterCalque(ressources.brume, FACTEUR_BRUME);
    parallaxeScene.ajouterCalque(ressources.scene, FACTEUR_SCENE);
    champEtoiles.initialiser(NOMBRE_ETOILES);
}

// Nouvelle partie : monde neuf, niveau 1
bool Partie::commencer()
{
    monde = Monde{};
    bossApparu = false;
    sceneBossActive = false;
    return chargerNiveau(1);
}

bool Partie::chargerNiveau(int numero)
{
    try
    {
        niveau = ::chargerNiveau(FICHIERS_NIVEAUX[numero - 1]);
    }
    catch (const std::exception &e)
    {
        erreur = e.what();
        return false;
    }
    numeroNiveau = numero;
    declencheur.charger(niveau.apparitions);
    return true;
}

const std::string &Partie::getErreur() const
{
    return erreur;
}

// Renvoie false si un niveau n'a pas pu être chargé
bool Partie::mettreAJour(float duree, const Entrees &entrees, Jeu &jeu, Audio &audio)
{
    if (jeu.getEcran() == Ecran::Jeu)
    {
        mettreAJourJeu(duree, entrees, jeu, audio);
    }
    else if (jeu.getEcran() == Ecran::Transition)
    {
        return mettreAJourTransition(duree, jeu, audio);
    }
    return true;
}

void Partie::mettreAJourJeu(float duree, const Entrees &entrees, Jeu &jeu, Audio &audio)
{
    declencheur.mettreAJour(duree, niveau.vitesse, monde);
    faireApparaitreBoss(audio);

    // Le décor défile jusqu'à ce que la scène du boss soit en place
    if (sceneBossActive)
    {
        decalageSceneBoss = std::min(0.0f, decalageSceneBoss + niveau.vitesse * duree);
    }
    if (!sceneBossActive || decalageSceneBoss < 0.0f)
    {
        faireDefilerDecor(duree);
    }

    monde.mettreAJour(duree, entrees);
    jouerSons(monde.getEvenements(), audio);
    verifierFin(jeu);
}

void Partie::faireApparaitreBoss(Audio &audio)
{
    if (bossApparu || niveau.distanceBoss < 0.0f ||
        declencheur.getDistance() < niveau.distanceBoss)
    {
        return;
    }
    monde.faireApparaitreBoss(numeroNiveau == 1 ? TypeBoss::Boss1 : TypeBoss::Boss2);
    bossApparu = true;
    if (numeroNiveau == 1)
    {
        audio.jouer(Son::EntreeBoss1);
    }
    else
    {
        sceneBossActive = true;
        decalageSceneBoss = -AIRE_HAUTEUR;
        audio.jouer(Son::EntreeBoss);
    }
}

void Partie::faireDefilerDecor(float duree)
{
    parallaxeEspace.mettreAJour(duree, niveau.vitesse);
    parallaxeScene.mettreAJour(duree, niveau.vitesse);
    champEtoiles.mettreAJour(duree, niveau.vitesse);
}

// Défaite, victoire, ou cinématique vers le niveau 2
void Partie::verifierFin(Jeu &jeu)
{
    if (monde.estPerdu())
    {
        jeu.finDePartie(false, monde.getScore());
        return;
    }
    if (!bossApparu || !monde.getBoss().estDetruit())
    {
        return;
    }
    if (numeroNiveau == 1)
    {
        const Vecteur2 positionMiku = monde.getJoueur().getPosition();
        monde.preparerNiveauSuivant();
        transition.demarrer(positionMiku, monde.getJoueur().getPosition());
        jeu.demarrerTransition();
    }
    else
    {
        jeu.finDePartie(true, monde.getScore());
    }
}

bool Partie::mettreAJourTransition(float duree, Jeu &jeu, Audio &audio)
{
    const int allumesAvant = transition.getProjecteursAllumes();
    transition.mettreAJour(duree);
    if (transition.getProjecteursAllumes() > allumesAvant)
    {
        audio.jouer(Son::Projecteur); // une nouvelle paire de projecteurs s'allume
    }
    if (transition.decorDefile())
    {
        faireDefilerDecor(duree);
    }
    if (!transition.estFinie())
    {
        return true;
    }
    bossApparu = false;
    jeu.finirTransition();
    return chargerNiveau(2);
}

void Partie::dessiner(SDL_Renderer *rendu, const Ressources &ressources, Ecran ecran,
                      bool afficherDebug) const
{
    // Fond de la fenêtre, puis l'aire de jeu sombre
    SDL_RenderTexture(rendu, ressources.fondJeu, nullptr, nullptr);
    SDL_SetRenderDrawColor(rendu, 12, 12, 24, 255);
    SDL_RenderFillRect(rendu, &AIRE_DE_JEU);

    dessinerDecor(rendu, ressources, ecran);

    if (ecran == Ecran::Transition)
    {
        dessinerTransition(rendu, transition, ressources.joueur, ressources.trouNoir,
                           ressources.projecteurs);
    }
    else
    {
        dessinerMonde(rendu, monde, ressources.texturesMonde());
    }

    // Cadre de l'aire, HUD et debug
    SDL_SetRenderDrawColor(rendu, 57, 197, 187, 255);
    SDL_RenderRect(rendu, &AIRE_DE_JEU);
    dessinerHUD(rendu, monde, niveau, declencheur);
    if (afficherDebug)
    {
        dessinerDebug(rendu, monde, declencheur);
    }
}

// L'espace au niveau 1, la salle de concert au niveau 2
void Partie::dessinerDecor(SDL_Renderer *rendu, const Ressources &ressources,
                           Ecran ecran) const
{
    const bool surScene =
        (ecran == Ecran::Transition) ? transition.estSurScene() : numeroNiveau == 2;

    if (!surScene)
    {
        parallaxeEspace.dessiner(rendu);
        champEtoiles.dessiner(rendu);
        const SDL_FRect haut{AIRE_X, AIRE_Y, AIRE_LARGEUR, HAUTEUR_BROUILLARD};
        const SDL_FRect bas{AIRE_X, AIRE_Y + AIRE_HAUTEUR - HAUTEUR_BROUILLARD,
                            AIRE_LARGEUR, HAUTEUR_BROUILLARD};
        SDL_RenderTexture(rendu, ressources.brouillardHaut, nullptr, &haut);
        SDL_RenderTexture(rendu, ressources.brouillardBas, nullptr, &bas);
        return;
    }

    parallaxeScene.dessiner(rendu);
    if (sceneBossActive)
    {
        const SDL_Rect zone{static_cast<int>(AIRE_X), static_cast<int>(AIRE_Y),
                            static_cast<int>(AIRE_LARGEUR),
                            static_cast<int>(AIRE_HAUTEUR)};
        SDL_SetRenderClipRect(rendu, &zone);
        const SDL_FRect destination{AIRE_X, AIRE_Y + decalageSceneBoss, AIRE_LARGEUR,
                                    AIRE_HAUTEUR};
        SDL_RenderTexture(rendu, ressources.sceneBoss, nullptr, &destination);
        SDL_SetRenderClipRect(rendu, nullptr);
    }
}
