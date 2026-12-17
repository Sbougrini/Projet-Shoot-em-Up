#pragma once
#include "projectile.hpp"
#include "vecteur.hpp"

// Ce qu'un boss peut demander au monde pour tirer (le Monde l'implémente).
// Le boss décide QUAND et QUOI tirer, le monde crée les balles dans son pool.
class Tireur
{
public:
    virtual void creerProjectile(Vecteur2 position, Vecteur2 vitesse, float rayon, Camp camp,
                                 CouleurNote couleur = CouleurNote::Turquoise,
                                 float delai = 0.0f, int groupe = 0,
                                 Vecteur2 acceleration = {},
                                 float minuteurExplosion = 0.0f) = 0;
    virtual void tirerAnneauTroue(Vecteur2 origine, int nombreBalles, float vitesse,
                                  float angleTrou, float largeurTrou, CouleurNote couleur) = 0;
    virtual void changerVitesseGroupe(int groupe, Vecteur2 vitesse) = 0;
    virtual Vecteur2 getPositionJoueur() const = 0;

protected:
    ~Tireur() = default;
};
