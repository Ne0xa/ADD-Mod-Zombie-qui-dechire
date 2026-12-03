#pragma once
#include <SFML/Graphics.hpp>

class Ennemi 
{
public:
    Ennemi(sf::Vector2f position);
    void update(float dt,const sf::Vector2f& positionJoueur);
    void draw(sf::RenderWindow& window);
    sf::Vector2f getPosition() const ;

private:
    sf::CircleShape shape;   
    float speed = 80.f;    
};

