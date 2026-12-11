#include "Weapon.h"
#include <SFML/Graphics.hpp>
#include "bullet.h"




void Pistolet::shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt)
{
    if (_cd <= 0)
    {
        playShootSound();
        _cd = cd;
        sf::Angle dir = angle - sf::degrees(90.f);
        sf::Vector2f spawnPos = parentOrigin + bulletOffset.rotatedBy(dir);
        Bullet::createBullet(dir, 900.f, spawnPos, dmg);
    }
}

void Shotgun::shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt)
{
    if (_cd <= 0)
    {
        playShootSound();
        _cd = cd;
        sf::Angle dir = angle - sf::degrees(90.f);
        sf::Vector2f spawnPos = parentOrigin + bulletOffset.rotatedBy(dir);
        for (int i = 0; i < 5; i++) 
        {
            float offset = (std::rand() % 31) - 15;
            Bullet::createBullet(dir + sf::degrees(offset), 900.f, spawnPos, dmg);

        }
    }
}

void MP5::shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt)
{
    if (_cd <= 0)
    {
        playShootSound();

        _cd = cd;
        sf::Angle dir = angle - sf::degrees(90.f);
        sf::Vector2f spawnPos = parentOrigin + bulletOffset.rotatedBy(dir);
        Bullet::createBullet(dir, 900.f, spawnPos, dmg);
    }
}

void AR::shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt)
{
    if (_cd <= 0)
    {
        playShootSound();

        _cd = cd;
        sf::Angle dir = angle - sf::degrees(90.f);
        sf::Vector2f spawnPos = parentOrigin + bulletOffset.rotatedBy(dir);
        Bullet::createBullet(dir, 900.f, spawnPos, dmg);
    }
}

void Minigun::shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt)
{
    if (_cd <= 0)
    {
        playShootSound();

        _cd = cd;
        sf::Angle dir = angle - sf::degrees(90.f);
        sf::Vector2f spawnPos = parentOrigin + bulletOffset.rotatedBy(dir);
        float offset = (std::rand() % 11) - 5;
        Bullet::createBullet(dir + sf::degrees(offset), 900.f, spawnPos, dmg);
    }
}


void Tambour::shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt)
{
    if (_cd <= 0)
    {
        playShootSound();

        _cd = cd;
        sf::Angle dir = angle - sf::degrees(90.f);
        sf::Vector2f spawnPos = parentOrigin + bulletOffset.rotatedBy(dir);
        for (int i = 0; i < 6; i++)
        {
            float offset = (std::rand() % 41) - 20;
            Bullet::createBullet(dir + sf::degrees(offset), 900.f, spawnPos, dmg);

        }
    }
}

void Sniper::shoot(sf::Angle angle, sf::Color color, sf::Vector2f parentOrigin, float dt)
{
    if (_cd <= 0)
    {
        playShootSound();
        _cd = cd;
        sf::Angle dir = angle - sf::degrees(90.f);
        sf::Vector2f spawnPos = parentOrigin + bulletOffset.rotatedBy(dir);
        Bullet* b = Bullet::createBullet(dir, 1450.f, spawnPos, dmg);
        b->destroyOnHit = false;
    }
}