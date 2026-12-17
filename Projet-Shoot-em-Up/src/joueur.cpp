#include "joueur.hpp"
#include <algorithm>
#include <cmath>

void Joueur::mettreAJour(float duree, float dx, float dy, bool focusActif)
{
    focus = focusActif;
    directionX = dx;
    const float vitesse = focus ? VITESSE_FOCUS : VITESSE_JOUEUR;

    const float longueur = std::sqrt(dx * dx + dy * dy);
    if (longueur > 0.0f)
    {
        position.x += dx / longueur * vitesse * duree;
        position.y += dy / longueur * vitesse * duree;
    }

    position.x = std::clamp(position.x, AIRE_X + TAILLE_SPRITE_JOUEUR / 2,
                            AIRE_X + AIRE_LARGEUR - TAILLE_SPRITE_JOUEUR / 2);
    position.y = std::clamp(position.y, AIRE_Y + TAILLE_SPRITE_JOUEUR / 2,
                            AIRE_Y + AIRE_HAUTEUR - TAILLE_SPRITE_JOUEUR / 2);

    minuteurInvulnerabilite = std::max(0.0f, minuteurInvulnerabilite - duree);
    minuteurTir = std::max(0.0f, minuteurTir - duree);
}

bool Joueur::peutTirer() const
{
    if (minuteurTir <= 0.0f)
    {
        return true;
    }
    return false;
}

void Joueur::tirer()
{
    minuteurTir = 1.0f / CADENCE_TIR_JOUEUR;
}

bool Joueur::estInvulnerable() const
{
    if (minuteurInvulnerabilite > 0.0f)
    {
        return true;
    }
    return false;
}

void Joueur::recevoirCoup()
{
    if (estInvulnerable() || vies <= 0)
    {
        return;
    }
    --vies;
    minuteurInvulnerabilite = DUREE_INVULNERABILITE;
}

Vecteur2 Joueur::getPosition() const
{
    return position;
}

int Joueur::getVies() const
{
    return vies;
}

bool Joueur::estEnFocus() const
{
    return focus;
}

float Joueur::getDirectionX() const
{
    return directionX;
}

// Retour à la position de départ (nouveau niveau)
void Joueur::replacer()
{
    position = {AIRE_X + AIRE_LARGEUR / 2, AIRE_Y + AIRE_HAUTEUR - DISTANCE_BAS_DEPART};
    directionX = 0.0f;
    focus = false;
}
