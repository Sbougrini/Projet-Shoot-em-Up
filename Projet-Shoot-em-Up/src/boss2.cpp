#include "boss2.hpp"
#include "outils.hpp"
#include <algorithm>
#include <cmath>

Boss2::Boss2(bool estActif) : Boss(TypeBoss::Boss2, estActif)
{
}

void Boss2::avancerMinuteurs(float duree)
{
    minuteurChamp = std::max(0.0f, minuteurChamp - duree);
    minuteurGrappe = std::max(0.0f, minuteurGrappe - duree);
    minuteurCascade = std::max(0.0f, minuteurCascade - duree);
    minuteurFusee = std::max(0.0f, minuteurFusee - duree);
}

bool Boss2::enSalve(PhaseBoss phaseVoulue) const
{
    return phase == phaseVoulue && etatAttaque == EtatAttaque::Salve;
}

// Fin de la salve selon l'attaque en cours
void Boss2::mettreAJourSalve(float duree)
{
    if (phase == PhaseBoss::Phase2 && minuteur >= DUREE_CASCADE)
    {
        finirSalve();
    }
    if (phase != PhaseBoss::Phase1)
    {
        return;
    }
    if ((attaque == Attaque::Champ && minuteur >= DUREE_CHAMP) ||
        (attaque == Attaque::Grappes && grappesTirees >= NOMBRE_GRAPPES))
    {
        finirSalve();
    }
    if (attaque == Attaque::Note)
    {
        minuteurNote += duree;
        mettreAJourNote();
    }
}

// Grande note : 27 points posés, puis recul, puis lancement ; 4 notes de suite
void Boss2::mettreAJourNote()
{
    if (etapeNote == EtapeNote::Dessin && pointsPoses >= NOMBRE_POINTS_NOTE)
    {
        etapeNote = EtapeNote::Recul;
        minuteurNote = 0.0f;
        reculDemande = true;
        return;
    }
    if (etapeNote != EtapeNote::Recul || minuteurNote < DUREE_RECUL_NOTE)
    {
        return;
    }
    // On lance CETTE note (son groupe est retenu avant de passer à la suivante)
    groupeALancer = numeroGroupe;
    lancementDemande = true;
    ++notesLancees;
    if (notesLancees < NOMBRE_NOTES)
    {
        etapeNote = EtapeNote::Dessin;
        pointsPoses = 0;
        minuteurNote = 0.0f;
        ++numeroGroupe;
        return;
    }
    finirSalve();
}

// Phase 1 : Champ, puis Grappes, puis Note, puis on recommence
void Boss2::attaqueSuivante()
{
    if (phase == PhaseBoss::Phase1)
    {
        attaque = static_cast<Attaque>((static_cast<int>(attaque) + 1) % 3);
    }
}

void Boss2::reinitialiserAttaque()
{
    grappesTirees = 0;
    minuteurGrappe = 0.0f;
    minuteurCascade = 0.0f;
    minuteurFusee = 0.0f;
    etapeNote = EtapeNote::Dessin;
    notesLancees = 0;
    pointsPoses = 0;
    minuteurNote = 0.0f;
    ++numeroGroupe; // un nouveau groupe pour la première note
    reculDemande = false;
    lancementDemande = false;
}

void Boss2::tirer(Tireur &tireur)
{
    tirerChamp(tireur);
    tirerCascade(tireur);
    lancerFusee(tireur);
    tirerGrappe(tireur);
    dessinerNote(tireur);
    faireReculerNote(tireur);
    lancerNote(tireur);
}

// Champ : des balles au hasard vers le bas
void Boss2::tirerChamp(Tireur &tireur)
{
    if (!enSalve(PhaseBoss::Phase1) || attaque != Attaque::Champ || minuteurChamp > 0)
    {
        return;
    }
    const float angle = auHasard(30.0f * DEGRE, 150.0f * DEGRE);
    const float vitesse = auHasard(120.0f, 220.0f);
    tireur.creerProjectile(position, {std::cos(angle) * vitesse, std::sin(angle) * vitesse},
                           RAYON_TIR_ENNEMI, Camp::Ennemi, CouleurNote::Bleu);
    minuteurChamp = INTERVALLE_CHAMP;
}

