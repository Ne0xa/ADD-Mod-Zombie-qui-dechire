#pragma once
#include <SFML/Graphics.hpp>

class Ennemi;

class Bullet {
public:
	sf::CircleShape shape;
	float speed;
	static Bullet* createBullet(sf::Angle angle, float speed, sf::Vector2f StartPos, float _dmg);
	void update(float dt);
	sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
	float dmg = 0;
	bool alive = true;
	~Bullet();
	Bullet(sf::Angle angle, float speed, sf::Vector2f StartPos, float _dmg);
	bool destroyOnHit = true;
	Ennemi* lastHit = nullptr;
};
