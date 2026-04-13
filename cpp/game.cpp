#include "Game.hpp"
#include <cstdlib>
#include <cmath>

// ============================================================
//  Game.cpp (Version corrigée et simplifiée)
// ============================================================

Game::Game(sf::RenderWindow &window, sf::Font &font)
    : window_(window)
    , font_(font)
    , state_(GameState::PLAYING)
    , timeRemaining_(GAME_TIME)
    , distanceTraveled_(0.f)
    , spawnDelay_(SPAWN_DELAY_MIN + static_cast<float>(rand() % static_cast<int>(SPAWN_DELAY_MAX)))
    , isInvincible_(false)
    , score_(0)
    , bunkerSpawned_(false)
{
    setupGround();
    setupHUD();
}

// Supprimé : duplicate de void Game::update(float dt) - garde la version line 23

// --- Les autres fonctions restent identiques mais voici le constructeur corrigé ---

void Game::setupGround() {
    groundShape_.setSize(sf::Vector2f(static_cast<float>(WINDOW_WIDTH), 10.f));
    groundShape_.setPosition(0.f, GROUND_Y + PLAYER_HEIGHT);
    groundShape_.setFillColor(sf::Color(60, 60, 60));

    progressBarBg_.setSize(sf::Vector2f(400.f, 20.f));
    progressBarBg_.setPosition(WINDOW_WIDTH / 2.f - 200.f, 20.f);
    progressBarBg_.setFillColor(sf::Color(80, 80, 80));

    progressBarFill_.setSize(sf::Vector2f(0.f, 20.f));
    progressBarFill_.setPosition(WINDOW_WIDTH / 2.f - 200.f, 20.f);
    progressBarFill_.setFillColor(sf::Color(0, 200, 100));
}

// ----------------------------------------------------------------
// Configuration de tous les textes du HUD (tête haute / interface)
void Game::setupHUD()
{
    // Chrono — affiche le temps restant en haut à droite
    timeText_.setFont(font_);
    timeText_.setCharacterSize(28);
    timeText_.setFillColor(sf::Color::White);
    timeText_.setPosition(WINDOW_WIDTH - 200.f, 10.f);

    // Vies — affiche le nombre de vies restantes en haut à gauche
    livesText_.setFont(font_);
    livesText_.setCharacterSize(28);
    livesText_.setFillColor(sf::Color::White);
    livesText_.setPosition(10.f, 10.f);

    // Score — affiche le score actuel (dépend de la distance)
    scoreText_.setFont(font_);
    scoreText_.setCharacterSize(24);
    scoreText_.setFillColor(sf::Color(200, 200, 0)); // Jaune
    scoreText_.setPosition(10.f, 50.f);

    // Distance — affiche la distance restante avant le bunker
    distanceText_.setFont(font_);
    distanceText_.setCharacterSize(20);
    distanceText_.setFillColor(sf::Color::Cyan);
    distanceText_.setPosition(WINDOW_WIDTH / 2.f - 200.f, 45.f);

    // Message de fin de jeu (VICTOIRE ! ou GAME OVER)
    gameOverText_.setFont(font_);
    gameOverText_.setCharacterSize(60);
    gameOverText_.setFillColor(sf::Color::Yellow);
}

// ----------------------------------------------------------------
// Boucle principale du jeu — gère l'appel à update et render
bool Game::run()
{
    sf::Clock deltaClock; // Horloge pour calculer le delta time (temps écoulé entre images)

    while (window_.isOpen())
    {
        // Calcul du deltatime (variation de temps depuis la dernière frame)
        float dt = deltaClock.restart().asSeconds();

        // Traiter les événements (fermeture, clavier, etc.)
        handleEvents();

        // Mise à jour de la logique du jeu
        if (state_ == GameState::PLAYING)
        {
            update(dt);
        }

        // Rendu à l'écran
        render();

        // Si le jeu n'est plus en cours (WIN ou GAME_OVER), afficher l'écran de fin
        if (state_ != GameState::PLAYING)
        {
            showEndScreen();
            return true; // Retour au menu après fin de partie
        }
    }
    return false;
}

