#pragma once
#include <SFML/Graphics.hpp>

class Bullet {
public:
	sf::CircleShape shape;
	float speed;
	static Bullet* createBullet(sf::Angle angle, float speed, sf::Vector2f StartPos);
	void update(float dt);
	sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
	float dmg;
	bool alive = true;
private:
	Bullet(sf::Angle angle, float speed, sf::Vector2f StartPos);
};