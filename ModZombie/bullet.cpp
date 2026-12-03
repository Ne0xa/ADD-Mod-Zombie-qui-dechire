#include "Bullet.h"
#include "GameManager.h"
#include <iostream>

Bullet* Bullet::createBullet(sf::Angle angle, float speed, sf::Vector2f StartPos)
{
	auto& balles = GameManager::getInstance()->balles;
	balles.push_back(Bullet(angle, speed, StartPos));
	return &balles.back();
}

void Bullet::update(float dt)
{
	sf::Vector2f dir = sf::Vector2f(1.f, 0.f).rotatedBy(shape.getRotation());
	shape.move(dir * speed*dt);
}

Bullet::Bullet(sf::Angle angle, float _speed, sf::Vector2f StartPos)
{
	speed = _speed;
	shape.setPosition(StartPos);
	shape.setRadius(2.f);
	shape.setRotation(angle);
	shape.setFillColor(sf::Color::White);

}
