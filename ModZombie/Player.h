#pragma once
#include <SFML/Graphics.hpp>
#include "Weapon.h"
#include "bullet.h"
class Player
{
public:
    Player(unsigned int id);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    void onButton(int id);
    void onRelease(int id);
    unsigned int controllerID;
    sf::Vector2f getPosition() ;
    std::vector<std::unique_ptr<Weapon>> availableGuns;
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }

    int currentGun = 0;
    sf::CircleShape shape;
    float speed = 300.f;
    sf::Color color;
    bool shoot =false;

    sf::Vector2f kbAim;
    sf::Vector2f kbOrigin;
    bool kb = false;
    float lerp = 0;
};
