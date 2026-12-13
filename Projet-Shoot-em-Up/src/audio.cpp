#include "audio.hpp"
#include <string>

namespace
{
constexpr std::array<const char *, 4> FICHIERS_SONS{"tir.wav", "impact.wav", "degat.wav",
                                                    "touche.wav"};
constexpr std::array<float, 5> GAMME_TIRS{1.000f, 1.122f, 1.260f, 1.498f, 1.682f};
constexpr std::array<float, 4> VOLUMES_SONS{0.15f, 0.8f, 1.0f, 0.03f};
} // namespace

bool Audio::initialiser()
{
    peripherique = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if (peripherique == 0)
    {
        SDL_Log("Carte son introuvable : %s", SDL_GetError());
        return false;
    }

    SDL_ResumeAudioDevice(peripherique);
    const std::string dossier = std::string(SDL_GetBasePath()) + "assets/sons/";

    for (size_t i = 0; i < effets.size(); ++i)
    {
        EffetSonore &effet = effets[i];
        const std::string chemin = dossier + FICHIERS_SONS[i];
        SDL_AudioSpec spec = {};

        if (!SDL_LoadWAV(chemin.c_str(), &spec, &effet.donnees, &effet.taille))
        {
            SDL_Log("Son introuvable : %s (%s)", chemin.c_str(), SDL_GetError());
            return false;
        }

        effet.flux = SDL_CreateAudioStream(&spec, &spec);

        if (effet.flux == nullptr || !SDL_BindAudioStream(peripherique, effet.flux))
        {            
            SDL_Log("Flux audio impossible : %s", SDL_GetError());
            return false;
        }
        SDL_SetAudioStreamGain(effet.flux, VOLUMES_SONS[i]);
    }
    return true;
}

void Audio::jouer(Son son)
{
    EffetSonore &effet = effets[static_cast<size_t>(son)];
    if (effet.flux == nullptr)
    {
        return;
    }

    if (son == Son::Tir)
    {
        SDL_SetAudioStreamFrequencyRatio(effet.flux, GAMME_TIRS[noteSuivante]);
        noteSuivante = (noteSuivante + 1) % static_cast<int>(GAMME_TIRS.size());
        SDL_ClearAudioStream(effet.flux);
    }
    else if (SDL_GetAudioStreamQueued(effet.flux) > static_cast<int>(effet.taille))
    {
        return;
    }
    SDL_PutAudioStreamData(effet.flux, effet.donnees, static_cast<int>(effet.taille));
}

void Audio::liberer()
{
    for (EffetSonore &effet : effets)
    {
        SDL_DestroyAudioStream(effet.flux);
        SDL_free(effet.donnees);
        effet.flux = nullptr;
        effet.donnees = nullptr;
        effet.taille = 0;
    }
    if (peripherique != 0)
    {
        SDL_CloseAudioDevice(peripherique);
        peripherique = 0;
    }
}