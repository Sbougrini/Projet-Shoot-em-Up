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
    position.x += vitesse.x * duree;
    position.y += vitesse.y * duree;
}

bool Projectile::estSorti() const
{
    return position.x < AIRE_X - MARGE_SORTIE ||
           position.x > AIRE_X + AIRE_LARGEUR + MARGE_SORTIE ||
           position.y < AIRE_Y - MARGE_SORTIE ||
           position.y > AIRE_Y + AIRE_HAUTEUR + MARGE_SORTIE;
}
