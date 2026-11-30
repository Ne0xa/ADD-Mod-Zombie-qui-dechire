#include <iostream>
#include <map>
#include <optional>
#include <SFML/Graphics.hpp>
#include "Ennemi.h"
#include "Player.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "ModZombie", sf::State::Fullscreen);
    window.setFramerateLimit(60);

    // Initialise everything below
    std::map<unsigned int, Player> players;

    // Manettes déjà branchées au lancement (aucun événement n'est envoyé pour elles)
    for (unsigned int i = 0; i < sf::Joystick::Count; ++i)
    {
        if (sf::Joystick::isConnected(i))
            players.try_emplace(i, i);   // clé = i, puis l'argument du constructeur Player(i)
    }

    sf::Clock clock;

    while (window.isOpen()) // Loop auto
    {
        while (const std::optional event = window.pollEvent()) // Loop avec input
        {
            if (const auto* connected = event->getIf<sf::Event::JoystickConnected>()) // Si connexion
            {
                players.try_emplace(connected->joystickId, connected->joystickId);
            }

            if (const auto* disconnected = event->getIf<sf::Event::JoystickDisconnected>()) // Si déco
            {
                players.erase(disconnected->joystickId);
            }

            if (const auto* pressed = event->getIf<sf::Event::JoystickButtonPressed>()) // Si bouton
            {
                std::cout << "Manette " << pressed->joystickId
                    << " : bouton " << pressed->button << "\n";
            }

            if (const auto* moved = event->getIf<sf::Event::JoystickMoved>()) // X Y = stick gauche, Z R = stick droit
            {
                // test only déplacement dans player.cpp
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())      
            {
                if (key->code == sf::Keyboard::Key::Escape)
                    window.close();
            }

            // Close window: exit
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        float dt = clock.restart().asSeconds();

        for (auto& [id, player] : players)
            player.update(dt);

        
        window.clear();
        for (auto& [id, player] : players)
            player.draw(window);
        window.display();
    }
}