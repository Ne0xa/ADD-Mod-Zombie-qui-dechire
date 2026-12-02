#include "bullet.h"
#include "GameManager.h"

bullet* bullet::createBullet(sf::Angle angle)
{
	GameManager::getInstance()->balles.push_back(bullet(angle));
}

bullet::bullet(sf::Angle angle)
{
	shape.setRadius(5.f);
	shape.setRotation(angle);
	shape.setFillColor(sf::Color::White);
}
