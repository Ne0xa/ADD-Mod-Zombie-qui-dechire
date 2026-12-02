#include "Player.h"
#include <cmath>
#include "weapon.h"
#include <random>
#include "bullet.h"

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
    currentGun = std::make_unique<Pistolet>(color, shape.getOrigin());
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

    if (shoot) 
    {
        currentGun->shoot(shape.getRotation(), color, shape.getOrigin());
    }
    
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(shape);
    currentGun->shape.setRotation(shape.getRotation() - sf::degrees(90.f));
    currentGun->shape.setPosition(shape.getPosition());
    window.draw(currentGun->shape);
    
    for (auto & i : bullets) 
    {
        window.draw(i.shape);
    }
}

void Player::onButton(int id) 
{
    if (id == 0 || id == 7) // carré ou R2
    {
        shoot = true;
       // currentGun->shoot();
    }
}

void Player::onRelease(int id)
{
    if (id == 0 || id == 7)
    {
        shoot = false;
    }
}


void Player::addBullet(bullet bullet) 
{
    bullets.push_back(bullet);
}

void Player::removeBullet(const bullet& b)
{
    
}

