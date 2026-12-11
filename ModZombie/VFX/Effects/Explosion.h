#pragma once
#include "../ParticleSystem.h"

class Explosion {
public:
	Explosion() = default;
	Explosion(float distance, float size, float duration);
	void start(sf::Vector2f pos, sf::Color color);
	void update(float dt);
	void draw(sf::RenderWindow& window);

private:
	const float MATH_PI = 3.14159f	;
	static const int NB_CIRCLES = 5;
	sf::CircleShape _circleShapes[NB_CIRCLES];
	sf::Vector2f _position;
	float _circlesSize = 10.f;
	float _circlesDistance = 80.f;
	float _duration = 0.5f;
	float _timer = 0.f;
};