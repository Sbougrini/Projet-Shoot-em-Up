#pragma once
#include <SDL3/SDL.h>
#include <array>
#include <string>

enum class Son
{
    Tir,
    Impact,
    Degat,
    Touche,
    Rire,
    EntreeBoss,
    MortBoss,
    EntreeBoss1,
    TransitionBoss1,
    MortBoss1,
    MenuDeplacer,
    MenuValider,
    MenuJouer,
    Projecteur
};

class Audio
{
public:
    bool initialiser();
    void jouer(Son son);
    void liberer();

private:
    struct EffetSonore
    {
        Uint8 *donnees = nullptr;
        Uint32 taille = 0;
        SDL_AudioStream *flux = nullptr;
    };

    bool chargerEffet(EffetSonore &effet, const std::string &chemin, float volume);

    SDL_AudioDeviceID peripherique = 0;
    std::array<EffetSonore, 14> effets = {};
    int noteSuivante = 0;
};