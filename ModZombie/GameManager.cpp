#include "GameManager.h"
#include <SFML/System/Vector2.hpp>
#include "Bullet.h"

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
}

void GameManager::draw(sf::RenderWindow& window)
{
    for (auto& ba : balles)
    {
        window.draw(ba.shape);
    }
}

