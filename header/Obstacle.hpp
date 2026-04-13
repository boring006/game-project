#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.hpp"

// ============================================================
//  Obstacle.h — Classe de base + classes dérivées (héritage)
// ============================================================

// ---- Classe de base abstraite ----
class Obstacle {
public:
    explicit Obstacle(float x, float y, float w, float h, sf::Color color);
    virtual ~Obstacle() = default;

    // Méthode virtuelle pure → chaque sous-classe doit l'implémenter
    virtual void update(float dt) = 0;

    // Méthode virtuelle → peut être surchargée
    virtual sf::FloatRect getBounds() const;

    // Dessine l'obstacle dans la fenêtre
    void draw(sf::RenderWindow& window) const;

    // Retourne true si l'obstacle est sorti de l'écran (à gauche)
    bool isOffScreen() const;

protected:
    sf::RectangleShape shape_;
    float              speedX_;   // vitesse horizontale (négative = vers la gauche)
};


// ---- Obstacle au sol (mine, pierre, barbelé…) ----
class GroundObstacle : public Obstacle {
public:
    GroundObstacle(float x);
    void update(float dt) override;
};


// ---- Obstacle en l'air (drone, oiseau…) ----
class AirObstacle : public Obstacle {
public:
    AirObstacle(float x);
    void update(float dt) override;

private:
    float   baseY_;       // position verticale de base
    float   amplitude_;   // amplitude de l'oscillation verticale
    float   frequency_;   // fréquence de l'oscillation
    float   timeElapsed_; // temps écoulé (pour le sinus)
};