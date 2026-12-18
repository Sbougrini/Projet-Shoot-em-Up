#pragma once
#include "ennemi.hpp"
#include "monde.hpp"
#include <vector>

struct Apparition
{
    TypeEnnemi type = TypeEnnemi::Droit;
    float distance = 0.0f;
    int entree = 0;
    int ligne = 0;
};

class Declencheur
{
public:
    void charger(const std::vector<Apparition> &liste);
    void mettreAJour(float duree, float vitesse, Monde &monde);
    bool estTermine() const;
    float getDistance() const;
    float getDistanceProchaine() const;

private:
    std::vector<Apparition> apparitions;
    size_t prochaine = 0;
    float distance = 0.0f;
};