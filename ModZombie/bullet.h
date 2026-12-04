#pragma once
#include <SFML/Graphics.hpp>

class bullet {
public:
	sf::CircleShape shape;
	float speed;
	static bullet* createBullet(sf::Angle angle, float speed, sf::Vector2f StartPos);
	void update(float dt);
private:
	bullet(sf::Angle angle, float speed, sf::Vector2f StartPos);
};