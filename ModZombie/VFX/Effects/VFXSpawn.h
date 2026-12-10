#pragma once
#include "../ParticleSystem.h"

class VFXSpawn
{
public:
	void start(sf::Vector2f position, sf::Color color);

	void update(float dt);
	void draw(sf::RenderWindow& window);

	bool isPlaying() const;

	bool isBurstFinished() const;

	float playerScale() const;

private:
	ParticleSystem particles;
	sf::Vector2f pos;
	sf::Color color = sf::Color(80, 200, 255);
	const float emitDelay = 0.007f;
	float time = 0.f;
	float emitTimer = 0.f;
	float burstTime = 0.6f;
	float totalTime = 0.9f;
	bool playing = false;
	sf::CircleShape ring;
};

