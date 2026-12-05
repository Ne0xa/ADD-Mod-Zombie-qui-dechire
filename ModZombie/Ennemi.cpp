#include "Ennemi.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include "GameManager.h"
#include <iostream>

Ennemi::Ennemi(sf::Vector2f position, EnemiType type)
{
    float radius = 15.f;
    sf::Color color = sf::Color::Green;

    if (type == EnemiType::Tank)
    {
        radius = 30.f;
        color = sf::Color::Green;
        speed = 40.f;
        hp = 500.f;
        scoreReward = 100;
    }
    else
    {
        radius = 60.f;
        speed = 80.f;
        hp = 100.f;

        std::cout << hp;
    }
    shape.setRadius(radius);
    shape.setFillColor(color);
    shape.setOrigin({ radius, radius });
    shape.setPosition(position);
}

Ennemi::~Ennemi()
{
    
}

void Ennemi::update(float dt, const sf::Vector2f& positionJoueur) {
    sf::Vector2f direction = positionJoueur - shape.getPosition();
    float longueur = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (longueur > 1.f) {                
        direction /= longueur;           
        shape.move(direction * speed * dt);
    }
}

void Ennemi::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

sf::Vector2f Ennemi::getPosition() const {
    return shape.getPosition();
}

void Ennemi::takeDamage(float dmg)
{
    hp -= dmg;
    std::cout << "  ouch  " << hp;
}

void Ennemi::spawnEnnemi(sf::Vector2f position, EnemiType type)
{
    GameManager::getInstance()->ennemis.emplace_back(position, type);
}


