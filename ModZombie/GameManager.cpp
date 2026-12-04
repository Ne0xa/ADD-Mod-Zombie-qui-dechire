#include "GameManager.h"
#include <SFML/System/Vector2.hpp>
#include "Bullet.h"
#include "Ennemi.h"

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
    for (auto& ba : balles)
    {
        ba.update(dt);
    }
    for (auto& bullet : balles) {
        for (auto& ennemi : ennemis) {
            if (bullet.getBounds().findIntersection(ennemi.getBounds())) {
                ennemi.takeDamage(bullet.dmg);
                bullet.alive = false;   
                break;                  
            }
        }
    }

    // suppression après les boucles, jamais pendant
    std::erase_if(balles, [](const Bullet& b) { return !b.alive; });
    std::erase_if(ennemis, [](const Ennemi& e) { return e.hp <= 0; });
}


void GameManager::draw(sf::RenderWindow& window)
{
    for (auto& ba : balles)
    {
        window.draw(ba.shape);
    }
}

