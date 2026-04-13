#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Constants.hpp"
#include "Player.hpp"
#include "Obstacle.hpp"
#include "Platform.hpp"

// ============================================================
//  Game.hpp — Classe principale qui gère la boucle de jeu
// ============================================================

enum class GameState
{
    PLAYING,
    WIN,
    GAME_OVER
};

class Game
{
public:
    Game(sf::RenderWindow &window, sf::Font &font);
    ~Game() = default;

    // Lance et gère la boucle de jeu
    // Retourne false si l'utilisateur ferme la fenêtre
    bool run();

private:
    // -------- Références externes --------
    sf::RenderWindow &window_;
    sf::Font &font_;

    // -------- Objets du jeu --------
    Player player_;
    std::vector<std::unique_ptr<Obstacle>> obstacles_;
    std::vector<Platform> platforms_;

    // -------- Horloges --------
    sf::Clock gameClock_;       // chrono principal (compte à rebours)
    sf::Clock spawnClock_;      // contrôle l'apparition des obstacles
    sf::Clock platformClock_;   // contrôle l'apparition des plateformes
    sf::Clock invincibleClock_; // invincibilité temporaire après un choc

    // -------- Paramètres de jeu --------
    GameState state_;
    float timeRemaining_;    // secondes restantes
    float distanceTraveled_; // distance parcourue vers le bunker
    float spawnDelay_;       // délai avant prochain obstacle
    bool isInvincible_;      // temporairement invincible après choc
    int score_;

    // -------- Éléments visuels --------
    sf::RectangleShape groundShape_;     // ligne du sol
    sf::RectangleShape progressBarBg_;   // fond barre de progression
    sf::RectangleShape progressBarFill_; // remplissage barre de progression
    sf::Text timeText_;                  // affichage du chrono
    sf::Text livesText_;                 // affichage des vies
    sf::Text scoreText_;                 // affichage du score
    sf::Text distanceText_;              // affichage distance restante
    sf::Text gameOverText_;              // message game over / victoire

    // Bunker
    sf::RectangleShape bunkerShape_;
    sf::Text bunkerText_;
    sf::FloatRect bunkerBounds_;
    bool bunkerSpawned_;

    // -------- Méthodes privées --------
    void handleEvents();
    void update(float dt);
    void spawnObstacles();
    void spawnPlatforms();
    void checkCollisions();
    void cleanOffScreen();
    void updateHUD();
    void render();
    void showEndScreen();
    void setupHUD();
    void setupGround();
};
