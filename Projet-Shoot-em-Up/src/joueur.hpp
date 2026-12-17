#pragma once
#include "constantes.hpp"
#include "vecteur.hpp"

class Joueur
{
public:
    void mettreAJour(float duree, float dx, float dy, bool focusActif);
    bool peutTirer() const;
    void tirer();
    bool estInvulnerable() const;
    void recevoirCoup();
    void replacer();

    Vecteur2 getPosition() const;
    int getVies() const;
    bool estEnFocus() const;
    float getDirectionX() const;

private:
    static constexpr float DISTANCE_BAS_DEPART = 64.0f;
    Vecteur2 position = {AIRE_X + AIRE_LARGEUR / 2,
                         AIRE_Y + AIRE_HAUTEUR - DISTANCE_BAS_DEPART};
    bool focus = false;
    int vies = VIES_DEPART;
    float minuteurInvulnerabilite = 0.0f;
    float minuteurTir = 0.0f;
    float directionX = 0.0f;
};