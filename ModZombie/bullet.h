#pragma once
#include <SFML/Graphics.hpp>

class bullet {
public:
	sf::CircleShape shape;
	float speed;
	static bullet* createBullet(sf::Angle angle);

private:
	bullet(sf::Angle angle);
};