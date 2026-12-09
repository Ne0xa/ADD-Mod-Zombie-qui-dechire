#include "Ennemi.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include "GameManager.h"
#include <iostream>

Ennemi::Ennemi(sf::Vector2f position, EnemiType type)
{
    
    float radius = 15.f;
    sf::Color color = sf::Color::Green;
    _type = type;
    switch (type)
    {
    case EnemiType::Tank:
        radius = 60.f;
        color = sf::Color::Red;
        speed = 80.f;
        hp = 500.f;
        scoreReward = 100.f;
        break;

    case EnemiType::Fast:
        radius = 20.f;
        color = sf::Color::Yellow;
        speed = 400.f;
        hp = 30.f;
        scoreReward = 30.f;
       
        break;

    case EnemiType::Boss:
        radius = 540.f;
        color = sf::Color::Magenta;
        speed = 15.f;
        hp = 3000.f;
        isBoss = true;
        break;

    case EnemiType::Small:
        radius = 15.f;
        color = sf::Color::Blue;
        speed = 250.f;
        hp = 100.f;
        scoreReward = 10.f;
        break;

    case EnemiType::Zombie:
    default:
        radius = 30.f;
        color = sf::Color::Green;
        speed = 120.f;
        hp = 150.f;
        break;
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
    if (isBoss)
    {
        shape.move({ -speed * dt, 0.f });

        if (shape.getPosition().x < -shape.getRadius() * 2.f)
            hp = 0;

        return;
    }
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
}

void Ennemi::spawnEnnemi(sf::Vector2f position, EnemiType type)
{
    GameManager::getInstance()->ennemis.emplace_back(position, type);
}


