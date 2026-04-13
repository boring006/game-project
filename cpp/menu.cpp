#include "Menu.hpp"
#include "Constants.hpp"

// ============================================================
//  Menu.cpp
// ============================================================

Menu::Menu(sf::RenderWindow& window, sf::Font& font)
    : window_(window)
    , font_(font)
    , selectedIndex_(0)
{
    setupTitle();
    setupItems();
}

// ----------------------------------------------------------------
void Menu::setupTitle()
{
    titleText_.setFont(font_);
    titleText_.setString("JEU DE CACHETTE");
    titleText_.setCharacterSize(72);
    titleText_.setFillColor(sf::Color(255, 200, 0));   // Or
    titleText_.setStyle(sf::Text::Bold);

    sf::FloatRect bounds = titleText_.getLocalBounds();
    titleText_.setPosition(
        WINDOW_WIDTH / 2.f - bounds.width / 2.f,
        120.f
    );
}

// ----------------------------------------------------------------
void Menu::setupItems()
{
    std::vector<std::string> labels = { "Jouer", "A propos", "Quitter" };

    for (int i = 0; i < static_cast<int>(labels.size()); i++) {
        sf::Text item;
        item.setFont(font_);
        item.setString(labels[i]);
        item.setCharacterSize(42);

        sf::FloatRect b = item.getLocalBounds();
        item.setPosition(WINDOW_WIDTH / 2.f - b.width / 2.f, 320.f + i * 90.f);

        menuItems_.push_back(item);
    }

    updateSelection();
}

// ----------------------------------------------------------------
void Menu::updateSelection()
{
    for (int i = 0; i < static_cast<int>(menuItems_.size()); i++) {
        if (i == selectedIndex_) {
            menuItems_[i].setFillColor(sf::Color::Yellow);
            menuItems_[i].setCharacterSize(50);  // agrandit l'item sélectionné
        } else {
            menuItems_[i].setFillColor(sf::Color(180, 180, 180));
            menuItems_[i].setCharacterSize(42);
        }
        // Recentre après changement de taille
        sf::FloatRect b = menuItems_[i].getLocalBounds();
        menuItems_[i].setPosition(WINDOW_WIDTH / 2.f - b.width / 2.f , 320.f + i * 90.f);
    }
}

// ----------------------------------------------------------------
MenuChoice Menu::show()
{
    bool quit = false;
    MenuChoice choice = MenuChoice::NONE;

    while (window_.isOpen() && !quit) {
        handleEvents(quit);
        if (quit) break;
        render();
    }

    // Mapping index → choix
    if (window_.isOpen()) {
        switch (selectedIndex_) {
            case 0: choice = MenuChoice::PLAY;  break;
            case 1: choice = MenuChoice::ABOUT; break;
            case 2: choice = MenuChoice::QUIT;  break;
        }
    } else {
        choice = MenuChoice::QUIT;
    }

    return choice;
}

// ----------------------------------------------------------------
void Menu::handleEvents(bool& quit)
{
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
            quit = true;
            return;
        }

        if (event.type == sf::Event::KeyPressed) {
            switch (event.key.code) {
                case sf::Keyboard::Up:
                    selectedIndex_ = (selectedIndex_ - 1 + menuItems_.size()) % menuItems_.size();
                    updateSelection();
                    break;

                case sf::Keyboard::Down:
                    selectedIndex_ = (selectedIndex_ + 1) % menuItems_.size();
                    updateSelection();
                    break;

                case sf::Keyboard::Return:
                    quit = true;
                    break;

                case sf::Keyboard::Escape:
                    selectedIndex_ = 2;  // Quitter
                    quit = true;
                    break;

                default: break;
            }
        }

        // Mouse click handling
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                handleMouseClick(sf::Vector2f(event.mouseButton.x, event.mouseButton.y), quit);
            }
        }
    }
}

// ----------------------------------------------------------------
void Menu::handleMouseClick(const sf::Vector2f &mousePos, bool &quit)
{
    for (int i = 0; i < static_cast<int>(menuItems_.size()); i++) {
        if (menuItems_[i].getGlobalBounds().contains(mousePos)) {
            selectedIndex_ = i;
            updateSelection();
            quit = true;
            break;
        }
    }
}

// ----------------------------------------------------------------
void Menu::render()
{
    window_.clear(sf::Color(15, 15, 35));  // fond bleu très foncé

    // Sous-titre
    sf::Text sub;
    sub.setFont(font_);
    sub.setString("Atteins le bunker avant la fin du temps !");
    sub.setCharacterSize(22);
    sub.setFillColor(sf::Color(150, 150, 200));
    sf::FloatRect sb = sub.getLocalBounds();
    sub.setPosition(WINDOW_WIDTH / 2.f - sb.width / 2.f, 220.f);

    // Indication navigation
    sf::Text nav;
    nav.setFont(font_);
    nav.setString("Haut / Bas / Souris pour naviguer   ENTREE pour selectionner");
    nav.setCharacterSize(18);
    nav.setFillColor(sf::Color(100, 100, 100));
    sf::FloatRect nb = nav.getLocalBounds();
    nav.setPosition(WINDOW_WIDTH / 2.f - nb.width / 2.f, WINDOW_HEIGHT - 60.f);

    window_.draw(titleText_);
    window_.draw(sub);
    for (auto& item : menuItems_) window_.draw(item);
    window_.draw(nav);

    window_.display();
}
