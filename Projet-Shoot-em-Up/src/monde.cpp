#include "monde.hpp"
#include "constantes.hpp"
#include <cassert>

Monde::Monde()
{
    projectiles.resize(TAILLE_POOL_PROJECTILES);
    for (int i = TAILLE_POOL_PROJECTILES - 1; i >= 0; --i)
    {
        indicesLibres.push_back(i);
    }
}

void Monde::mettreAJour(float duree, const Entrees &entrees)
{
    joueur.mettreAJour(duree, entrees.dx, entrees.dy, entrees.focus);
    if (entrees.tirActif && joueur.peutTirer())
    {
        creerProjectile(joueur.getPosition(), {0.0f, -VITESSE_TIR_JOUEUR},
                        RAYON_TIR_JOUEUR, Camp::Joueur);
        joueur.tirer();
    }
    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        Projectile &projectile = projectiles[i];
        if (!projectile.actif)
        {
            continue;
        }
        projectile.avancer(duree);
        if (projectile.estSorti())
        {
            libererProjectile(i);
        }
    }
    for (Ennemi &ennemi : ennemis)
    {
        ennemi.mettreAJour(duree);
    }
    for (int i = static_cast<int>(ennemis.size()) - 1; i >= 0; --i)
    {
        if (!ennemis[i].estActif())
        {
            ennemis.erase(ennemis.begin() + i);
        }
    }
}

void Monde::faireApparaitre(TypeEnnemi type, int couloir)
{
    assert(couloir >= 0 && couloir < NOMBRE_COULOIRS);
    const Vecteur2 depart{centreCouloir(couloir), AIRE_Y - HAUTEUR_APPARITION};
    ennemis.push_back(Ennemi(type, depart));
}

const Joueur &Monde::getJoueur() const
{
    return joueur;
}

const std::vector<Ennemi> &Monde::getEnnemis() const
{
    return ennemis;
}

const std::vector<Projectile> &Monde::getProjectiles() const
{
    return projectiles;
}

int Monde::getScore() const
{
    return score;
}

int Monde::nombreDeProjectilesActifs() const
{
    return TAILLE_POOL_PROJECTILES - indicesLibres.size();
}

void Monde::creerProjectile(Vecteur2 position, Vecteur2 vitesse, float rayon, Camp camp)
{
    if (indicesLibres.empty())
    {
        return;
    }
    int indice = indicesLibres.back();
    indicesLibres.pop_back();
    projectiles[indice] = {position, vitesse, rayon, camp, true};
}

void Monde::libererProjectile(int indice)
{
    projectiles[indice].actif = false;
    indicesLibres.push_back(indice);
}