// ----------------------------------------------------------------
// Traite les événements utilisateur (clavier, fermeture de fenêtre)
void Game::handleEvents()
{
    sf::Event event;
    while (window_.pollEvent(event))
    {
        // Événement de fermeture: l'utilisateur clique sur la croix
        if (event.type == sf::Event::Closed)
            window_.close();

        // Événements au clavier
        if (event.type == sf::Event::KeyPressed)
        {
            // Sauter avec la barre d'espace
            if (event.key.code == sf::Keyboard::Space)
                player_.jump();

            // Se baisser avec la flèche bas
            if (event.key.code == sf::Keyboard::Down)
                player_.crouch();
        }

        // Événements de relâchement de touche
        if (event.type == sf::Event::KeyReleased)
        {
            // Se lever quand on relâche la flèche bas
            if (event.key.code == sf::Keyboard::Down)
                player_.standUp();
        }
    }
}

// ----------------------------------------------------------------
// Mise à jour de la logique du jeu — appelée chaque frame
void Game::update(float dt)
{
    // --- Mise à jour du chrono (compte à rebours) ---
    timeRemaining_ -= dt;
    if (timeRemaining_ <= 0.f)
    {
        timeRemaining_ = 0.f;
        state_ = GameState::GAME_OVER;
        return;
    }

    // --- Distance parcourue vers le bunker ---
    distanceTraveled_ += OBS_SPEED * dt * 0.5f;

    // --- Spawn bunker if close ---
    if (!bunkerSpawned_ && distanceTraveled_ > BUNKER_SPAWN_DISTANCE)
    {
        bunkerSpawned_ = true;
        bunkerShape_.setSize(sf::Vector2f(BUNKER_WIDTH, BUNKER_HEIGHT));
        bunkerShape_.setPosition(BUNKER_X, BUNKER_Y);
        bunkerShape_.setFillColor(sf::Color(80, 80, 80));
        bunkerBounds_ = bunkerShape_.getGlobalBounds();

        bunkerText_.setFont(font_);
        bunkerText_.setString("BUNKER");
        bunkerText_.setCharacterSize(36);
        bunkerText_.setFillColor(sf::Color::Yellow);
        sf::FloatRect tb = bunkerText_.getLocalBounds();
        bunkerText_.setPosition(BUNKER_X + BUNKER_WIDTH/2 - tb.width/2, BUNKER_Y + 10);
    }

    // --- Score basé sur la distance parcourue ---
    score_ = static_cast<int>(distanceTraveled_ / 10.f);

    // --- Plateformes ---
    for (auto &p : platforms_)
    {
        p.update(dt);
        player_.landOnPlatform(p.getBounds());
    }

    // --- Mise à jour du joueur ---
    player_.update(dt);

    // --- Mise à jour des obstacles ---
    for (auto &obs : obstacles_)
        obs->update(dt);

    // --- Spawn
    spawnObstacles();
    spawnPlatforms();

    // --- Check bunker collision ---
    if (bunkerSpawned_ && player_.getBounds().intersects(bunkerBounds_))
    {
        state_ = GameState::WIN;
        return;
    }

    // --- Collisions obstacles ---
    checkCollisions();

    // --- Clean ---
    cleanOffScreen();
    updateHUD();
}

