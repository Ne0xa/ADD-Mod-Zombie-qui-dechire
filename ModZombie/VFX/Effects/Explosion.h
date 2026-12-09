#pragma once
#include "../ParticleSystem.h"

class Explosion {
public:
	Explosion(int nbCircles, float distance, float size, float duration);
	void start(sf::Vector2f pos, sf::Color color);
	void update(float dt);
	void draw(sf::RenderWindow& window);

private:
	const float MATH_PI = 3.14;
	static const int NB_CIRCLES = 5;
	sf::CircleShape _circleShapes[NB_CIRCLES];
	sf::Vector2f _position;
	int _nbCircles;
	float _circlesSize;
	float _circlesDistance;
	float _duration;
	float _timer = 0.f;
};