#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.hpp"

// ============================================================
//  Platform.h — Plateformes sur lesquelles le joueur peut sauter
// ============================================================

class Platform {
public:
    Platform(float x, float y);
    ~Platform() = default;

    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    sf::FloatRect getBounds() const;
    bool isOffScreen() const;

private:
    sf::RectangleShape shape_;
    float              speedX_;
};