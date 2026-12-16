#include "monde.hpp"
#include "constantes.hpp"
#include <array>
#include <cassert>
#include <cmath>

namespace
{

bool cerclesSeTouchent(Vecteur2 centreA, float rayonA, Vecteur2 centreB, float rayonB)
{
    const float dx = centreB.x - centreA.x;
    const float dy = centreB.y - centreA.y;
    const float sommeRayons = rayonA + rayonB;
    return dx * dx + dy * dy < sommeRayons * sommeRayons;
}

bool toucheGrille(Vecteur2 position, float rayon, Vecteur2 decalage)
{
    for (float x = AIRE_X + decalage.x; x < AIRE_X + AIRE_LARGEUR; x += ESPACEMENT_GRILLE)
    {

        if (x < AIRE_X + MARGE_GRILLE || x > AIRE_X + AIRE_LARGEUR - MARGE_GRILLE)
        {
            continue;
        }

        if (std::fabs(position.x - x) < rayon + EPAISSEUR_GRILLE / 2)
        {
            return true;
        }
    }

    for (float y = AIRE_Y + decalage.y; y < AIRE_Y + AIRE_HAUTEUR; y += ESPACEMENT_GRILLE)
    {

        if (y < AIRE_Y + MARGE_GRILLE || y > AIRE_Y + AIRE_HAUTEUR - MARGE_GRILLE)
        {
            continue;
        }

        if (std::fabs(position.y - y) < rayon + EPAISSEUR_GRILLE / 2)
        {
            return true;
        }
    }

    return false;
}

float auHasard(float min, float max)
{
    const float t = static_cast<float>(std::rand()) / RAND_MAX;
    return min + (max - min) * t;
}

struct PointEntree
{
    Vecteur2 position;
    Vecteur2 direction;
};

constexpr float HAUTEUR_ENTREE_HAUTE = 60.0f;
constexpr float HAUTEUR_ENTREE_BASSE = 160.0f;

constexpr float X_GAUCHE = AIRE_X - DECALAGE_ENTREES;
constexpr float X_DROITE = AIRE_X + AIRE_LARGEUR + DECALAGE_ENTREES;
constexpr float Y_HAUT = AIRE_Y - DECALAGE_ENTREES;

constexpr std::array<Vecteur2, NOMBRE_POINTS_NOTE> FORME_NOTE = {
    {{-24, 48}, {-24, 36}, {-12, 24}, {0, 24},   {12, 36},  {12, 48},  {0, 60},
     {-12, 60}, {-12, 48}, {0, 36},   {0, 48},   {-12, 36}, {12, 24},  {12, 12},
     {12, 0},   {12, -12}, {12, -24}, {12, -36}, {12, -48}, {12, -60}, {12, -72},
     {24, -60}, {36, -48}, {36, -36}, {48, -24}, {48, -12}, {36, 0}}};

// Les 8 entrées (« vagues » 0 à 7 du CDC), de gauche à droite en passant par le haut
constexpr std::array<PointEntree, NOMBRE_ENTREES> POINTS_ENTREE = {{
    {{X_GAUCHE, AIRE_Y + HAUTEUR_ENTREE_BASSE}, {1.0f, 0.3f}},
    {{X_GAUCHE, AIRE_Y + HAUTEUR_ENTREE_HAUTE}, {1.0f, 0.5f}},
    {{AIRE_X + AIRE_LARGEUR * 1.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{AIRE_X + AIRE_LARGEUR * 3.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{AIRE_X + AIRE_LARGEUR * 5.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{AIRE_X + AIRE_LARGEUR * 7.0f / 8.0f, Y_HAUT}, {0.0f, 1.0f}},
    {{X_DROITE, AIRE_Y + HAUTEUR_ENTREE_HAUTE}, {-1.0f, 0.5f}},
    {{X_DROITE, AIRE_Y + HAUTEUR_ENTREE_BASSE}, {-1.0f, 0.3f}},
}};

} // namespace

Monde::Monde()
{
    projectiles.resize(TAILLE_POOL_PROJECTILES);
    for (int i = TAILLE_POOL_PROJECTILES - 1; i >= 0; --i)
    {
        indicesLibres.push_back(i);
    }
}

void Monde::mettreAJour(float duree, const Entrees &entrees)
{
    evenements = {};
    const int viesAvant = joueur.getVies();
    joueur.mettreAJour(duree, entrees.dx, entrees.dy, entrees.focus);
    if (entrees.tirActif && joueur.peutTirer())
    {
        const Vecteur2 positionJoueur = joueur.getPosition();
        const Vecteur2 vitesseTir{0.0f, -VITESSE_TIR_JOUEUR};
        creerProjectile({positionJoueur.x - ECART_TIRS_JOUEUR, positionJoueur.y},
                        vitesseTir, RAYON_TIR_JOUEUR, Camp::Joueur);
        creerProjectile({positionJoueur.x + ECART_TIRS_JOUEUR, positionJoueur.y},
                        vitesseTir, RAYON_TIR_JOUEUR, Camp::Joueur);
        joueur.tirer();
        evenements.tirJoueur = true;
    }

    std::vector<Vecteur2> explosions;

    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        Projectile &projectile = projectiles[i];
        if (!projectile.actif)
        {
            continue;
        }
        projectile.avancer(duree);
        if (projectile.explose)
        {
            explosions.push_back(projectile.position);
            libererProjectile(i);
            continue;
        }
        if (projectile.estSorti())
        {
            libererProjectile(i);
        }
    }

    for (const Vecteur2 &centre : explosions)
    {
        const float ecart = 2 * PI / NOMBRE_ECLATS;
        const float decalage = auHasard(0.0f, ecart);
        for (int i = 0; i < NOMBRE_ECLATS; ++i)
        {
            const float angle = decalage + static_cast<float>(i) * ecart;
            const Vecteur2 vitesseEclat{std::cos(angle) * VITESSE_ECLATS,
                                        std::sin(angle) * VITESSE_ECLATS};
            creerProjectile(centre, vitesseEclat, RAYON_TIR_ENNEMI, Camp::Ennemi,
                            CouleurNote::Bleu, 0.0f, 0, Vecteur2{0.0f, GRAVITE_ECLATS});
        }
    }

    for (Ennemi &ennemi : ennemis)
    {
        ennemi.mettreAJour(duree);
    }

    boss.mettreAJour(duree);

    if (boss.peutTirer())
    {
        if (boss.getType() == TypeBoss::Boss1)
        {
            tirerAnneauTroue(boss.getPosition(), NOMBRE_BALLES_BOSS_1,
                             VITESSE_BALLES_BOSS_1, boss.getAngleTrou(),
                             LARGEUR_TROU_BOSS_1, CouleurNote::Turquoise);
        }
        // NETTOYAGE
        else
        {
            tirerEventail(boss.getPosition(), boss.getAngleTrou(), NOMBRE_BALLES_GRAPPE,
                          ECART_GRAPPE, VITESSE_GRAPPE, CouleurNote::Orange);
        }
        boss.tirer();
    }

    if (boss.peutTirerAnneauRage())
    {
        tirerAnneauTroue(boss.getPosition(), NOMBRE_BALLES_BOSS_2, VITESSE_BALLES_BOSS_2,
                         boss.getAngleTrou(), LARGEUR_TROU_BOSS_2,
                         CouleurNote::Turquoise);
        boss.tirerAnneauRage();
    }

    if (boss.peutTirerChamp())
    {
        const float angle = auHasard(30.0f * DEGRE, 150.0f * DEGRE);
        const float vitesse = auHasard(120.0f, 220.0f);
        const Vecteur2 vitesseBalle{std::cos(angle) * vitesse, std::sin(angle) * vitesse};
        creerProjectile(boss.getPosition(), vitesseBalle, RAYON_TIR_ENNEMI, Camp::Ennemi,
                        CouleurNote::Bleu);
        boss.tirerChamp();
    }

    if (boss.peutTirerCascade())
    {
        const float balancier =
            AMPLITUDE_BALAYAGE * std::sin(VITESSE_BALAYAGE * boss.getMinuteur());
        const float angles[2] = {-PI / 2 + balancier, -PI / 2 - balancier};
        for (const float angle : angles)
        {
            const Vecteur2 vitesseBalle{std::cos(angle) * VITESSE_CASCADE,
                                        std::sin(angle) * VITESSE_CASCADE};
            creerProjectile(boss.getPosition(), vitesseBalle, RAYON_TIR_ENNEMI,
                            Camp::Ennemi, CouleurNote::Rose, 0.0f, 0,
                            Vecteur2{0.0f, GRAVITE_CASCADE});
        }
        boss.tirerCascade();
    }

    if (boss.peutLancerFusee())
    {
        const float angle = -PI / 2 + auHasard(-35.0f * DEGRE, 35.0f * DEGRE);
        const Vecteur2 vitesseFusee{std::cos(angle) * VITESSE_FUSEE,
                                    std::sin(angle) * VITESSE_FUSEE};
        creerProjectile(boss.getPosition(), vitesseFusee, RAYON_TIR_ENNEMI, Camp::Ennemi,
                        CouleurNote::Orange, 0.0f, 0, Vecteur2{0.0f, GRAVITE_CASCADE},
                        DELAI_EXPLOSION);
        boss.lancerFusee();
    }

    if (boss.peutTirerGrappe())
    {
        const Vecteur2 origine = boss.getPosition();
        const float direction = auHasard(45.0f * DEGRE, 135.0f * DEGRE);
        for (int i = 0; i < NOMBRE_BALLES_GRAPPE; ++i)
        {
            const float milieu = static_cast<float>(NOMBRE_BALLES_GRAPPE - 1) / 2.0f;
            const float angle =
                direction + (static_cast<float>(i) - milieu) * ECART_GRAPPE;
            const Vecteur2 position{
                origine.x + std::cos(angle) * DISTANCE_APPARITION_GRAPPE,
                origine.y + std::sin(angle) * DISTANCE_APPARITION_GRAPPE};
            const Vecteur2 vitesse{std::cos(angle) * VITESSE_GRAPPE,
                                   std::sin(angle) * VITESSE_GRAPPE};

            creerProjectile(position, vitesse, RAYON_TIR_ENNEMI, Camp::Ennemi,
                            CouleurNote::Bleu, DELAI_GRAPPE);
        }
        boss.tirerGrappe();
    }
    while (boss.peutPoserPointNote())
    {
        const Vecteur2 point = FORME_NOTE[boss.getPointsPoses()];
        const Vecteur2 position{boss.getPosition().x + point.x,
                                boss.getPosition().y + DISTANCE_NOTE + point.y};

        creerProjectile(position, {0.0f, 0.0f}, RAYON_TIR_ENNEMI, Camp::Ennemi,
                        CouleurNote::Orange, 0.0f, boss.getNumeroGroupe());
        boss.poserPointNote();
    }

    if (boss.reculEstDemande())
    {
        const Vecteur2 centreNote{boss.getPosition().x,
                                  boss.getPosition().y + DISTANCE_NOTE};
        const Vecteur2 positionJoueur = joueur.getPosition();
        const float dx = positionJoueur.x - centreNote.x;
        const float dy = positionJoueur.y - centreNote.y;
        const float longueur = std::sqrt(dx * dx + dy * dy);

        if (longueur > 0.0f)
        {
            directionNote = {dx / longueur, dy / longueur};
        }
        else
        {
            directionNote = {0.0f, 1.0f};
        }

        changerVitesseGroupe(boss.getNumeroGroupe(),
                             {-directionNote.x * VITESSE_RECUL_NOTE,
                              -directionNote.y * VITESSE_RECUL_NOTE});
        boss.reculFait();
    }

    if (boss.lancementEstDemande())
    {
        changerVitesseGroupe(boss.getGroupeALancer(),
                             {directionNote.x * VITESSE_LANCEMENT_NOTE,
                              directionNote.y * VITESSE_LANCEMENT_NOTE});
        boss.lancementFait();
    }

    if (boss.getPhase() == PhaseBoss::Transition)
    {
        viderProjectiles();
    }

    // Collisions : chaque tir du joueur contre chaque ennemi
    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        const Projectile &projectile = projectiles[i];
        if (!projectile.actif || projectile.camp != Camp::Joueur)
        {
            continue; // emplacement libre, ou tir ennemi
        }
        for (Ennemi &ennemi : ennemis)
        {
            if (!ennemi.estActif() ||
                !cerclesSeTouchent(projectile.position, projectile.rayon,
                                   ennemi.getPosition(), ennemi.getRayon()))
            {
                continue;
            }

            libererProjectile(i); // la balle disparaît au contact
            evenements.ennemiTouche = true;
            if (ennemi.toucher()) // vrai seulement pour le coup qui le détruit
            {
                score += ennemi.getPoints();
                evenements.ennemiDetruit = true;
            }

            break; // un projectile touche au plus une cible (CDC)
        }

        if (!projectile.actif)
        {
            continue;
        }

        if (!boss.estActif() || !cerclesSeTouchent(projectile.position, projectile.rayon,
                                                   boss.getPosition(), boss.getRayon()))
        {
            continue;
        }
        libererProjectile(i);
        evenements.ennemiTouche = true;
        if (boss.toucher())
        {
            score += POINTS_BOSS;
            evenements.ennemiDetruit = true;
        }
    }

    const Vecteur2 positionJoueur = joueur.getPosition();

    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        const Projectile &projectile = projectiles[i];
        if (!joueur.estInvulnerable())
        {

            if (!projectile.actif || projectile.camp != Camp::Ennemi)
            {
                continue;
            }
            if (cerclesSeTouchent(projectile.position, projectile.rayon, positionJoueur,
                                  RAYON_HITBOX_JOUEUR))
            {
                joueur.recevoirCoup();
                libererProjectile(i);
            }
        }
    }

