#pragma once
#include "boss.hpp"

// Boss 2 : champ / grappes / grande note (phase 1), cascade (phase 2), fusées (rage)
class Boss2 : public Boss
{
public:
    explicit Boss2(bool estActif);

protected:
    void avancerMinuteurs(float duree) override;
    void mettreAJourSalve(float duree) override;
    void attaqueSuivante() override;
    void reinitialiserAttaque() override;
    void tirer(Tireur &tireur) override;

private:
    enum class Attaque
    {
        Champ,
        Grappes,
        Note
    };
    enum class EtapeNote
    {
        Dessin,
        Recul
    };

    void mettreAJourNote();
    bool enSalve(PhaseBoss phaseVoulue) const;
    void tirerChamp(Tireur &tireur);
    void tirerCascade(Tireur &tireur);
    void lancerFusee(Tireur &tireur);
    void tirerGrappe(Tireur &tireur);
    void dessinerNote(Tireur &tireur);
    void faireReculerNote(Tireur &tireur);
    void lancerNote(Tireur &tireur);

    Attaque attaque = Attaque::Champ;
    float minuteurChamp = 0.0f;
    float minuteurGrappe = 0.0f;
    float minuteurCascade = 0.0f;
    float minuteurFusee = 0.0f;
    int grappesTirees = 0;

    // Grande note : dessin point par point, recul, lancement vers le joueur
    EtapeNote etapeNote = EtapeNote::Dessin;
    float minuteurNote = 0.0f;
    int pointsPoses = 0;
    int notesLancees = 0;
    int numeroGroupe = 0;
    int groupeALancer = 0;
    bool reculDemande = false;
    bool lancementDemande = false;
    Vecteur2 directionNote = {0.0f, 1.0f};
};
