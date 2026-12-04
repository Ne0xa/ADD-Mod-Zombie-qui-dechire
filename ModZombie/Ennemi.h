#pragma once
#include <SFML/Graphics.hpp>


class Ennemi 
{
public:
    Ennemi(sf::Vector2f position);
    ~Ennemi();
    void update(float dt,const sf::Vector2f& positionJoueur);
    void draw(sf::RenderWindow& window);
    sf::Vector2f getPosition() const ;
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    void takeDamage(float dmg);
    float hp = 100;
    int scoreReward = 20;
private:
    sf::CircleShape shape;   
    float speed = 80.f;    
};

