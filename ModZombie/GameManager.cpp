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

void GameManager::update(float dt) 
{ 
    for (Bullet &ba : balles)
    {
        ba.update(dt);
    }
    for (auto& bullet : balles) {
        for (auto& ennemi : ennemis) {
            if (bullet.getBounds().findIntersection(ennemi.getBounds())) {
                ennemi.takeDamage(bullet.dmg);
                bullet.alive = false;   
                {
                    if (ennemi.hp <= 0) score += ennemi.scoreReward;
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
    for (auto& ba : balles)
    {
        window.draw(ba.shape);
    }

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


