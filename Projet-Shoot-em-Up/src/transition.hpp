#pragma once
#include "vecteur.hpp"

// Cinématique entre le niveau 1 et le niveau 2
enum class PhaseTransition
{
    ArriveeTrouNoir,
    Recentrage,
    Depart,
    Noir,
    Projecteurs,
    ArriveeMiku,
    Finie
};

class Transition
{
public:
    void demarrer(Vecteur2 positionJoueur, Vecteur2 positionFinale);
    void mettreAJour(float duree);

    PhaseTransition getPhase() const;
    bool estFinie() const;
    bool decorDefile() const;
    bool estSurScene() const;
    float getYTrouNoir() const;
    Vecteur2 getPositionMiku() const;
    float getEchelleMiku() const;
    float getAlphaNoir() const;
    int getProjecteursAllumes() const;

private:
    void changerPhase(PhaseTransition nouvellePhase);
    void arriveeTrouNoir(float duree);
    void recentrage();
    void depart();
    void allumerProjecteurs();
    void arriveeMiku();

    PhaseTransition phase = PhaseTransition::Finie;
    float minuteur = 0.0f;
    float yTrouNoir = 0.0f;
    Vecteur2 positionMiku = {};
    Vecteur2 positionDepart = {};
    Vecteur2 positionArrivee = {};
    float echelleMiku = 1.0f;
    float alphaNoir = 0.0f;
    int projecteursAllumes = 0;
};
