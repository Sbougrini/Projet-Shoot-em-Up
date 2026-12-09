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