// ----------------------------------------------------------------
// Spawn d'obstacles à intervalle régulier depuis la droite de l'écran
void Game::spawnObstacles()
{
    // Vérifie si le délai entre deux obstacles a dépassé le seuil
    if (spawnClock_.getElapsedTime().asSeconds() > spawnDelay_)
    {
        spawnClock_.restart(); // Réinitialise l'horloge

        // Calcul d'un nouveau délai aléatoire entre SPAWN_DELAY_MIN et SPAWN_DELAY_MAX
        spawnDelay_ = SPAWN_DELAY_MIN +
                      static_cast<float>(rand() % static_cast<int>(SPAWN_DELAY_MAX - SPAWN_DELAY_MIN + 1));

        // Choisir aléatoirement entre obstacle au sol ou en l'air
        int type = rand() % 2;
        if (type == 0)
        {
            // Créer un obstacle au sol (mine, pierre, etc.)
            obstacles_.push_back(std::make_unique<GroundObstacle>(static_cast<float>(WINDOW_WIDTH)));
        }
        else
        {
            // Créer un obstacle en l'air (drone, oiseau, etc.)
            obstacles_.push_back(std::make_unique<AirObstacle>(static_cast<float>(WINDOW_WIDTH)));
        }
    }
}

// ----------------------------------------------------------------
// Spawn de plateformes à intervalle régulier (utiles pour franchir les obstacles)
void Game::spawnPlatforms()
{
    // Une plateforme toutes les 4–7 secondes (aléatoire)
    if (platformClock_.getElapsedTime().asSeconds() > 4.f + rand() % 4)
    {
        platformClock_.restart();

        // Hauteur aléatoire entre 350 et 500 pixels (au-dessus du sol)
        float platformY = 500.f + static_cast<float>(rand() % 101); // 500-600px, accessible avec double saut
        platforms_.emplace_back(static_cast<float>(WINDOW_WIDTH + 50), platformY);
    }
}

// ----------------------------------------------------------------
// Vérification des collisions entre le joueur et les obstacles
void Game::checkCollisions()
{
    // Si le joueur est en période d'invincibilité, ignorer les collisions
    if (isInvincible_)
    {
        // L'invincibilité dure 1.5 secondes après un choc
        if (invincibleClock_.getElapsedTime().asSeconds() > 1.5f)
            isInvincible_ = false; // Fin de l'invincibilité
        return;
    }

    // Parcourir tous les obstacles et vérifier les collisions
    for (auto &obs : obstacles_)
    {
        if (player_.checkCollision(obs->getBounds()))
        {
            // Collision détectée !
            player_.loseLife(); // Le joueur perd une vie
            player_.reset();    // Réinitialiser la position du joueur
            obstacles_.clear(); // Supprimer tous les obstacles (reset)

            if (player_.getState() == PlayerState::DEAD)
            {
                state_ = GameState::GAME_OVER; // Le joueur est mort → Game Over
            }
            else
            {
                // Le joueur est blessé mais pas mort → période d'invincibilité
                isInvincible_ = true;
                invincibleClock_.restart();
            }
            return;
        }
    }
}

// ----------------------------------------------------------------
// Suppression des obstacles et plateformes qui sont sortis de l'écran
// (optimisation : n'afficher et mettre à jour que ce qui est visible)
void Game::cleanOffScreen()
{
    // Suppression des obstacles hors écran (à gauche)
    obstacles_.erase(
        std::remove_if(obstacles_.begin(), obstacles_.end(),
                       [](const std::unique_ptr<Obstacle> &o)
                       { return o->isOffScreen(); }),
        obstacles_.end());

    // Suppression des plateformes hors écran (à gauche)
    platforms_.erase(
        std::remove_if(platforms_.begin(), platforms_.end(),
                       [](const Platform &p)
                       { return p.isOffScreen(); }),
        platforms_.end());
}

// ----------------------------------------------------------------
// Mise à jour de tous les textes du HUD pour affichage à l'écran
void Game::updateHUD()
{
    // --- Chrono --- affiche le temps restant, en rouge si < 10 secondes
    int seconds = static_cast<int>(timeRemaining_);
    timeText_.setString("Temps: " + std::to_string(seconds) + "s");
    if (timeRemaining_ < 10.f)
        timeText_.setFillColor(sf::Color::Red); // Alerte rouge si peu de temps

    // --- Vies --- affiche le nombre de vies restantes avec des cœurs
    std::string hearts = "Vies: ";
    for (int i = 0; i < player_.getLives(); i++)
        hearts += "<3 "; // Un cœur par vie restante
    livesText_.setString(hearts);

    // --- Score --- calcul basé sur la distance parcourue
    scoreText_.setString("Score: " + std::to_string(score_));

    // --- Distance --- affiche la distance restante avant le bunker
    float remaining = TOTAL_DISTANCE - distanceTraveled_;
    distanceText_.setString("Bunker: " + std::to_string(static_cast<int>(remaining)) + "m");

    // --- Barre de progression --- met à jour la largeur selon la progression
    float ratio = distanceTraveled_ / TOTAL_DISTANCE;
    progressBarFill_.setSize(sf::Vector2f(400.f * ratio, 20.f));
}

