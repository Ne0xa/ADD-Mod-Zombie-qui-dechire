#pragma once
#include <SFML/Graphics.hpp>
#include "weapon.h"
#include "bullet.h"
class Player
{
public:
    Player(unsigned int id);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    void onButton(int id);
    void onRelease(int id);
    void addBullet(bullet bullet);
    void removeBullet(const bullet& b);
    unsigned int controllerID;

private:
    std::unique_ptr<weapon> currentGun = nullptr;
    sf::CircleShape shape;
    float speed = 300.f;
    sf::Color color;
    bool shoot;
    std::vector<bullet> bullets;
};