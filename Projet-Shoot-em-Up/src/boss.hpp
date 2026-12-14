#pragma once
#include "constantes.hpp"
#include "vecteur.hpp"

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

class Boss
{
public:
    void activer(TypeBoss typeBoss);
    void mettreAJour(float duree);
    bool toucher();
    bool peutTirer() const;
    void tirer();
    bool annonceAnneauRage() const;
    bool peutTirerAnneauRage() const;
    void tirerAnneauRage();

    bool estActif() const;
    bool estDetruit() const;
    bool estVulnerable() const;
    Vecteur2 getPosition() const;
    float getRayon() const;
    int getPv() const;
    int getPvMax() const;
    PhaseBoss getPhase() const;
    EtatAttaque getEtatAttaque() const;
    TypeBoss getType() const;
    float getAngleTrou() const;
    float getMinuteur() const;
    bool estEnRage() const;
    Vecteur2 getDecalageGrille() const;
    float getProgressionTransition() const;

private:
    Vecteur2 position = {};
    Vecteur2 cible = {};
    Vecteur2 decalageGrille = {};
    int pv = 0;
    int pvMax = 0;
    PhaseBoss phase = PhaseBoss::Entree;
    EtatAttaque etatAttaque = EtatAttaque::Avertissement;
    TypeBoss typeBoss = TypeBoss::Boss1;
    float minuteur = 0.0f;
    float angleTrou = 0.0f;
    bool actif = false;
    bool anneauRageTire = false;
    Vecteur2 destinationRage = {};

    static constexpr int PV_BOSS = 300;
    static constexpr float RAYON_BOSS = 40.0f;
    static constexpr float VITESSE_ENTREE_BOSS = 80.0f;
    static constexpr float DUREE_AVERTISSEMENT = 0.8f;
    static constexpr float DUREE_REPOS = 1.0f;
    static constexpr float DUREE_TRANSITION = 1.5f;
    static constexpr float DUREE_GRILLE = 1.0f;
    static constexpr float DUREE_ANNONCE_RAGE = 0.6f;
    static constexpr float DUREE_REPOS_RAGE = 2.0f;
    static constexpr float VITESSE_RAGE = 150.0f;

    void commencerAttaque();
};