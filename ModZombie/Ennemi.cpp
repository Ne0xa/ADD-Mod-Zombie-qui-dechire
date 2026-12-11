#include "Ennemi.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include "GameManager.h"
#include <iostream>
#include "VFX/VFXManager.h"
#include <SFML/Audio.hpp>

Ennemi::Ennemi(sf::Vector2f position, EnemiType type)
{
    buffer.loadFromFile("SFX/Boss très méchant.mp3");

    for (int i = 0; i < 8; ++i)
        sounds.emplace_back(buffer);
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
        sounds.back().play();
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

    if (!isBoss) return;

    sf::Vector2f c = shape.getPosition();
    float r = shape.getRadius();

    float eyeRadius = r * 0.22f;
    float pupilRadius = eyeRadius * 0.5f;
    float eyeOffsetX = r * 0.38f;
    float eyeOffsetY = -r * 0.15f;

    for (int side = -1; side <= 1; side += 2) {

        sf::Vector2f eyePos(c.x + side * eyeOffsetX, c.y + eyeOffsetY);

        sf::CircleShape eye(eyeRadius);
        eye.setFillColor(sf::Color::White);
        eye.setOrigin({ eyeRadius , eyeRadius });
        eye.setPosition(eyePos);
        window.draw(eye);

        sf::CircleShape pupil(pupilRadius);
        pupil.setFillColor(sf::Color::Red);
        pupil.setOrigin({ pupilRadius, pupilRadius });
        pupil.setPosition({ eyePos.x - eyeRadius * 0.3f, eyePos.y });
        window.draw(pupil);

        sf::RectangleShape brow({ eyeRadius * 2.6f, r * 0.07f });
        brow.setFillColor(sf::Color::Black);
        brow.setOrigin({ eyeRadius * 1.3f, r *0.035f });
        brow.setPosition({ eyePos.x, eyePos.y - eyeRadius * 1.1f});
        brow.setRotation(sf::degrees(side * -25.f));
        window.draw(brow);
       

    }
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


