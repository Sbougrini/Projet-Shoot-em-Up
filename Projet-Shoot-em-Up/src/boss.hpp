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

enum AttaqueBoss2
{
    Champ,
    Grappes,
    Note
};

class Boss
{
public:
    void activer(TypeBoss type);
    void mettreAJour(float duree);
    bool toucher();
    bool peutTirer() const;
    void tirer();
    bool annonceAnneauRage() const;
    bool peutTirerAnneauRage() const;
    void tirerAnneauRage();
    bool peutTirerChamp() const;
    void tirerChamp();
    bool peutTirerGrappe() const;
    void tirerGrappe();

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
    AttaqueBoss2 getAttaqueEnCours() const;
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
    AttaqueBoss2 attaqueEnCours = AttaqueBoss2::Champ;
    float minuteur = 0.0f;
    float angleTrou = 0.0f;
    bool actif = false;
    bool anneauRageTire = false;
    Vecteur2 destinationRage = {};
    float minuteurChamp = 0.0f;
    int grappesTirees = 0;
    float minuteurGrappe = 0.0f;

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
    static constexpr float DUREE_CHAMP = 4.0f;
    static constexpr float DUREE_DESSIN_NOTE = 2.0f;
    static constexpr float INTERVALLE_CHAMP = 0.15f;
    static constexpr int NOMBRE_GRAPPES = 4;
    static constexpr float INTERVALLE_GRAPPES = 0.5;


    void commencerAttaque();
};