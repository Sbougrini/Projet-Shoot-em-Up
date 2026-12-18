#include "monde.hpp"
#include "outils.hpp"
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


// Le joueur touche le boss, ou une grille de lasers active (boss 1, phase 2)
bool touchePar(const Boss &boss, Vecteur2 positionJoueur)
{
    if (boss.estActif() && cerclesSeTouchent(boss.getPosition(), boss.getRayon(),
                                             positionJoueur, RAYON_HITBOX_JOUEUR))
    {
        return true;
    }
    return boss.getType() == TypeBoss::Boss1 && boss.getPhase() == PhaseBoss::Phase2 &&
           boss.getEtatAttaque() == EtatAttaque::Salve &&
           toucheGrille(positionJoueur, RAYON_HITBOX_JOUEUR, boss.getDecalageGrille());
}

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

    mettreAJourJoueur(duree, entrees);
    faireExploser(avancerProjectiles(duree));
    mettreAJourEnnemisEtBoss(duree);
    collisionsTirsJoueur();
    collisionsJoueur();
    retirerEnnemisInactifs();
    faireTirerEnnemis();

    evenements.viePerdue = joueur.getVies() < viesAvant;
}

// Déplacement et tir en double du joueur
void Monde::mettreAJourJoueur(float duree, const Entrees &entrees)
{
    joueur.mettreAJour(duree, entrees.dx, entrees.dy, entrees.focus);
    if (!entrees.tirActif || !joueur.peutTirer())
    {
        return;
    }
    const Vecteur2 position = joueur.getPosition();
    const Vecteur2 vitesseTir{0.0f, -VITESSE_TIR_JOUEUR};
    creerProjectile({position.x - ECART_TIRS_JOUEUR, position.y}, vitesseTir,
                    RAYON_TIR_JOUEUR, Camp::Joueur);
    creerProjectile({position.x + ECART_TIRS_JOUEUR, position.y}, vitesseTir,
                    RAYON_TIR_JOUEUR, Camp::Joueur);
    joueur.tirer();
    evenements.tirJoueur = true;
}

// Fait avancer les balles, retire celles qui sortent ; renvoie les fusées qui explosent
std::vector<Vecteur2> Monde::avancerProjectiles(float duree)
{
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
        }
        if (projectile.explose || projectile.estSorti())
        {
            libererProjectile(i);
        }
    }
    return explosions;
}

// Chaque fusée devient un anneau d'éclats qui retombent (créés APRÈS la boucle)
void Monde::faireExploser(const std::vector<Vecteur2> &explosions)
{
    const float ecart = 2 * PI / NOMBRE_ECLATS;
    for (const Vecteur2 &centre : explosions)
    {
        const float decalage = auHasard(0.0f, ecart);
        for (int i = 0; i < NOMBRE_ECLATS; ++i)
        {
            const float angle = decalage + static_cast<float>(i) * ecart;
            creerProjectile(centre,
                            {std::cos(angle) * VITESSE_ECLATS, std::sin(angle) * VITESSE_ECLATS},
                            RAYON_TIR_ENNEMI, Camp::Ennemi, CouleurNote::Bleu, 0.0f, 0,
                            {0.0f, GRAVITE_ECLATS});
        }
    }
}

void Monde::mettreAJourEnnemisEtBoss(float duree)
{
    for (const std::unique_ptr<Ennemi> &ennemi : ennemis)
    {
        ennemi->mettreAJour(duree);
    }
    boss->mettreAJour(duree, *this);
    if (boss->getPhase() == PhaseBoss::Transition)
    {
        viderProjectiles();
    }
}

// Chaque tir du joueur contre les ennemis, puis contre le boss
void Monde::collisionsTirsJoueur()
{
    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        const Projectile &projectile = projectiles[i];
        if (!projectile.actif || projectile.camp != Camp::Joueur)
        {
            continue;
        }
        if (!toucherUnEnnemi(i))
        {
            toucherBoss(i);
        }
    }
}

// Un projectile touche au plus une cible (CDC) ; les points ne comptent qu'au coup fatal
bool Monde::toucherUnEnnemi(int indice)
{
    const Projectile &projectile = projectiles[indice];
    for (const std::unique_ptr<Ennemi> &ennemi : ennemis)
    {
        if (!ennemi->estActif() || !cerclesSeTouchent(projectile.position, projectile.rayon,
                                                      ennemi->getPosition(), ennemi->getRayon()))
        {
            continue;
        }
        libererProjectile(indice);
        evenements.ennemiTouche = true;
        if (ennemi->toucher())
        {
            score += ennemi->getPoints();
            evenements.ennemiDetruit = true;
        }
        return true;
    }
    return false;
}

