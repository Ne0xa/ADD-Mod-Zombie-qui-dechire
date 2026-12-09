#pragma once
#include "../ParticleSystem.h"

class BulletImpact {
public:
	void start(sf::Vector2f position, sf::Color color);

	void update(float dt);
	void draw(sf::RenderWindow& window);

private:
	ParticleSystem particles;
	sf::Vector2f pos;
	sf::Color color = sf::Color(80, 200, 255);
};
