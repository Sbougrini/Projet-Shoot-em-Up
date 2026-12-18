#pragma once
#include "boss.hpp"
#include "ennemi.hpp"
#include "joueur.hpp"
#include "projectile.hpp"
#include "tireur.hpp"
#include <memory>
#include <vector>

struct Entrees
{
    float dx = 0.0f;
    float dy = 0.0f;
    bool focus = false;
    bool tirActif = false;
};

struct EvenementsMonde
{
    bool tirJoueur = false;
    bool ennemiDetruit = false;
    bool viePerdue = false;
    bool ennemiTouche = false;
    bool rireBoss = false;
    bool mortBoss = false;
    bool transitionBoss1 = false;
    bool mortBoss1 = false;
};

// Simulation du jeu (sans SDL). Implémente Tireur : les boss y créent leurs balles.
class Monde : public Tireur
{
public:
    Monde();
    void mettreAJour(float duree, const Entrees &entrees);
    void faireApparaitre(TypeEnnemi type, int entree);
    void faireApparaitreBoss(TypeBoss typeBoss);
    void viderProjectiles();
    void preparerNiveauSuivant();
    bool plusAucunEnnemi() const;
    bool estPerdu() const;
    bool estGagne() const;

    const Boss &getBoss() const;
    const Joueur &getJoueur() const;
    const std::vector<std::unique_ptr<Ennemi>> &getEnnemis() const;
    const std::vector<Projectile> &getProjectiles() const;
    int getScore() const;
    int nombreDeProjectilesActifs() const;
    const EvenementsMonde &getEvenements() const;

    // Tireur
    void creerProjectile(Vecteur2 position, Vecteur2 vitesse, float rayon, Camp camp,
                         CouleurNote couleur = CouleurNote::Turquoise, float delai = 0.0f,
                         int groupe = 0, Vecteur2 acceleration = {},
                         float minuteurExplosion = 0.0f) override;
    void tirerAnneauTroue(Vecteur2 origine, int nombreBalles, float vitesse, float angleTrou,
                          float largeurTrou, CouleurNote couleur) override;
    void changerVitesseGroupe(int groupe, Vecteur2 vitesse) override;
    Vecteur2 getPositionJoueur() const override;

private:
    std::unique_ptr<Boss> boss = creerBossInactif();
    Joueur joueur;
    EvenementsMonde evenements;
    std::vector<Projectile> projectiles;
    std::vector<std::unique_ptr<Ennemi>> ennemis;
    std::vector<int> indicesLibres;
    int score = 0;

    void mettreAJourJoueur(float duree, const Entrees &entrees);
    std::vector<Vecteur2> avancerProjectiles(float duree);
    void faireExploser(const std::vector<Vecteur2> &explosions);
    void mettreAJourEnnemisEtBoss(float duree);
    void collisionsTirsJoueur();
    bool toucherUnEnnemi(int indice);
    void toucherBoss(int indice);
    void collisionsJoueur();
    void retirerEnnemisInactifs();
    void faireTirerEnnemis();
    void tirerEventail(Vecteur2 origine, float angleCentral, int nombreBalles,
                       float ecart, float vitesse, CouleurNote couleur);
    void tirerAnneau(Vecteur2 origine, float angleDepart, int nombreBalles, float vitesse,
                     CouleurNote couleur);
    void lancerMotif(const Ennemi &ennemi);
    void libererProjectile(int indice);
};
