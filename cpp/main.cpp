#include <SFML/Graphics.hpp>
#include <optional> 

int main() {

    sf::RenderWindow window(sf::VideoMode({800, 600}), "Mon Jeu SFML 3.0");
    window.setFramerateLimit(60);

    sf::CircleShape shape(50.f);
    shape.setFillColor(sf::Color::Blue);

    shape.setPosition({375.f, 275.f});

    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear();
        window.draw(shape);
        window.display();
    }

    return 0;
}