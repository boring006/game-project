#include "Player.hpp"

// ============================================================
//  Player.cpp — Implémentation de la classe du joueur
//  Gère la physique (gravité, sauts), le déplacement, crouch,
//  les collisions et l'affichage du joueur
// ============================================================

// Constructeur du joueur
// Initialise tous les paramètres et place le joueur au point de départ
Player::Player()
    : velocityY_(0.f)       // Vitesse verticale initiale (0 = pas en l'air)
    , jumping_(false)       // Le joueur n'est pas en train de sauter
    , crouching_(false)     // Le joueur n'est pas accroupi
    , onPlatform_(false)    // Le joueur n'est pas sur une plateforme
    , state_(PlayerState::ALIVE)  // État initial : vivant
    , lives_(MAX_LIVES)     // Nombre de vies au départ (3)
{
    // Créer la forme rectangulaire du joueur (60x100)
    shape_.setSize(sf::Vector2f(PLAYER_WIDTH, PLAYER_HEIGHT));
    shape_.setPosition(PLAYER_START_X, GROUND_Y);
    updateColor();  // Applique la couleur selon l'état
}

// ----------------------------------------------------------------
// Mise à jour du joueur chaque frame (physique, déplacement)
void Player::update(float dt)
{
    // Appliquer la gravité (attraction vers le bas)
    applyGravity(dt);

    // Déplacement horizontal (le joueur peut se déplacer gauche/droite)
    sf::Vector2f pos = shape_.getPosition();

    // Flèche droite : déplacer à droite (limité à droite de l'écran)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        if (pos.x < WINDOW_WIDTH - PLAYER_WIDTH)
            pos.x += PLAYER_SPEED * dt;

    // Flèche gauche : déplacer à gauche (limité à gauche de l'écran)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        if (pos.x > 0.f)
            pos.x -= PLAYER_SPEED * dt;

    shape_.setPosition(pos);
    
    // Vérifier si le joueur a atteint le sol
    checkGround();
}

// ----------------------------------------------------------------
// Faire sauter le joueur (saut possible seulement au sol ou sur plateforme)
void Player::jump()
{
    // On peut sauter uniquement si on n'est pas déjà en l'air
    if (!jumping_) {
        velocityY_ = JUMP_FORCE;  // Appliquer une force vers le haut (négatif)
        jumping_   = true;         // Marquer que le joueur est en l'air
        onPlatform_ = false;       // Quitter la plateforme s'il y en avait une

        // Se lever automatiquement si accroupi avant de sauter
        if (crouching_) 
            standUp();
    }
}

// ----------------------------------------------------------------
// S'accroupir (réduit la hauteur du joueur pour éviter les obstacles hauts)
void Player::crouch()
{
    // Ne peut se crouch que si on est au sol et pas en saut
    if (!jumping_ && !crouching_) {
        crouching_ = true;
        
        // Réduire la hauteur du joueur
        shape_.setSize(sf::Vector2f(PLAYER_WIDTH, CROUCH_HEIGHT));
        
        // Repositionner pour que le bas reste au sol
        sf::Vector2f pos = shape_.getPosition();
        pos.y = GROUND_Y + (PLAYER_HEIGHT - CROUCH_HEIGHT);
        shape_.setPosition(pos);
    }
}

// ----------------------------------------------------------------
// Se lever (revenir à la hauteur normale)
void Player::standUp()
{
    if (crouching_) {
        crouching_ = false;
        
        // Restaurer la hauteur normale du joueur
        shape_.setSize(sf::Vector2f(PLAYER_WIDTH, PLAYER_HEIGHT));
        
        // Repositionner au sol
        sf::Vector2f pos = shape_.getPosition();
        pos.y = GROUND_Y;
        shape_.setPosition(pos);
    }
}

// ----------------------------------------------------------------
// Appliquer la gravité au joueur (accélération vers le bas)
void Player::applyGravity(float dt)
{
    // Augmenter la vitesse verticale (accélération constante)
    velocityY_ += GRAVITY * dt;

    // Déplacer le joueur selon sa vélocité verticale
    sf::Vector2f pos = shape_.getPosition();
    pos.y += velocityY_ * dt;
    shape_.setPosition(pos);
}

