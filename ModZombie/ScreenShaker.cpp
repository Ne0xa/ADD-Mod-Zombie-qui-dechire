#include "ScreenShaker.h"

bool ScreenShaker::_isShaking = false;
float ScreenShaker::_duration = 0.f;
float ScreenShaker::_intensity = 0.f;
float ScreenShaker::_period = 0.f;
float ScreenShaker::_timer = 0.f;
sf::Vector2f ScreenShaker::_center(0.f, 0.f);

void ScreenShaker::init(sf::Vector2f center)
{
	_center = center;
}

void ScreenShaker::update(float dt, sf::View& camera)
{
	if (_isShaking) {

		_timer += dt;

		if (_timer > _duration) shakeStop();
		else {
			float factor = _timer / _period;
			float angle = factor * (2 * MATH_PI);
			float shakeX = _intensity * sin(angle);
			camera.setCenter(_center + sf::Vector2f(shakeX, 0.f));
		}
	}
	else {
		camera.setCenter(_center);
	}

}

void ScreenShaker::shakeStart(float intensity, float duration, float period)
{
	_intensity = intensity;
	_duration = duration;
	_period = period;
	_isShaking = true;
	_timer = 0.f;
}

void ScreenShaker::shakeStop()
{
	_isShaking = false;
}
