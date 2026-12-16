#pragma once
#include <cstdlib>

// Nombre au hasard entre min et max
inline float auHasard(float min, float max)
{
    const float t = static_cast<float>(std::rand()) / RAND_MAX;
    return min + (max - min) * t;
}
