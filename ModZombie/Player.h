#pragma once
#include <SFML/Graphics.hpp>

class Player
{
public:
    Player(unsigned int id);
    void update(float dt);
    void draw(sf::RenderWindow& window);

    unsigned int controllerID;

private:
    sf::CircleShape shape;
    float speed = 300.f;
};