void Monde::toucherBoss(int indice)
{
    const Projectile &projectile = projectiles[indice];
    if (!boss->estActif() || !cerclesSeTouchent(projectile.position, projectile.rayon,
                                                boss->getPosition(), boss->getRayon()))
    {
        return;
    }
    libererProjectile(indice);
    evenements.ennemiTouche = true;
    const bool etaitEnPhase1 = boss->getPhase() == PhaseBoss::Phase1;
    if (boss->toucher())
    {
        score += POINTS_BOSS;
        evenements.ennemiDetruit = true;
        evenements.mortBoss = boss->getType() == TypeBoss::Boss2;
        evenements.mortBoss1 = boss->getType() == TypeBoss::Boss1;
    }

    // Passage sous 50 % : rire du boss 2, son de transition du boss 1
    if (etaitEnPhase1 && boss->getPhase() == PhaseBoss::Transition)
    {
        if (boss->getType() == TypeBoss::Boss2)
        {
            evenements.rireBoss = true;
        }
        else
        {
            evenements.transitionBoss1 = true;
        }
    }
}

// Le joueur contre les balles ennemies, les ennemis, le boss et la grille de lasers
void Monde::collisionsJoueur()
{
    const Vecteur2 positionJoueur = joueur.getPosition();
    for (int i = 0; i < TAILLE_POOL_PROJECTILES; ++i)
    {
        const Projectile &projectile = projectiles[i];
        if (!joueur.estInvulnerable() && projectile.actif && projectile.camp == Camp::Ennemi &&
            cerclesSeTouchent(projectile.position, projectile.rayon, positionJoueur,
                              RAYON_HITBOX_JOUEUR))
        {
            joueur.recevoirCoup();
            libererProjectile(i);
        }
    }
    for (const std::unique_ptr<Ennemi> &ennemi : ennemis)
    {
        if (ennemi->estActif() && cerclesSeTouchent(ennemi->getPosition(), ennemi->getRayon(),
                                                    positionJoueur, RAYON_HITBOX_JOUEUR))
        {
            joueur.recevoirCoup();
        }
    }
    if (touchePar(*boss, positionJoueur))
    {
        joueur.recevoirCoup();
    }
}

void Monde::retirerEnnemisInactifs()
{
    for (int i = static_cast<int>(ennemis.size()) - 1; i >= 0; --i)
    {
        if (!ennemis[i]->estActif())
        {
            ennemis.erase(ennemis.begin() + i);
        }
    }
}

void Monde::faireTirerEnnemis()
{
    for (const std::unique_ptr<Ennemi> &ennemi : ennemis)
    {
        if (ennemi->peutTirer())
        {
            lancerMotif(*ennemi);
            ennemi->tirer();
        }
    }
}

void Monde::faireApparaitre(TypeEnnemi type, int entree)
{
    assert(entree >= 0 && entree < NOMBRE_ENTREES);
    const Vecteur2 depart = POINTS_ENTREE[entree].position;
    ennemis.push_back(creerEnnemi(type, depart, POINTS_ENTREE[entree].direction));
}

void Monde::faireApparaitreBoss(TypeBoss typeBoss)
{
    boss = creerBoss(typeBoss);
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
    joueur.replacer();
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
    return boss->estDetruit();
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

// Chaque ennemi décrit son tir, Monde crée les balles
void Monde::lancerMotif(const Ennemi &ennemi)
{
    const MotifTir motif = ennemi.getMotif(joueur.getPosition());
    if (motif.forme == MotifTir::Forme::Anneau)
    {
        tirerAnneau(ennemi.getPosition(), motif.angle, motif.nombreBalles,
                    VITESSE_TIR_ENNEMI_DEFAUT, motif.couleur);
    }
    else
    {
        tirerEventail(ennemi.getPosition(), motif.angle, motif.nombreBalles, motif.ecart,
                      VITESSE_TIR_ENNEMI_DEFAUT, motif.couleur);
    }
}

const Boss &Monde::getBoss() const
{
    return *boss;
}

const Joueur &Monde::getJoueur() const
{
    return joueur;
}

const std::vector<std::unique_ptr<Ennemi>> &Monde::getEnnemis() const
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
    return TAILLE_POOL_PROJECTILES - static_cast<int>(indicesLibres.size());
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

Vecteur2 Monde::getPositionJoueur() const
{
    return joueur.getPosition();
}
