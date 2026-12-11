#include <iostream>
#include <map>
#include <optional>
#include <SFML/Graphics.hpp>
#include "Ennemi.h"
#include "Player.h"
#include "GameManager.h"
#include "Spawner.h"
#include"UIManager.h"
#include "VFX/VFXManager.h"
#include <SFML/Audio.hpp>
#include "ScreenShaker.h"
















//
//
//
//                                          ███╗   ███╗ ██████╗ ██████╗ ███████╗   ███████╗ ██████╗ ███╗   ███╗██████╗ ██╗███████╗
//                                          ████╗ ████║██╔═══██╗██╔══██╗██╔════╝   ╚══███╔╝██╔═══██╗████╗ ████║██╔══██╗██║██╔════╝
//                                          ██╔████╔██║██║   ██║██║  ██║█████╗       ███╔╝ ██║   ██║██╔████╔██║██████╔╝██║█████╗
//                                          ██║╚██╔╝██║██║   ██║██║  ██║██╔══╝      ███╔╝  ██║   ██║██║╚██╔╝██║██╔══██╗██║██╔══╝
//                                          ██║ ╚═╝ ██║╚██████╔╝██████╔╝███████╗   ███████╗╚██████╔╝██║ ╚═╝ ██║██████╔╝██║███████╗
//                                          ╚═╝     ╚═╝ ╚═════╝ ╚═════╝ ╚══════╝   ╚══════╝ ╚═════╝ ╚═╝     ╚═╝╚═════╝ ╚═╝╚══════╝
//
//
//
//
















