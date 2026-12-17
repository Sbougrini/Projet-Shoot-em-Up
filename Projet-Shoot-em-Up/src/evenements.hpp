#pragma once
#include "jeu.hpp"
#include "monde.hpp"

// Touches appuyées (menus, pause, F1) ; renvoie false si on ferme la fenêtre
bool gererEvenements(Jeu &jeu, bool &afficherDebug);

// Déplacement, focus et tir, lus sur l'état du clavier
Entrees lireEntrees();
