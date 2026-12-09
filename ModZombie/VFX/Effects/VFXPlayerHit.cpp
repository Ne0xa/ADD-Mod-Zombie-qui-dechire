#include "VFXPlayerHit.h"

PlayerHit::PlayerHit(sf::Vector2f windowSize, float duration) :
	_duration(duration)
{
	_timer = _duration;

	_screen.setSize(windowSize);
	_screen.setFillColor(sf::Color(255, 0, 0, 0));
}

void PlayerHit::start()
{
	_timer = 0.f;
}

void PlayerHit::update(float dt)
{
	if (_timer >= _duration) return;

	_timer += dt;
	float percent = _timer / _duration;
	if (percent > 1.f) percent = 1.f;

	sf::Color color(255, 0, 0, static_cast<std::uint8_t>((1.f - percent) * 120.f));
	_screen.setFillColor(color);
}

void PlayerHit::draw(sf::RenderWindow& window)
{
	if (_timer >= _duration) return;
	window.draw(_screen);
}