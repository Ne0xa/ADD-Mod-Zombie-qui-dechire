#pragma once
#include "../ParticleSystem.h"

class Spawn
{
public:
	void start(sf::Vector2f pos, sf::Color color);

	void update(float dt);
	void draw(sf::RenderWindow& window);

	bool isPlaying() const;

	bool playerVisible() const;

	float playerScale() const;

private:
	void burst();

	ParticleSystem particles;
	sf::Vector2f pos;
	sf::Color color = sf::Color(80, 200, 255);
	float time = 0.f;
	float emitTimer = 0.f;
	float burstTime = 0.6f;
	float totalTime = 0.9f;
	bool burstDone = false;
	bool playing = false;
};

