#pragma once
#include "boss.hpp"

// Boss 1 : anneaux troués (phase 1), grille de lasers (phase 2), rage à 25 %
class Boss1 : public Boss
{
public:
    explicit Boss1(bool estActif);
    bool annonceAnneauRage() const override;

protected:
    void deplacer(float duree) override;
    void mettreAJourSalve(float duree) override;
    float dureeRepos() const override;
    void entrerPhase2() override;
    void tirer(Tireur &tireur) override;

private:
    bool estEnRage() const;

    bool anneauRageTire = false;
    Vecteur2 destinationRage = {};
};
