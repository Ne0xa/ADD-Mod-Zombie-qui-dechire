#include "bullet.h"
#include "GameManager.h"
#include <iostream>

bullet* bullet::createBullet(sf::Angle angle, float speed, sf::Vector2f StartPos)
{
	auto& balles = GameManager::getInstance()->balles;
	balles.push_back(bullet(angle, speed, StartPos));
	return &balles.back();
}

void bullet::update(float dt)
{
	sf::Vector2f dir = sf::Vector2f(1.f, 0.f).rotatedBy(shape.getRotation());
	shape.move(dir * speed*dt);
}

bullet::bullet(sf::Angle angle, float _speed, sf::Vector2f StartPos)
{
	speed = _speed;
	shape.setRadius(5.f);
	shape.setRotation(angle + sf::degrees(90.f));
	shape.setFillColor(sf::Color::White);

}