// ----------------------------------------------------------------
// Vérifier si le joueur a atteint le sol et l'arrêter
void Player::checkGround()
{
    sf::Vector2f pos = shape_.getPosition();
    
    // Déterminer la position du sol selon l'état (accroupi ou debout)
    float groundY = crouching_ ? 
        GROUND_Y + (PLAYER_HEIGHT - CROUCH_HEIGHT) : 
        GROUND_Y;

    // Si le joueur est descendu jusqu'au sol
    if (pos.y >= groundY) {
        pos.y      = groundY;       // Fixer à la hauteur du sol
        velocityY_ = 0.f;           // Arrêter la chute
        jumping_   = false;         // Le joueur n'est plus en l'air
        onPlatform_ = false;        // Pas sur une plateforme
        shape_.setPosition(pos);
    }
}

// ----------------------------------------------------------------
// Vérification de l'atterrissage sur une plateforme
// Retourne true si le joueur atterrit avec succès sur la plateforme
bool Player::landOnPlatform(const sf::FloatRect& platformBounds)
{
    sf::FloatRect playerBounds = shape_.getGlobalBounds();

    // Vérifier si le joueur atterrit par le dessus :
    // - Le joueur était au-dessus avant ce frame
    // - Il intersecte maintenant la plateforme
    // - Il se déplace vers le bas
    bool wasAbove = (playerBounds.top + playerBounds.height - velocityY_ * 0.016f) <= platformBounds.top;
    bool intersects = playerBounds.intersects(platformBounds);

    if (intersects && wasAbove && velocityY_ >= 0.f) {
        // L'atterrissage est valide
        sf::Vector2f pos = shape_.getPosition();
        pos.y = platformBounds.top - playerBounds.height;  // Placer sur la plateforme
        velocityY_ = 0.f;                                   // Arrêter la chute
        jumping_   = false;                                 // Plus en l'air
        onPlatform_ = true;                                 // Marquer sur plateforme
        shape_.setPosition(pos);
        return true;
    }
    return false;
}

// ----------------------------------------------------------------
// Vérification de collision avec un obstacle
// Retourne true si le joueur touche l'obstacle
bool Player::checkCollision(const sf::FloatRect& obstacleBounds) const
{
    return shape_.getGlobalBounds().intersects(obstacleBounds);
}

// ----------------------------------------------------------------
// Le joueur perd une vie (après collision avec obstacle)
void Player::loseLife()
{
    lives_--;  // Diminuer le nombre de vies

    // Mettre à jour l'état selon les vies restantes
    if (lives_ <= 0) {
        state_ = PlayerState::DEAD;    // 0 vie = mort
    } else if (lives_ == MAX_LIVES - 1) {
        state_ = PlayerState::HURT;    // 1e collision = blessé
    }

    // Mettre à jour la couleur du joueur selon son état
    updateColor();
}

// ----------------------------------------------------------------
// Réinitialiser la position et l'état du joueur après une collision
// Ramène le joueur au point de départ avec vitesse zéro
void Player::reset()
{
    // Restaurer la taille normale du joueur
    shape_.setSize(sf::Vector2f(PLAYER_WIDTH, PLAYER_HEIGHT));
    
    // Ramener le joueur au point de départ
    shape_.setPosition(PLAYER_START_X, GROUND_Y);
    
    // Réinitialiser tous les états de mouvement
    velocityY_  = 0.f;
    jumping_    = false;
    crouching_  = false;
    onPlatform_ = false;
}

// ----------------------------------------------------------------
// Mise à jour de la couleur du joueur selon son état
void Player::updateColor()
{
    switch (state_) {
        case PlayerState::ALIVE:  
            shape_.setFillColor(sf::Color::Green);                       // Vert = en bonne santé
            break;
        case PlayerState::HURT:   
            shape_.setFillColor(sf::Color(255, 165, 0));               // Orange = blessé
            break;
        case PlayerState::DEAD:   
            shape_.setFillColor(sf::Color::Red);                       // Rouge = mort
            break;
    }
}

// ----------------------------------------------------------------
// Getters
sf::FloatRect           Player::getBounds()     const { return shape_.getGlobalBounds(); }
PlayerState             Player::getState()      const { return state_; }
int                     Player::getLives()      const { return lives_; }
bool                    Player::isOnGround()    const { return !jumping_; }
bool                    Player::isCrouching()   const { return crouching_; }
const sf::RectangleShape& Player::getShape()    const { return shape_; }