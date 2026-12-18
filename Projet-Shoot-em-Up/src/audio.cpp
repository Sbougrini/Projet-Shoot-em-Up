#include "audio.hpp"
#include "constantes.hpp"
#include <string>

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
        if (!chargerEffet(effets[i], dossier + FICHIERS_SONS[i], VOLUMES_SONS[i]))
        {
            return false;
        }
    }
    return true;
}

// Un son : le fichier WAV et son flux audio, branché sur la carte son
bool Audio::chargerEffet(EffetSonore &effet, const std::string &chemin, float volume)
{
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
    SDL_SetAudioStreamGain(effet.flux, volume);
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
    else if (son == Son::MenuDeplacer || son == Son::Projecteur)
    {
        SDL_ClearAudioStream(effet.flux); // repart à chaque appui, même rapide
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