int main()
{
    srand((unsigned int)time(nullptr));
    sf::RenderWindow window(sf::VideoMode({ 1920, 1080 }), "ModZombie", sf::State::Windowed);
    sf::View camera(sf::Vector2f(1920.f / 2.f, 1080.f / 2.f), sf::Vector2f(1920.f, 1080.f));
    ScreenShaker::init(camera.getCenter());
    window.setFramerateLimit(60);
    window.setView(camera);
    sf::SoundBuffer ost("SFX/Music.mp3");
    sf::Sound sound(ost);
    sound.setVolume(20);
    sound.play();
    std::list <sf::SoundBuffer> buffer;
    std::vector<sf::Sound> sounds;
    for (int i = 1; i <= 3; i++)
    {
        buffer.emplace_back();

        if (buffer.back().loadFromFile("SFX/Aie " + std::to_string(i) + ".mp3"))
            sounds.emplace_back(buffer.back());
    }

    std::vector<std::unique_ptr<Weapon>> availableGuns;
   
    std::map<unsigned int, Player> players;
    std::list<Ennemi> enemies;

    int hp = 5;
    
    SpawnerManager spawnerManager(5.f);
    spawnerManager.addSpawner({ -100.f, -100.f });
    spawnerManager.addSpawner({ 960.f, -100.f });
    spawnerManager.addSpawner({ 2020.f, -100.f });
    spawnerManager.addSpawner({ -100.f, 540.f });
    spawnerManager.addSpawner({ 2020.f, 540.f });
    spawnerManager.addSpawner({ -100.f, 1180.f });
    spawnerManager.addSpawner({ 960.f, 1180.f });
    spawnerManager.addSpawner({ 2020.f, 1180.f });
    
    float spawnTimer = 0.f;
    float spawnCooldown = 3.f;
    int tankChance = 10;   
    int fastChance = 10;
    int smallChance = 50;
    float playerFactor = .5f;
   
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
                //std::cout << "Manette " << pressed->joystickId
                 //   << " : bouton " << pressed->button << "\n";
                if (players.contains(pressed->joystickId))
                {
                    players.at(pressed->joystickId).onButton(pressed->button);
                }
                else 
                {
                    players.try_emplace(pressed->joystickId, pressed->joystickId);
                    VFXManager::getManager()->playSpawn(sf::Vector2f({ 1920 / 2,1080 / 2 }), sf::Color::White);
                }
            }
            if (const auto* pressed = event->getIf<sf::Event::JoystickButtonReleased>()) // Si bouton
            {
                //std::cout << "Manette " << pressed->joystickId
                 //   << " : bouton " << pressed->button << "\n";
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

        for (auto& [id, player] : players) 
        {
            sf::Vector2f ennem = GameManager::getInstance()->checkCollide(player.shape);
            if (ennem != player.shape.getPosition())
            {
                sf::Vector2f away = player.getPosition() - ennem;      
                float len = std::sqrt(away.x * away.x + away.y * away.y);
                if (len > 0.f) away /= len;                             

                player.kb = true;
                player.lerp = 0.f;
                player.kbOrigin = player.getPosition();
                player.kbAim = player.kbOrigin + away * 250.f;      
                VFXManager::getManager()->playPlayerHit();
                UIManager::getInstance()->hp.pop_back();
                hp--;
                if (hp < 0)
                    break;

                int randomIndex = rand() % sounds.size();
                sounds[randomIndex].play();


            }
        }


        float dt = clock.restart().asSeconds();
        
        GameManager::getInstance()->update(dt, sf::Vector2f());
        ScreenShaker::update(dt, camera);
        window.setView(camera);
        GameManager::getInstance()->updateEnemies(dt, players);
        for (auto& [id, player] : players) 
        {
            player.update(dt);
            if (i >= 300)
            {
                if (player.availableGuns.size() < 2)
                {
                    player.availableGuns.push_back(std::make_unique<Shotgun>(player.color, player.shape.getOrigin()));
                }
                if (i >= 800)
                {
                    if (player.availableGuns.size() < 3)
                    {
                        player.availableGuns.push_back(std::make_unique<MP5>(player.color, player.shape.getOrigin()));
                    }
                    if (i >= 1500)
                    {
                        if (player.availableGuns.size() < 4)
                        {
                            player.availableGuns.push_back(std::make_unique<AR>(player.color, player.shape.getOrigin()));
                        }
                        if (i >= 2500)
                        {
                            if (player.availableGuns.size() < 5)
                            {
                                player.availableGuns.push_back(std::make_unique<Sniper>(player.color, player.shape.getOrigin()));
                            }
                            if (i >= 5000)
                            {
                                if (player.availableGuns.size() < 6)
                                {
                                    player.availableGuns.push_back(std::make_unique<Tambour>(player.color, player.shape.getOrigin()));
                                }
                                if (i >= 7500)
                                {
                                    if (player.availableGuns.size() < 7)
                                    {
                                        player.availableGuns.push_back(std::make_unique<Minigun>(player.color, player.shape.getOrigin()));
                                    }

                                }
                            }
                        }
                    }

                }
            }
        }
       
        if (!players.empty()&& !GameManager::getInstance()->isBossAlive())
        {
            
            spawnerManager.update(dt);
            spawnTimer += dt;

            
            float currentCooldown = spawnCooldown / (.5f + ((players.size() - 1) * playerFactor) + int(i / 500));

            if (spawnTimer >= currentCooldown)
            {
                sf::Vector2f pos;
                if (spawnerManager.useRandomSpawner(pos))
                {
                    EnemiType type = EnemiType::Zombie;

                    if (rand() % 100 < tankChance)
                        type = EnemiType::Tank;
                    else if (rand() % 100 < fastChance)
                        type = EnemiType::Fast;
                    else if (rand() % 100 < smallChance)
                        type = EnemiType::Small;
                    Ennemi::spawnEnnemi(pos, type);
                    spawnTimer = 0.f;
                }
            }


        }

        window.clear();
        for (auto& [id, player] : players)
            player.draw(window);
        VFXManager::getManager()->draw(window);
        VFXManager::getManager()->update(dt);
        GameManager::getInstance()->draw(window);
        window.display();




        if (hp <= 0) 
        {
            
            window.close();
            for (int i =0; i<100; i++)
            {
                std::cout << "PERDU GROS NULS" << std::endl;
            }
        }
    }


}
