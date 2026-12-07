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
    : font("assets/Montserrat/Montserrat-VariableFont_wght.ttf"), score(font), nextWeapon(font)
{
    nextWeapon.setCharacterSize(24);
    score.setCharacterSize(32);
    nextWeapon.setFillColor(sf::Color::White);
    score.setFillColor(sf::Color::White);
    score.setPosition({ 960.f, 20.f });
    nextWeapon.setPosition({ 960.f, 60.f });
   

    for (int i = 0;i < 5;i++) 
    {
        Heart newHeart;
        newHeart.setPosition(sf::Vector2f({ 1800.f - i * 30, 1000 }));
        hp.push_back(newHeart);
    }
}

void UIManager::draw(sf::RenderWindow& window, int Score, std::string next) 
{
    score.setString(std::to_string(Score));
    nextWeapon.setString(next);
    sf::FloatRect bounds = nextWeapon.getLocalBounds();
    nextWeapon.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
        });
    bounds = score.getLocalBounds();
    score.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
        });
    window.draw(score);
    window.draw(nextWeapon);
    for (Heart& h : hp) 
    {
        h.draw(window);
    }
}
