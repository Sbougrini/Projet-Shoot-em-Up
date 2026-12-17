#pragma once
#include "apparition.hpp"
#include "audio.hpp"
#include "champEtoiles.hpp"
#include "jeu.hpp"
#include "monde.hpp"
#include "niveau.hpp"
#include "parallaxe.hpp"
#include "ressources.hpp"
#include "transition.hpp"
#include <SDL3/SDL.h>
#include <string>

// Une partie : la campagne (2 niveaux), le monde, le décor et la cinématique
class Partie
{
public:
    void initialiser(const Ressources &ressources);
    bool commencer();
    bool mettreAJour(float duree, const Entrees &entrees, Jeu &jeu, Audio &audio);
    void dessiner(SDL_Renderer *rendu, const Ressources &ressources, Ecran ecran,
                  bool afficherDebug) const;
    const std::string &getErreur() const;

private:
    bool chargerNiveau(int numero);
    void mettreAJourJeu(float duree, const Entrees &entrees, Jeu &jeu, Audio &audio);
    bool mettreAJourTransition(float duree, Jeu &jeu, Audio &audio);
    void faireApparaitreBoss(Audio &audio);
    void faireDefilerDecor(float duree);
    void verifierFin(Jeu &jeu);
    void dessinerDecor(SDL_Renderer *rendu, const Ressources &ressources, Ecran ecran) const;

    Monde monde;
    Niveau niveau;
    Declencheur declencheur;
    Transition transition;
    Parallaxe parallaxeEspace;
    Parallaxe parallaxeScene;
    ChampEtoiles champEtoiles;

    int numeroNiveau = 1;
    bool bossApparu = false;
    bool sceneBossActive = false;
    float decalageSceneBoss = -AIRE_HAUTEUR;
    std::string erreur;
};
