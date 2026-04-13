#include "Obstacle.hpp"
#include <cmath>

// ============================================================
//  Obstacle.cpp — Implémentation des classes d'obstacles
//  Classe de base + GroundObstacle (au sol) + AirObstacle (volant)
// ============================================================

// ======================== Classe de base ========================

// Constructeur de la classe de base
// Initialise les propriétés communes à tous les obstacles
Obstacle::Obstacle(float x, float y, float w, float h, sf::Color color)
    : speedX_(-OBS_SPEED)  // Vitesse horizontale négative (mouvement vers la gauche)
{
    // Créer la forme rectangulaire de l'obstacle
    shape_.setSize(sf::Vector2f(w, h));
    shape_.setPosition(x, y);
    shape_.setFillColor(color);
}

// Récupérer les limites de collision de l'obstacle
sf::FloatRect Obstacle::getBounds() const
{
    return shape_.getGlobalBounds();
}

// Dessiner l'obstacle dans la fenêtre
void Obstacle::draw(sf::RenderWindow& window) const
{
    window.draw(shape_);
}

// Vérifier si l'obstacle est hors de l'écran (à gauche)
// Utile pour nettoyer la mémoire en supprimant les obstacles invisibles
bool Obstacle::isOffScreen() const
{
    return shape_.getPosition().x < -100.f;
}


// ======================== Obstacle au sol ========================
// Exemples: mines, pierres, barrières... (rouges sur le sol)

// Constructeur — crée un obstacle au sol
GroundObstacle::GroundObstacle(float x)
    : Obstacle(x,
               GROUND_Y + PLAYER_HEIGHT - OBS_GROUND_HEIGHT,  // Aligné sur le sol
               OBS_GROUND_WIDTH,                               // Largeur
               OBS_GROUND_HEIGHT,                              // Hauteur
               sf::Color(180, 30, 30))                         // Couleur rouge foncé
{
}

// Mise à jour — simple déplacement horizontal vers la gauche
void GroundObstacle::update(float dt)
{
    shape_.move(speedX_ * dt, 0.f);  // Mouvement horizontal uniquement
}


// ======================== Obstacle en l'air ========================
// Exemples: drones, oiseaux, projectiles... (violets en vol)

// Constructeur — crée un obstacle en l'air avec mouvement oscillant
AirObstacle::AirObstacle(float x)
    : Obstacle(x,
               OBS_AIR_Y,               // Hauteur en l'air (400 pixels)
               OBS_AIR_WIDTH,           // Largeur
               OBS_AIR_HEIGHT,          // Hauteur
               sf::Color(130, 0, 200))  // Couleur violet
    , baseY_(OBS_AIR_Y)                // Position Y de base pour l'oscillation
    , amplitude_(30.f)                 // Amplitude de l'oscillation (30 pixels)
    , frequency_(2.f)                  // Fréquence de l'oscillation (cycles par seconde)
    , timeElapsed_(0.f)                // Temps écoulé depuis la création
{
}

// Mise à jour — déplacement horizontal + oscillation verticale sinusoïdale
void AirObstacle::update(float dt)
{
    timeElapsed_ += dt;  // Mettre à jour le temps écoulé

    // Déplacement horizontal (mouvement vers la gauche)
    shape_.move(speedX_ * dt, 0.f);

    // Oscillation verticale sinusoïdale (mouvement haut/bas fluide)
    // Y = baseY + amplitude * sin(frequency * time)
    float newY = baseY_ + amplitude_ * std::sin(frequency_ * timeElapsed_);
    
    sf::Vector2f pos = shape_.getPosition();
    pos.y = newY;  // Appliquer la nouvelle position Y
    shape_.setPosition(pos);
}