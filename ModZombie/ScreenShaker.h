#pragma once
#include <SFML/Graphics.hpp>

class ScreenShaker
{
public: 
	static void init(sf::Vector2f center);
	static void update(float dt, sf::View& camera);
	static void shakeStart(float intensity, float duration, float period);
	static void shakeStop();

private:
	static constexpr float MATH_PI = 3.14159f;
	static float _intensity;
	static float _duration;
	static float _period;
	static float _timer;
	static bool _isShaking;
	static sf::Vector2f _center;
};

