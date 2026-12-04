#include "Ennemi.h"
#include <cmath>
#include <SFML/Graphics.hpp>


Ennemi::Ennemi(sf::Vector2f position) {
    shape.setRadius(15.f);
    shape.setFillColor(sf::Color::Red);
    shape.setOrigin({15.0f , 15.0f });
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
    if (hp <= 0) 
    {
        
    }
}
