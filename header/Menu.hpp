#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

// ============================================================
//  Menu.h — Menu principal du jeu
// ============================================================

enum class MenuChoice {
    PLAY,
    ABOUT,
    QUIT,
    NONE
};

class Menu {
public:
    Menu(sf::RenderWindow& window, sf::Font& font);
    ~Menu() = default;

    // Affiche le menu et retourne le choix de l'utilisateur
    MenuChoice show();

private:
    sf::RenderWindow&   window_;
    sf::Font&           font_;

    sf::Text            titleText_;
    std::vector<sf::Text> menuItems_;
    int                 selectedIndex_;

    void setupTitle();
    void setupItems();
    void handleEvents(bool& quit);
    void handleMouseClick(const sf::Vector2f& mousePos, bool& quit);
    void render();
    void updateSelection();
};