    for (const Ennemi &ennemi : ennemis)
    {
        if (!ennemi.estActif())
        {
            continue;
        }
        if (cerclesSeTouchent(ennemi.getPosition(), ennemi.getRayon(), positionJoueur,
                              RAYON_HITBOX_JOUEUR))
        {
            joueur.recevoirCoup();
        }
    }

    if (boss.estActif() && cerclesSeTouchent(boss.getPosition(), boss.getRayon(),
                                             positionJoueur, RAYON_HITBOX_JOUEUR))
    {
        joueur.recevoirCoup();
    }

    if (boss.getType() == TypeBoss::Boss1 && boss.getPhase() == PhaseBoss::Phase2 &&
        boss.getEtatAttaque() == EtatAttaque::Salve &&
        toucheGrille(positionJoueur, RAYON_HITBOX_JOUEUR, boss.getDecalageGrille()))
    {
        joueur.recevoirCoup();
    }

    for (int i = static_cast<int>(ennemis.size()) - 1; i >= 0; --i)
    {
        if (!ennemis[i].estActif())
        {
            ennemis.erase(ennemis.begin() + i);
        }
    }

    for (Ennemi &ennemi : ennemis)
    {
        if (ennemi.peutTirer())
        {
            lancerMotif(ennemi);
            ennemi.tirer();
        }
    }