// ----------------------------------------------------------------
// Rendu à l'écran de tous les éléments visuels du jeu
void Game::render()
{
    window_.clear(sf::Color(20, 20, 40)); // Fond bleu nuit sombre

    // --- Dessiner le sol ---
    window_.draw(groundShape_);

    // --- Dessiner les plateformes ---
    for (auto &p : platforms_)
        p.draw(window_);

    // --- Dessiner les obstacles ---
    for (auto &obs : obstacles_)
        obs->draw(window_);

    // --- Dessiner le bunker ---
    if (bunkerSpawned_)
    {
        window_.draw(bunkerShape_);
        window_.draw(bunkerText_);
    }

    // --- Dessiner le joueur (clignote si en invincibilité) ---
    bool draw = true;
    if (isInvincible_)
    {
        float t = invincibleClock_.getElapsedTime().asSeconds();
        draw = static_cast<int>(t * 10) % 2 == 0;
    }
    if (draw)
        window_.draw(player_.getShape());

    // --- Dessiner le HUD (interface utilisateur) ---
    window_.draw(progressBarBg_);
    window_.draw(progressBarFill_);
    window_.draw(timeText_);
    window_.draw(livesText_);
    window_.draw(scoreText_);
    window_.draw(distanceText_);

    window_.display();
}

// ----------------------------------------------------------------
// Affichage de l'écran de fin (victoire ou défaite)
// Attend que l'utilisateur appuie sur ENTRÉE pour revenir au menu
void Game::showEndScreen()
{
    // Déterminer le message et la couleur selon l'état final
    if (state_ == GameState::WIN)
    {
        gameOverText_.setString("VICTOIRE !");
        gameOverText_.setFillColor(sf::Color::Green);
    }
    else
    {
        gameOverText_.setString("GAME OVER");
        gameOverText_.setFillColor(sf::Color::Red);
    }

    // Centrer le texte principal sur l'écran
    sf::FloatRect bounds = gameOverText_.getLocalBounds();
    gameOverText_.setPosition(
        WINDOW_WIDTH / 2.f - bounds.width / 2.f,
        WINDOW_HEIGHT / 2.f - bounds.height / 2.f);

    // Sous-texte avec le score final et les instructions
    sf::Text subText;
    subText.setFont(font_);
    subText.setCharacterSize(28);
    subText.setFillColor(sf::Color::White);
    subText.setString("Score final: " + std::to_string(score_) +
                      "   |   Appuyez sur ENTREE pour continuer");
    sf::FloatRect sb = subText.getLocalBounds();
    subText.setPosition(WINDOW_WIDTH / 2.f - sb.width / 2.f, WINDOW_HEIGHT / 2.f + 80.f);

    // Boucle d'attente jusqu'à ce que l'utilisateur appuie sur ENTRÉE
    sf::Clock waitClock;
    while (window_.isOpen())
    {
        sf::Event ev;
        while (window_.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
            {
                window_.close();
                return;
            }
            // Retour au menu lors de l'appui sur ENTRÉE
            if (ev.type == sf::Event::KeyPressed &&
                ev.key.code == sf::Keyboard::Return)
                return;
        }

        // Affichage continu de l'écran de fin
        window_.clear(sf::Color(10, 10, 20));
        window_.draw(gameOverText_);
        window_.draw(subText);
        window_.display();
    }
}