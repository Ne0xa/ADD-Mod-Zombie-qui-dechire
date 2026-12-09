#pragma once
#include <SFML/Graphics.hpp>

class PlayerHit {
public:
	PlayerHit() = default;
	PlayerHit(sf::Vector2f windowSize, float duration);
	void start();
	void update(float dt);
	void draw(sf::RenderWindow& window);

private:
	sf::RectangleShape _screen;
	float _duration = 0.3f;
	float _timer = 0.f;
};