    if (joueur.getVies() < viesAvant)
    {
        evenements.viePerdue = true;
    }
}

void Monde::faireApparaitre(TypeEnnemi type, int entree)
{
    assert(entree >= 0 && entree < NOMBRE_ENTREES);
    const Vecteur2 depart = POINTS_ENTREE[entree].position;
    ennemis.push_back(Ennemi(type, depart, POINTS_ENTREE[entree].direction));
}

void Monde::faireApparaitreBoss(TypeBoss typeBoss)
{
    boss.activer(typeBoss);
}

void Monde::viderProjectiles()
{
    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        if (projectiles[i].actif)
        {
            libererProjectile(i);
        }
    }
}

void Monde::preparerNiveauSuivant()
{
    viderProjectiles();
    ennemis.clear();
}

bool Monde::plusAucunEnnemi() const
{
    return ennemis.empty();
}

bool Monde::estPerdu() const
{
    return joueur.getVies() <= 0;
}

bool Monde::estGagne() const
{
    return boss.estDetruit();
}

void Monde::tirerEventail(Vecteur2 origine, float angleCentral, int nombreBalles,
                          float ecart, float vitesse, CouleurNote couleur)
{
    for (int i = 0; i < nombreBalles; ++i)
    {
        const float angle =
            angleCentral +
            (static_cast<float>(i) - static_cast<float>(nombreBalles - 1) / 2.0f) * ecart;
        const Vecteur2 vitesseBalle{std::cos(angle) * vitesse, std::sin(angle) * vitesse};
        creerProjectile(origine, vitesseBalle, RAYON_TIR_ENNEMI, Camp::Ennemi, couleur);
    }
}

