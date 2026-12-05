#include "Player.h"
#include <cmath>
#include "Weapon.h"
#include <random>
#include "bullet.h"
#include <iostream>

Player::Player(unsigned int id)
    : controllerID(id), shape(20.f, 3)
{
    std::uniform_int_distribution<int> dist(0, 255);
    static std::mt19937 gen(std::random_device{}());
    color = sf::Color(
        static_cast<std::uint8_t>(dist(gen)),
        static_cast<std::uint8_t>(dist(gen)),
        static_cast<std::uint8_t>(dist(gen))
    );
    shape.setFillColor(color);
    shape.setPosition({  1920/2, 1080/2 });
    shape.setOrigin({ shape.getRadius(), shape.getRadius() });
    availableGuns.push_back(std::make_unique<Pistolet>(color, shape.getOrigin()));
}

void Player::update(float dt)
{

    float x = sf::Joystick::getAxisPosition(controllerID, sf::Joystick::Axis::X);
    float y = sf::Joystick::getAxisPosition(controllerID, sf::Joystick::Axis::Y);

    if (std::abs(x) < 15.f) x = 0.f;   // zone morte
    if (std::abs(y) < 15.f) y = 0.f;

    shape.move({ x / 100.f * speed * dt, y / 100.f * speed * dt });


    float z = sf::Joystick::getAxisPosition(controllerID, sf::Joystick::Axis::Z);
    float r = sf::Joystick::getAxisPosition(controllerID, sf::Joystick::Axis::R);

    if (std::abs(z) > 20.f || std::abs(r) > 20.f)
    {
        shape.setRotation(sf::radians(std::atan2(r, z))+sf::degrees(90.f));
    }
    else if (std::abs(x) > 15.f || std::abs(y) > 15.f)
    {
        shape.setRotation(sf::radians(std::atan2(y, x))+sf::degrees(90.f));
    }
    availableGuns[currentGun]->decrementCd(dt);
    if (shoot) 
    {
        availableGuns[currentGun]->shoot(shape.getRotation(), color, shape.getPosition(), dt);
    }
    
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(shape);
    availableGuns[currentGun]->shape.setRotation(shape.getRotation() - sf::degrees(90.f));
    availableGuns[currentGun]->shape.setPosition(shape.getPosition());
    window.draw(availableGuns[currentGun]->shape);
    
}

void Player::onButton(int id)
{
    if (id == 0)
    {
        shoot = true;
    }
    else if (id == 4)
    {
        if (availableGuns.size() != 1)
        {
            if (currentGun == 0)
            {
                currentGun = availableGuns.size() - 1;
            }
            else currentGun--;
        }

    }
    else if (id == 5) 
    {
        if (availableGuns.size() != 1) 
        {
            if (currentGun == availableGuns.size() - 1)
            {
                currentGun = 0;
            }
            else currentGun++;
        }
    }
}

void Player::onRelease(int id)
{
    if (id == 0)
    {
        shoot = false;
    }
}

sf::Vector2f Player::getPosition()
{
    return shape.getPosition();
}



