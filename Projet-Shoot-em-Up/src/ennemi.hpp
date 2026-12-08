#pragma once
#include "constantes.hpp"
#include "vecteur.hpp"

enum class TypeEnnemi
{
    Droit,
    Oscillant,
    Viseur
};

enum class PhaseEnnemi
{
    Entree,
    Stationnement,
    Sortie
};

class Ennemi
{
public:
    Ennemi(TypeEnnemi typeEnnemi, Vecteur2 positionDepart, Vecteur2 directionEntree);
    void mettreAJour(float duree);
    bool toucher();
    bool peutTirer() const;
    void tirer();


    bool estActif() const;
    Vecteur2 getPosition() const;
    float getRayon() const;
    int getPoints() const;
    TypeEnnemi getType() const;

private:
    TypeEnnemi type = TypeEnnemi::Droit;
    PhaseEnnemi phase = PhaseEnnemi::Entree;
    Vecteur2 cible = {};
    Vecteur2 position = {};
    Vecteur2 direction = {0.0f, 1.0f};
    int pv = 0;
    int points = 0;
    float vitesse = 0.0f;
    float rayon = 0.0f;
    float tempsPhase = 0.0f;
    float minuteurTir = 0.0f;
    float intervalleTir = 0.0f;
    bool actif = false;

    static constexpr int PV_DROIT = 3;
    static constexpr int POINTS_DROIT = 100;
    static constexpr float VITESSE_DROIT = 120.0f;
    static constexpr float RAYON_DROIT = 16.0f;
    static constexpr float DISTANCE_ENTREE = 140.0f;
    static constexpr float DUREE_STATIONNEMENT = 8.0f;
    static constexpr float INTERVALLE_TIR_DROIT = 1.2f;
    static constexpr float INTERVALLE_TIR_OSCILLANT = 1.6f;
    static constexpr float INTERVALLE_TIR_VISEUR = 1.0f;
    static constexpr float DELAI_PREMIER_TIR = 0.3f;
};