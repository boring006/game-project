#pragma once

// ============================================================
//  Constants.hpp — Toutes les constantes du jeu
// ============================================================

// --- Fenêtre ---
static const int WINDOW_WIDTH = 1400;
static const int WINDOW_HEIGHT = 800;
static const int FRAMERATE = 60;

// --- Sol ---
static const float GROUND_Y = 600.f; // position Y du sol (haut du rectangle joueur)

// --- Joueur ---
static const float PLAYER_WIDTH = 60.f;
static const float PLAYER_HEIGHT = 100.f;
static const float PLAYER_START_X = 100.f;
static const float PLAYER_SPEED = 300.f;
static const float JUMP_FORCE = -800.f;
static const float GRAVITY = 1500.f;
static const float CROUCH_HEIGHT = 50.f; // hauteur du joueur accroupi

// --- Vies ---
static const int MAX_LIVES = 3;

// --- Obstacles au sol ---
static const float OBS_GROUND_WIDTH = 40.f;
static const float OBS_GROUND_HEIGHT = 60.f;

// --- Obstacles en l'air (ennemis volants) ---
static const float OBS_AIR_WIDTH = 50.f;
static const float OBS_AIR_HEIGHT = 30.f;
static const float OBS_AIR_Y = 400.f; // hauteur des ennemis volants

// --- Plateformes ---
static const float PLATFORM_WIDTH = 150.f;
static const float PLATFORM_HEIGHT = 20.f;

// --- Vitesse des obstacles ---
static const float OBS_SPEED = 300.f;

// --- Délai de spawn (en secondes) ---
static const float SPAWN_DELAY_MIN = 1.f;
static const float SPAWN_DELAY_MAX = 3.f;

// --- Chrono du jeu (en secondes) ---
static const float GAME_TIME = 60.f;

// --- Distance totale avant le bunker (en pixels "virtuels") ---
static const float TOTAL_DISTANCE = 5000.f;

// --- Bunker ---
static const float BUNKER_X = WINDOW_WIDTH - 250.f;
static const float BUNKER_Y = GROUND_Y - 200.f;
static const float BUNKER_WIDTH = 200.f;
static const float BUNKER_HEIGHT = 200.f;
static const float BUNKER_SPAWN_DISTANCE = TOTAL_DISTANCE - 1000.f;

// --- Couleurs (utilisées comme références commentées) ---
// Joueur vivant   : Vert
// Joueur blessé   : Orange
// Joueur mort     : Rouge
// Obstacle sol    : Rouge foncé
// Obstacle air    : Violet
// Plateforme      : Marron
// Sol             : Gris foncé
// Fond            : Noir