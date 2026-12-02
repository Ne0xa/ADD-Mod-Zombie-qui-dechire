#pragma once
#include <SFML/Graphics.hpp>

class bullet {
public:
	bullet(sf::Angle angle);
	sf::CircleShape shape;
	float speed;
};