// Cascade : deux jets symétriques vers le haut qui se balancent et retombent
void Boss2::tirerCascade(Tireur &tireur)
{
    if (!enSalve(PhaseBoss::Phase2) || minuteurCascade > 0)
    {
        return;
    }
    const float balancier = AMPLITUDE_BALAYAGE * std::sin(VITESSE_BALAYAGE * minuteur);
    for (const float angle : {-PI / 2 + balancier, -PI / 2 - balancier})
    {
        tireur.creerProjectile(
            position, {std::cos(angle) * VITESSE_CASCADE, std::sin(angle) * VITESSE_CASCADE},
            RAYON_TIR_ENNEMI, Camp::Ennemi, CouleurNote::Rose, 0.0f, 0,
            {0.0f, GRAVITE_CASCADE});
    }
    minuteurCascade = INTERVALLE_CASCADE;
}

// Rage : une fusée qui monte, ralentit et explose
void Boss2::lancerFusee(Tireur &tireur)
{
    if (!enSalve(PhaseBoss::Phase2) || !pvSousLeQuart() || minuteurFusee > 0)
    {
        return;
    }
    const float angle = -PI / 2 + auHasard(-35.0f * DEGRE, 35.0f * DEGRE);
    tireur.creerProjectile(
        position, {std::cos(angle) * VITESSE_FUSEE, std::sin(angle) * VITESSE_FUSEE},
        RAYON_TIR_ENNEMI, Camp::Ennemi, CouleurNote::Orange, 0.0f, 0, {0.0f, GRAVITE_CASCADE},
        DELAI_EXPLOSION);
    minuteurFusee = INTERVALLE_FUSEE;
}

// Grappe : un arc de balles qui part après un court délai
void Boss2::tirerGrappe(Tireur &tireur)
{
    if (!enSalve(PhaseBoss::Phase1) || attaque != Attaque::Grappes || minuteurGrappe > 0 ||
        grappesTirees >= NOMBRE_GRAPPES)
    {
        return;
    }
    const float direction = auHasard(45.0f * DEGRE, 135.0f * DEGRE);
    const float milieu = static_cast<float>(NOMBRE_BALLES_GRAPPE - 1) / 2.0f;
    for (int i = 0; i < NOMBRE_BALLES_GRAPPE; ++i)
    {
        const float angle = direction + (static_cast<float>(i) - milieu) * ECART_GRAPPE;
        const Vecteur2 depart{position.x + std::cos(angle) * DISTANCE_APPARITION_GRAPPE,
                              position.y + std::sin(angle) * DISTANCE_APPARITION_GRAPPE};
        tireur.creerProjectile(depart,
                               {std::cos(angle) * VITESSE_GRAPPE, std::sin(angle) * VITESSE_GRAPPE},
                               RAYON_TIR_ENNEMI, Camp::Ennemi, CouleurNote::Bleu, DELAI_GRAPPE);
    }
    minuteurGrappe = INTERVALLE_GRAPPES;
    ++grappesTirees;
}

// Note : les points apparaissent un par un sous le boss
void Boss2::dessinerNote(Tireur &tireur)
{
    while (enSalve(PhaseBoss::Phase1) && attaque == Attaque::Note &&
           etapeNote == EtapeNote::Dessin && pointsPoses < NOMBRE_POINTS_NOTE &&
           minuteurNote >= pointsPoses * INTERVALLE_POINT_NOTE)
    {
        const Vecteur2 point = FORME_NOTE[pointsPoses];
        tireur.creerProjectile({position.x + point.x, position.y + DISTANCE_NOTE + point.y},
                               {0.0f, 0.0f}, RAYON_TIR_ENNEMI, Camp::Ennemi,
                               CouleurNote::Orange, 0.0f, numeroGroupe);
        ++pointsPoses;
    }
}

// La note recule à l'opposé du joueur (ce qui annonce sa direction)
void Boss2::faireReculerNote(Tireur &tireur)
{
    if (!reculDemande)
    {
        return;
    }
    const Vecteur2 joueur = tireur.getPositionJoueur();
    const float dx = joueur.x - position.x;
    const float dy = joueur.y - (position.y + DISTANCE_NOTE);
    const float longueur = std::sqrt(dx * dx + dy * dy);
    directionNote = longueur > 0.0f ? Vecteur2{dx / longueur, dy / longueur}
                                    : Vecteur2{0.0f, 1.0f};
    tireur.changerVitesseGroupe(numeroGroupe, {-directionNote.x * VITESSE_RECUL_NOTE,
                                               -directionNote.y * VITESSE_RECUL_NOTE});
    reculDemande = false;
}

// Puis elle fonce vers le joueur
void Boss2::lancerNote(Tireur &tireur)
{
    if (!lancementDemande)
    {
        return;
    }
    tireur.changerVitesseGroupe(groupeALancer, {directionNote.x * VITESSE_LANCEMENT_NOTE,
                                                directionNote.y * VITESSE_LANCEMENT_NOTE});
    lancementDemande = false;
}
