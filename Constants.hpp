#pragma once

// ============================================================
//  Constants.h — Toutes les constantes du jeu
// ============================================================

// --- Fenêtre ---
const int WINDOW_WIDTH  = 1400;
const int WINDOW_HEIGHT = 800;
const int FRAMERATE     = 60;

// --- Sol ---
const float GROUND_Y = 600.f;   // position Y du sol (haut du rectangle joueur)

// --- Joueur ---
const float PLAYER_WIDTH    = 60.f;
const float PLAYER_HEIGHT   = 100.f;
const float PLAYER_START_X  = 100.f;
const float PLAYER_SPEED    = 300.f;
const float JUMP_FORCE      = -800.f;
const float GRAVITY         = 1500.f;
const float CROUCH_HEIGHT   = 50.f;   // hauteur du joueur accroupi

// --- Vies ---
const int MAX_LIVES = 3;

// --- Obstacles au sol ---
const float OBS_GROUND_WIDTH  = 40.f;
const float OBS_GROUND_HEIGHT = 60.f;

// --- Obstacles en l'air (ennemis volants) ---
const float OBS_AIR_WIDTH  = 50.f;
const float OBS_AIR_HEIGHT = 30.f;
const float OBS_AIR_Y      = 400.f;   // hauteur des ennemis volants

// --- Plateformes ---
const float PLATFORM_WIDTH  = 150.f;
const float PLATFORM_HEIGHT = 20.f;

// --- Vitesse des obstacles ---
const float OBS_SPEED = 300.f;

// --- Délai de spawn (en secondes) ---
const float SPAWN_DELAY_MIN = 1.f;
const float SPAWN_DELAY_MAX = 3.f;

// --- Chrono du jeu (en secondes) ---
const float GAME_TIME = 60.f;

// --- Distance totale avant le bunker (en pixels "virtuels") ---
const float TOTAL_DISTANCE = 5000.f;

// --- Couleurs (utilisées comme références commentées) ---
// Joueur vivant   : Vert
// Joueur blessé   : Orange
// Joueur mort     : Rouge
// Obstacle sol    : Rouge foncé
// Obstacle air    : Violet
// Plateforme      : Marron
// Sol             : Gris foncé
// Fond            : Noir