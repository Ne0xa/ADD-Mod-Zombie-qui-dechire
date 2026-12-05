#include "GameManager.h"
#include <SFML/System/Vector2.hpp>
#include "Bullet.h"
#include "Ennemi.h"
#include <algorithm>
#include <iostream>
GameManager* GameManager::instance = nullptr;

GameManager* GameManager::getInstance()
{
    if (instance == nullptr) 
    {
        instance = new GameManager;
    }
    return instance;
}

void GameManager::update(float dt, sf::Vector2f v) 
{ 
    for (Bullet &ba : balles)
    {
        ba.update(dt);
    }

    for (Ennemi& enemy : ennemis)
        enemy.update(dt, v);

    for (Bullet &bullet : balles) {
        for (Ennemi &ennemi : ennemis) {
            if (collides(bullet.shape, ennemi.shape)) 
            {
                ennemi.takeDamage(bullet.dmg);
                bullet.alive = false;   
                
                    if (ennemi.hp <= 0) 
                    {
                        score += ennemi.scoreReward;
                        hasUpdated = false;
                    }
                break;                  
            }
        }
    }




    balles.erase(
        std::remove_if(balles.begin(), balles.end(),
            [](const Bullet& b) { return !b.alive; }),
        balles.end());

    ennemis.erase(
        std::remove_if(ennemis.begin(), ennemis.end(),
            [](const Ennemi& e) { return e.hp <= 0; }),
        ennemis.end());
}


void GameManager::draw(sf::RenderWindow& window)
{
    for (Bullet &ba : balles)
    {
        window.draw(ba.shape);
    }

    for (Ennemi& enemy : ennemis)
        enemy.draw(window);
}

int GameManager::checkScore()
{
    if (!hasUpdated) 
    {
        hasUpdated = true;
        return score;
    }
    return 0;
}


bool GameManager::collides(const sf::CircleShape& a, const sf::CircleShape& b)
{
    sf::Vector2f ca = a.getPosition();
    sf::Vector2f cb = b.getPosition();

    sf::Vector2f d = ca - cb;
    float r = a.getRadius() * a.getScale().x + b.getRadius() * b.getScale().x;
    return d.x * d.x + d.y * d.y <= r * r;
}