#pragma once
#include "constantes.hpp"
#include "tireur.hpp"
#include "vecteur.hpp"
#include <memory>

enum class PhaseBoss
{
    Entree,
    Phase1,
    Transition,
    Phase2,
    Detruit
};

enum class EtatAttaque
{
    Avertissement,
    Salve,
    Repos
};

enum class TypeBoss
{
    Boss1,
    Boss2
};

// Classe mère : entrée, phases (changement à 50 %), cycle avertissement / salve / repos.
// Chaque boss (classe fille) choisit ses salves et ses tirs.
class Boss
{
public:
    virtual ~Boss() = default;

    void mettreAJour(float duree, Tireur &tireur);
    bool toucher();
    virtual bool annonceAnneauRage() const;

    bool estActif() const;
    bool estDetruit() const;
    Vecteur2 getPosition() const;
    float getRayon() const;
    int getPv() const;
    int getPvMax() const;
    PhaseBoss getPhase() const;
    EtatAttaque getEtatAttaque() const;
    TypeBoss getType() const;
    float getAngleTrou() const;
    float getMinuteur() const;
    Vecteur2 getDecalageGrille() const;
    float getProgressionTransition() const;

protected:
    Boss(TypeBoss typeBoss, bool estActif);

    virtual void avancerMinuteurs(float duree);
    virtual void deplacer(float duree);
    virtual void mettreAJourSalve(float duree) = 0;
    virtual float dureeRepos() const;
    virtual void attaqueSuivante();
    virtual void entrerPhase2();
    virtual void reinitialiserAttaque();
    virtual void tirer(Tireur &tireur) = 0;

    void finirSalve();
    bool pvSousLeQuart() const;

    Vecteur2 position = {};
    PhaseBoss phase = PhaseBoss::Entree;
    EtatAttaque etatAttaque = EtatAttaque::Avertissement;
    float minuteur = 0.0f;
    float angleTrou = 0.0f;

private:
    void mettreAJourEntree(float duree);
    void mettreAJourCombat(float duree);
    void mettreAJourTransition();
    void commencerAttaque();
    bool estVulnerable() const;

    TypeBoss type = TypeBoss::Boss1;
    Vecteur2 cible = {};
    Vecteur2 decalageGrille = {};
    int pv = PV_BOSS;
    int pvMax = PV_BOSS;
    bool actif = false;
};

// Crée le bon boss (classe fille) selon son type
std::unique_ptr<Boss> creerBoss(TypeBoss type);

// Un boss pas encore apparu (avant le premier boss du niveau)
std::unique_ptr<Boss> creerBossInactif();
