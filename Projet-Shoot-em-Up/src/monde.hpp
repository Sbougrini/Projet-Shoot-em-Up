#pragma once
#include "boss.hpp"
#include "ennemi.hpp"
#include "joueur.hpp"
#include "projectile.hpp"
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
};

class Monde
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
    const std::vector<Ennemi> &getEnnemis() const;
    const std::vector<Projectile> &getProjectiles() const;
    int getScore() const;
    int nombreDeProjectilesActifs() const;
    const EvenementsMonde &getEvenements() const;

private:
    Boss boss;
    Joueur joueur;
    EvenementsMonde evenements;
    std::vector<Projectile> projectiles;
    std::vector<Ennemi> ennemis;
    std::vector<int> indicesLibres;
    int score = 0;
    Vecteur2 directionNote = {0.0f, 1.0f};

    void creerProjectile(Vecteur2 position, Vecteur2 vitesse, float rayon, Camp camp,
                         CouleurNote couleur = CouleurNote::Turquoise, float delai = 0.0f,
                         int groupe = 0, Vecteur2 acceleration = {},
                         float minuteurExplosion = 0.0f);
    void tirerEventail(Vecteur2 origine, float angleCentral, int nombreBalles,
                       float ecart, float vitesse, CouleurNote couleur);
    void tirerAnneau(Vecteur2 origine, float angleDepart, int nombreBalles, float vitesse,
                     CouleurNote couleur);
    void tirerAnneauTroue(Vecteur2 origine, int nombreBalles, float vitesse,
                          float angleTrou, float largeurTrou, CouleurNote couleur);
    void lancerMotif(const Ennemi &ennemi);
    void libererProjectile(int indice);
    void changerVitesseGroupe(int groupe, Vecteur2 vitesse);
};