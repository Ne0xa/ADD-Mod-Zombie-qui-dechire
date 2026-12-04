#include <iostream>
#include <map>
#include <optional>
#include <SFML/Graphics.hpp>
#include "Ennemi.h"
#include "Player.h"
#include "GameManager.h"


int main()
{
    sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "ModZombie", sf::State::Windowed);
    window.setFramerateLimit(60);

    std::vector<std::unique_ptr<Weapon>> availableGuns;
    // Initialise everything below
    std::map<unsigned int, Player> players;

    sf::Clock clock;

    while (window.isOpen()) // Loop auto
    {
        while (const std::optional event = window.pollEvent()) // Loop avec input
        {

            if (const auto* disconnected = event->getIf<sf::Event::JoystickDisconnected>()) // Si déco
            {
                players.erase(disconnected->joystickId);
            }

            if (const auto* pressed = event->getIf<sf::Event::JoystickButtonPressed>()) // Si bouton
            {
                std::cout << "Manette " << pressed->joystickId
                    << " : bouton " << pressed->button << "\n";
                if (players.contains(pressed->joystickId))
                {
                    players.at(pressed->joystickId).onButton(pressed->button);
                }
                else 
                {
                    players.try_emplace(pressed->joystickId, pressed->joystickId);
                }
            }
            if (const auto* pressed = event->getIf<sf::Event::JoystickButtonReleased>()) // Si bouton
            {
                std::cout << "Manette " << pressed->joystickId
                    << " : bouton " << pressed->button << "\n";
                if (players.contains(pressed->joystickId))
                {
                    players.at(pressed->joystickId).onRelease(pressed->button);
                }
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





            if (players.size() > 0) 
            {

            }
        }
        int i = GameManager::getInstance()->checkScore();

        


        float dt = clock.restart().asSeconds();

        GameManager::getInstance()->update(dt);
        for (auto& [id, player] : players)
        {
            player.update(dt);
            if (i >= 300)
            {
                if (availableGuns.size() < 2)
                {
                    player.availableGuns.push_back(std::make_unique<Shotgun>(player.color, player.shape.getOrigin()));
                }
                if (i >= 800)
                {
                    if (availableGuns.size() < 3)
                    {
                        player.availableGuns.push_back(std::make_unique<MP5>(player.color, player.shape.getOrigin()));
                    }
                    if (i >= 1500)
                    {
                        if (availableGuns.size() < 3)
                        {
                            player.availableGuns.push_back(std::make_unique<AR>(player.color, player.shape.getOrigin()));
                        }
                        if (i >= 2500)
                        {
                            if (availableGuns.size() < 3)
                            {
                                player.availableGuns.push_back(std::make_unique<Minigun>(player.color, player.shape.getOrigin()));
                            }

                        }
                    }

                }
            }
        }

        
        window.clear();
        for (auto& [id, player] : players)
            player.draw(window);
        GameManager::getInstance()->draw(window);
        window.display();
    }
}