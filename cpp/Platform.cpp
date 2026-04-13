#include "Platform.hpp"

// ============================================================
//  Platform.cpp — Implémentation des plateformes du jeu
//  Les plateformes aident le joueur à franchir les obstacles
// ============================================================

// Constructeur — crée une plateforme à la position (x, y)
Platform::Platform(float x, float y)
    : speedX_(-OBS_SPEED * 0.8f)   // Vitesse légèrement plus lente que les obstacles (80%)
{
    // Créer un rectangle marron (color = Brown)
    shape_.setSize(sf::Vector2f(PLATFORM_WIDTH, PLATFORM_HEIGHT));
    shape_.setPosition(x, y);
    shape_.setFillColor(sf::Color(139, 90, 43));  // Couleur marron
}

// Mise à jour — déplacement horizontal vers la gauche
void Platform::update(float dt)
{
    shape_.move(speedX_ * dt, 0.f);
}

// Dessiner la plateforme dans la fenêtre
void Platform::draw(sf::RenderWindow& window) const
{
    window.draw(shape_);
}

// Récupérer les limites de collision de la plateforme
sf::FloatRect Platform::getBounds() const
{
    return shape_.getGlobalBounds();
}

// Vérifier si la plateforme est hors de l'écran (à gauche)
bool Platform::isOffScreen() const
{
    return shape_.getPosition().x < -PLATFORM_WIDTH - 10.f;
}