void Monde::tirerAnneau(Vecteur2 origine, float angleDepart, int nombreBalles,
                        float vitesse, CouleurNote couleur)
{
    const float ecart = 2 * PI / nombreBalles;
    tirerEventail(origine, angleDepart, nombreBalles, ecart, vitesse, couleur);
}

void Monde::tirerAnneauTroue(Vecteur2 origine, int nombreBalles, float vitesse,
                             float angleTrou, float largeurTrou, CouleurNote couleur)
{
    const float ecart = 2 * PI / nombreBalles;
    for (int i = 0; i < nombreBalles; ++i)
    {
        const float angle = static_cast<float>(i) * ecart;
        if (std::fabs(angle - angleTrou) < largeurTrou / 2)
        {
            continue;
        }
        const Vecteur2 vitesseBalle{std::cos(angle) * vitesse, std::sin(angle) * vitesse};
        creerProjectile(origine, vitesseBalle, RAYON_TIR_ENNEMI, Camp::Ennemi, couleur);
    }
}

void Monde::lancerMotif(const Ennemi &ennemi)
{
    const Vecteur2 positionEnnemi = ennemi.getPosition();
    switch (ennemi.getType())
    {
    case TypeEnnemi::Droit:
        tirerEventail(positionEnnemi, PI / 2, 3, 8.0f * DEGRE, VITESSE_TIR_ENNEMI_DEFAUT,
                      CouleurNote::Turquoise);
        break;
    case TypeEnnemi::Oscillant:
        tirerAnneau(positionEnnemi, 0, 12, VITESSE_TIR_ENNEMI_DEFAUT,
                    CouleurNote::Orange);
        break;
    case TypeEnnemi::Viseur: {
        const Vecteur2 positionJoueur = joueur.getPosition();
        const float dx = positionJoueur.x - positionEnnemi.x;
        const float dy = positionJoueur.y - positionEnnemi.y;
        const float angle = std::atan2(dy, dx);
        tirerEventail(positionEnnemi, angle, 5, 12.0f * DEGRE, VITESSE_TIR_ENNEMI_DEFAUT,
                      CouleurNote::Bleu);
    }
    break;
    }
}

