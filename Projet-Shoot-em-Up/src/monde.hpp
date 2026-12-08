#pragma once
#include "joueur.hpp"
#include "projectile.hpp"
#include "ennemi.hpp"
#include <vector>

struct Entrees
{
    float dx = 0.0f;
    float dy = 0.0f;
    bool focus = false;
    bool tirActif = false;
};

class Monde
{
public:
    Monde();
    void mettreAJour(float duree, const Entrees &entrees);
    void faireApparaitre(TypeEnnemi type, int couloir);

    const Joueur &getJoueur() const;
    const std::vector<Ennemi> &getEnnemis() const;
    const std::vector<Projectile> &getProjectiles() const;
    int getScore() const;
    int nombreDeProjectilesActifs() const;

private:
    Joueur joueur;
    std::vector<Projectile> projectiles;
    std::vector<Ennemi> ennemis;
    std::vector<int> indicesLibres;
    int score = 0;
    static constexpr float HAUTEUR_APPARITION = 32.0f;

    void creerProjectile(Vecteur2 position, Vecteur2 vitesse, float rayon, Camp camp);
    void libererProjectile(int indice);
};