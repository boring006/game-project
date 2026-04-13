#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>  // Permet de stocker plusieurs obstacles
#include <cstdlib> // Pour les nombres aléatoires
#include <ctime>   // Pour initialiser la graine aléatoire

#include "Constants.hpp" // Nos constantes (taille fenête, vitesse, etc.)
#include "Menu.hpp"      // Le menu principal (Jouer, À propos, Quitter)
#include "Game.hpp"      // La logique du jeu

using namespace std;
using namespace sf;

// ============================================================
//  main.cpp — Point d'entrée du jeu
//  Initialise la fenêtre, la police, et gère la boucle menu/jeu
// ============================================================

int main()
{
    // Initialiser le générateur de nombres aléatoires
    // Cela garantit que les obstacles n'apparaissent pas toujours de la même façon
    srand(time(0));

    // Créer la fenêtre de rendu principal
    RenderWindow window(VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Jeu de Cachette");
    /*
    RenderWindow est une classe SFML
    window est une instance avec deux arguments:
    - La taille de la fenêtre (VideoMode)
    - Le titre de la fenêtre
    */

    // Limiter le jeu à 60 FPS (images par seconde)
    // Cela maintient le mouvement fluide et stable
    window.setFramerateLimit(FRAMERATE);

    // Créer une police pour afficher du texte à l'écran
    Font font;

    // Charger la police depuis un fichier (doit être dans le répertoire data/)
    if (!font.loadFromFile("data/fonts/ARLRDBD.TTF"))
    {
        cerr << "Erreur: impossible de charger la police!" << endl;
        return 1;  // Terminer avec un code d'erreur
    }

    //---------------------------Boucle principale-------------------------------
    // Exécuter le programme tant que la fenêtre est ouverte
    while (window.isOpen())
    {
        // ----- Afficher le menu principal -----
        // Le menu retourne ce que l'utilisateur a choisi (Jouer, À propos, Quitter)
        Menu menu(window, font);
        MenuChoice choice = menu.show();

        // ----- Traiter le choix de l'utilisateur -----
        if (choice == MenuChoice::PLAY)
        {
            // Lancer une partie
            Game game(window, font);
            game.run();
        }
        else if (choice == MenuChoice::ABOUT)
        {
            // Afficher la page "À propos"

            // ---- Texte titre ----
            Text title;
            title.setFont(font);
            title.setString("A propos du jeu");
            title.setCharacterSize(48);
            title.setFillColor(Color::Yellow);
            title.setPosition(400, 80);

            // ---- Texte description (règles et contrôles) ----
            Text body;
            body.setFont(font);
            body.setString(
                "JEU DE CACHETTE - Runner 2D\n\n"
                "Objectif :\n"
                "  Courir jusqu'au bunker avant la fin du chrono\n"
                "  sans se faire toucher par les obstacles.\n\n"
                "Controles :\n"
                "  Fleche DROITE / GAUCHE  : deplacer le joueur\n"
                "  ESPACE                  : sauter\n"
                "  Fleche BAS              : se baisser\n\n"
                "Obstacles :\n"
                "  Rouge fonce : obstacles au sol (mines, pierres)\n"
                "  Violet      : ennemis volants (drones, oiseaux)\n"
                "  Marron      : plateformes (saute dessus pour t'aider)\n\n"
                "Vies :\n"
                "  3 vies. Blesse au 1er et 2e choc, mort au 3e.\n\n"
                "Bonne chance !"
            );
            body.setCharacterSize(24);
            body.setFillColor(Color::White);
            body.setPosition(150, 180);

            // ---- Texte pour revenir au menu ----
            Text back;
            back.setFont(font);
            back.setString("Appuyez sur ECHAP ou ENTREE pour revenir au menu");
            back.setCharacterSize(20);
            back.setFillColor(Color(120, 120, 120));
            back.setPosition(300, 720);

            // Afficher la page jusqu'à ce que l'utilisateur appuie sur une touche
            bool leaving = false;
            while (window.isOpen() && !leaving)
            {
                Event event;
                while (window.pollEvent(event))
                {
                    if (event.type == Event::Closed)
                        window.close();

                    if (event.type == Event::KeyPressed)
                    {
                        if (event.key.code == Keyboard::Escape ||
                            event.key.code == Keyboard::Return)
                            leaving = true;  // Retour au menu principal
                    }
                }

                window.clear(Color(15, 15, 35));
                window.draw(title);
                window.draw(body);
                window.draw(back);
                window.display();
            }
        }
        else
        {
            // choice == MenuChoice::QUIT → fermer la fenêtre et quitter
            window.close();
        }

    } // Fin de la boucle principale

    return 0;
}