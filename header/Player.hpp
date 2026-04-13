#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.hpp"

// ============================================================
//  Player.h — Classe du joueur
// ============================================================

// États possibles du joueur
enum class PlayerState {
    ALIVE,    // vivant, pleine santé
    HURT,     // blessé (a déjà perdu une vie)
    DEAD      // mort (game over)
};

class Player {
public:
    // -------- Constructeur / Destructeur --------
    Player();
    ~Player() = default;

    // -------- Mise à jour --------
    void update(float dt);

    // -------- Actions --------
    void jump();
    void crouch();
    void standUp();

    // -------- Collision avec le sol --------
    void applyGravity(float dt);
    void checkGround();

    // -------- Collision avec une plateforme --------
    // Retourne true si le joueur atterrit sur la plateforme
    bool landOnPlatform(const sf::FloatRect& platformBounds);

    // -------- Collision avec un obstacle --------
    // Retourne true si une collision est détectée
    bool checkCollision(const sf::FloatRect& obstacleBounds) const;

    // -------- Perte d'une vie --------
    void loseLife();

    // -------- Reset position après collision --------
    void reset();

    // -------- Getters --------
    sf::FloatRect   getBounds()     const;
    PlayerState     getState()      const;
    int             getLives()      const;
    bool            isOnGround()    const;
    bool            isCrouching()   const;
    bool            hasDoubleJump() const;
    const sf::RectangleShape& getShape() const;

private:
    sf::RectangleShape  shape_;         // représentation graphique
    float               velocityY_;     // vitesse verticale
    bool                jumping_;       // est en l'air ?
    bool                crouching_;     // est accroupi ?
    bool                onPlatform_;    // est sur une plateforme ?
    bool                doubleJumpAvailable_;  // peut faire double saut ?
    PlayerState         state_;         // état courant
    int                 lives_;         // nombre de vies restantes

    // Met à jour la couleur selon l'état
    void updateColor();
};