#include "Player.h"
#include <cmath>

Player::Player(unsigned int id)
    : controllerID(id), shape(20.f, 3)
{
    shape.setFillColor(sf::Color::Green);
    shape.setPosition({ 100.f + id * 80.f, 100.f });
    shape.setOrigin({ shape.getRadius(), shape.getRadius() });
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
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(shape);
}