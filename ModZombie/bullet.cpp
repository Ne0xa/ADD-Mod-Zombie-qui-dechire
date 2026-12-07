#include "Bullet.h"
#include "GameManager.h"
#include <iostream>

Bullet* Bullet::createBullet(sf::Angle angle, float speed, sf::Vector2f StartPos, float _dmg)
{
	
	GameManager::getInstance()->balles.emplace_back(angle, speed, StartPos, _dmg);
	Bullet &balle = GameManager::getInstance()->balles.back();
	return &balle;
}

void Bullet::update(float dt)
{
	sf::Vector2f dir = sf::Vector2f(1.f, 0.f).rotatedBy(shape.getRotation());
	shape.move(dir * speed*dt);
	if ((shape.getPosition().x - shape.getRadius() > 1920 || shape.getPosition().x + shape.getRadius() < 0)||(shape.getPosition().y + shape.getRadius()<0 || shape.getPosition().y - shape.getRadius() > 1080 )  )
	{
		alive = false;
	}

}

Bullet::~Bullet()
{
}

Bullet::Bullet(sf::Angle angle, float _speed, sf::Vector2f StartPos, float _dmg)
{
	speed = _speed;
	shape.setPosition(StartPos);
	shape.setOrigin({ 2.f, 2.f });
	shape.setRadius(2.f);
	shape.setRotation(angle);
	shape.setFillColor(sf::Color::White);
	dmg = _dmg;
}

