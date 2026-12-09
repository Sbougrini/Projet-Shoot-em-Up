#include "apparition.hpp"
#include <algorithm>

void Declencheur::charger(const std::vector<Apparition> &liste)
{
    apparitions = liste;
    std::stable_sort(
        apparitions.begin(), apparitions.end(),
        [](const Apparition &a, const Apparition &b) { return a.distance < b.distance; });
    prochaine = 0;
    distance = 0;
}

void Declencheur::mettreAJour(float duree, float vitesse, Monde &monde)
{
    distance += vitesse * duree;

    while (prochaine < apparitions.size() && apparitions[prochaine].distance <= distance)
    {
        const Apparition &apparition = apparitions[prochaine];
        monde.faireApparaitre(apparition.type, apparition.entree);
        ++prochaine;
    }
}

bool Declencheur::estTermine() const
{
    return prochaine >= apparitions.size();
}

float Declencheur::getDistance() const
{
    return distance;
}

float Declencheur::getDistanceProchaine() const
{
    if (estTermine())
    {
        return -1.0f;
    }

    return apparitions[prochaine].distance;
}
