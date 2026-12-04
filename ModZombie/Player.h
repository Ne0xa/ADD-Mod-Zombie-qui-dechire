#pragma once
#include <SFML/Graphics.hpp>
#include "Weapon.h"
#include "Bullet.h"
class Player
{
public:
    Player(unsigned int id);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    void onButton(int id);
    void onRelease(int id);
    void addBullet(Bullet bullet);
    void removeBullet(const Bullet& b);
    unsigned int controllerID;
    sf::Vector2f getPosition();
    std::vector<std::unique_ptr<Weapon>> availableGuns;
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }

private:
    int currentGun = 0;
    sf::CircleShape shape;
    float speed = 300.f;
    sf::Color color;
    bool shoot =false;
};