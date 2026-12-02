#include "GameManager.h"
GameManager* GameManager::instance = nullptr;

GameManager* GameManager::getInstance()
{
    if (instance == nullptr) 
    {
        instance = new GameManager;
    }
    return instance;
}
