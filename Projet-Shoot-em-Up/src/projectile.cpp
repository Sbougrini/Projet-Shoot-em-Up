#include "projectile.hpp"

void Projectile::avancer(float duree)
{
    if (delaiLancement > 0)
    {
        delaiLancement -= duree;
        if (delaiLancement <= 0)
        {
            vitesse = vitesseDifferee;            
        }
        return;
    }    
    vitesse.x += acceleration.x * duree;
    vitesse.y += acceleration.y * duree;
    position.x += vitesse.x * duree;
    position.y += vitesse.y * duree;

    if (minuteurExplosion > 0.0f)
    {
        minuteurExplosion -= duree;
        if (minuteurExplosion <= 0.0f)
        {
            explose = true;
        }
    }
}

bool Projectile::estSorti() const
{
    return position.x < AIRE_X - MARGE_SORTIE ||
           position.x > AIRE_X + AIRE_LARGEUR + MARGE_SORTIE ||
           position.y < AIRE_Y - MARGE_SORTIE ||
           position.y > AIRE_Y + AIRE_HAUTEUR + MARGE_SORTIE;
}
