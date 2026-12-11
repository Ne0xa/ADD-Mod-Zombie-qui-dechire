#pragma once
#include "../ParticleSystem.h"

class BulletImpact {
public:
	BulletImpact() = default;
	BulletImpact(float distance, float size, float duration);
	void start(sf::Vector2f pos, sf::Color color);
	void update(float dt);
	void draw(sf::RenderWindow& window);

private:
	const float MATH_PI = 3.14;
	static const int NB_CIRCLES = 3;
	sf::CircleShape _circleShapes[NB_CIRCLES];
	sf::Vector2f _position;
	float _circlesSize = 5.f;
	float _circlesDistance = 40.f;
	float _duration = 0.3f;
	float _timer = 0.f;
};