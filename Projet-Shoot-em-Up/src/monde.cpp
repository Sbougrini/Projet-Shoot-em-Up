#include "monde.hpp"
#include "constantes.hpp"
#include <array>
#include <cassert>

namespace
{

bool cerclesSeTouchent(Vecteur2 centreA, float rayonA, Vecteur2 centreB, float rayonB)
{
    const float dx = centreB.x - centreA.x;
    const float dy = centreB.y - centreA.y;
    const float sommeRayons = rayonA + rayonB;
    return dx * dx + dy * dy < sommeRayons * sommeRayons;
}

struct PointEntree
{
    Vecteur2 position;
    Vecteur2 direction;
};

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

} // namespace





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
        const Vecteur2 positionJoueur = joueur.getPosition();
        const Vecteur2 vitesseTir{0.0f, -VITESSE_TIR_JOUEUR};
        creerProjectile({positionJoueur.x - ECART_TIRS_JOUEUR, positionJoueur.y},
                        vitesseTir, RAYON_TIR_JOUEUR, Camp::Joueur);
        creerProjectile({positionJoueur.x + ECART_TIRS_JOUEUR, positionJoueur.y},
                        vitesseTir, RAYON_TIR_JOUEUR, Camp::Joueur);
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
    // Collisions : chaque tir du joueur contre chaque ennemi
    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        const Projectile &projectile = projectiles[i];
        if (!projectile.actif || projectile.camp != Camp::Joueur)
        {
            continue; // emplacement libre, ou tir ennemi
        }
        for (Ennemi &ennemi : ennemis)
        {
            if (!ennemi.estActif() ||
                !cerclesSeTouchent(projectile.position, projectile.rayon,
                                   ennemi.getPosition(), ennemi.getRayon()))
            {
                continue;
            }
            libererProjectile(i); // la balle disparaît au contact
            if (ennemi.toucher()) // vrai seulement pour le coup qui le détruit
            {
                score += ennemi.getPoints();
            }
            break; // un projectile touche au plus une cible (CDC)
        }
    }

    for (int i = static_cast<int>(ennemis.size()) - 1; i >= 0; --i)
    {
        if (!ennemis[i].estActif())
        {
            ennemis.erase(ennemis.begin() + i);
        }
    }
}

void Monde::faireApparaitre(TypeEnnemi type, int entree)
{
    assert(entree >= 0 && entree < NOMBRE_ENTREES);
    const Vecteur2 depart = POINTS_ENTREE[entree].position;
    ennemis.push_back(Ennemi(type, depart, POINTS_ENTREE[entree].direction));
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