const Boss &Monde::getBoss() const
{
    return boss;
}

const Joueur &Monde::getJoueur() const
{
    return joueur;
}

const std::vector<Ennemi> &Monde::getEnnemis() const
{
    return ennemis;
}

const std::vector<Projectile> &Monde::getProjectiles() const
{
    return projectiles;
}

int Monde::getScore() const
{
    return score;
}

int Monde::nombreDeProjectilesActifs() const
{
    return TAILLE_POOL_PROJECTILES - indicesLibres.size();
}

const EvenementsMonde &Monde::getEvenements() const
{
    return evenements;
}

void Monde::creerProjectile(Vecteur2 position, Vecteur2 vitesse, float rayon, Camp camp,
                            CouleurNote couleur, float delai, int groupe,
                            Vecteur2 acceleration, float minuteurExplosion)
{
    if (indicesLibres.empty())
    {
        return;
    }
    int indice = indicesLibres.back();
    indicesLibres.pop_back();

    const Vecteur2 vitesseDeDepart = (delai > 0.0f) ? Vecteur2{0.0f, 0.0f} : vitesse;

    projectiles[indice] = {
        position,         vitesseDeDepart, rayon,   camp,   true,
        couleur,          delai,           vitesse, groupe, acceleration,
        minuteurExplosion};
}

void Monde::libererProjectile(int indice)
{
    projectiles[indice].actif = false;
    indicesLibres.push_back(indice);
}

void Monde::changerVitesseGroupe(int groupe, Vecteur2 vitesse)
{
    if (groupe == 0)
    {
        return;
    }
    for (Projectile &projectile : projectiles)
    {
        if (projectile.actif && projectile.groupe == groupe)
        {
            projectile.vitesse = vitesse;
        }
    }
}
