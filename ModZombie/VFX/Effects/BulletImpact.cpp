#include "BulletImpact.h"
#include <SFML/Graphics.hpp>

BulletImpact::BulletImpact(float distance, float size, float duration) :
	_circlesDistance(distance), _circlesSize(size), _duration(duration)
{
	_timer = _duration;

	for (int i = 0; i < NB_CIRCLES; i++) {
		_circleShapes[i].setRadius(size);
		_circleShapes[i].setOrigin({ size, size });
	}
}

void BulletImpact::start(sf::Vector2f pos, sf::Color color)
{
	_position = pos;
	_timer = 0.f;

	for (sf::CircleShape& shape : _circleShapes) {
		shape.setPosition(_position);
		shape.setFillColor(color);
		shape.setScale({ 1.f, 1.f });
	}
}

void BulletImpact::update(float dt) {
	if (_timer >= _duration) return;

	_timer += dt;
	float percent = _timer / _duration;
	percent = std::clamp(percent, 0.f, 1.f);
	float distance = percent * _circlesDistance;

	int index = 0;
	for (sf::CircleShape& shape : _circleShapes) {
		float angle = 2.f * MATH_PI / NB_CIRCLES * static_cast<float>(index);
		sf::Vector2f position;
		position.x = _position.x + std::cos(angle) * distance;
		position.y = _position.y + std::sin(angle) * distance;
		shape.setPosition(position);

		sf::Color color = shape.getFillColor();
		color.a = static_cast<std::uint8_t>((1.f - percent) * 255.f);
		shape.setFillColor(color);
		shape.setScale({ 1.f - percent, 1.f - percent });

		index++;
	}
}

void BulletImpact::draw(sf::RenderWindow& window)
{
	if (_timer >= _duration) return;
	for (sf::CircleShape& shape : _circleShapes) {
		window.draw(shape);
	}
}
