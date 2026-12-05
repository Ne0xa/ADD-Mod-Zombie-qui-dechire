#include "UIManager.h"
#include <SFML/Graphics.hpp>
#include <iostream>

UIManager* UIManager::instance =nullptr;

UIManager* UIManager::getInstance()
{
    if (instance == nullptr)
    {
        instance = new UIManager;
    }
    return instance;
}

UIManager::UIManager()
    : font("assets/Montserrat/Montserrat-VariableFont_wght.ttf"), score(font)
{
    score.setCharacterSize(32);
    score.setFillColor(sf::Color::White);
    score.setPosition({ 960.f, 20.f });
}

void UIManager::draw(sf::RenderWindow& window, int Score) 
{
    score.setString(std::to_string(Score));
    window.draw(score);
}
