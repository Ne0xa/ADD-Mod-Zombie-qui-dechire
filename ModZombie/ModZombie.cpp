#include <iostream>
#include <map>
#include <optional>
#include <SFML/Graphics.hpp>
#include "Ennemi.h"
#include "Player.h"
#include "GameManager.h"
#include "Spawner.h"


int main()
{
    srand((unsigned int)time(nullptr));
    sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "ModZombie", sf::State::Windowed);
    window.setFramerateLimit(60);

    std::vector<std::unique_ptr<Weapon>> availableGuns;
    // Initialise everything below
    std::map<unsigned int, Player> players;
    std::vector<Ennemi> enemies;

    SpawnerManager spawnerManager(5.f);
    spawnerManager.addSpawner({ -100.f, -100.f });
    spawnerManager.addSpawner({ 960.f, -100.f });
    spawnerManager.addSpawner({ 2020.f, -100.f });
    spawnerManager.addSpawner({ -100.f, 540.f });
    spawnerManager.addSpawner({ 2020.f, 540.f });
    spawnerManager.addSpawner({ -100.f, 1180.f });
    spawnerManager.addSpawner({ 960.f, 1180.f });
    spawnerManager.addSpawner({ 2020.f, 1180.f });
    spawnerManager.addSpawner({ 100.f, 560.f });
    float spawnTimer = 0.f;
    const float spawnInterval = 3.f;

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

        if (!players.empty())
        {
            spawnerManager.update(dt);
            spawnTimer += dt;

            
            float currentInterval = spawnInterval / (float)players.size();

            if (spawnTimer >= currentInterval)
            {
                sf::Vector2f pos;
                if (spawnerManager.useRandomSpawner(pos))
                {
                    enemies.emplace_back(pos);
                    spawnTimer = 0.f;
                }
            }
        }

        if (!players.empty())
        {
            for (Ennemi& enemy : enemies)
                enemy.update(dt, players.begin()->second.getPosition());
        }
        window.clear();
        for (auto& [id, player] : players)
            player.draw(window);
        for (Ennemi& enemy : enemies)
            enemy.draw(window);
        GameManager::getInstance()->draw(window);
        window.display();
    }
}