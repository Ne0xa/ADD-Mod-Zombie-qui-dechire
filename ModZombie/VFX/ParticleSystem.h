#pragma once
#include <SFML/Graphics.hpp>
#include "Particle.h"
#include <vector>

class ParticleSystem
{
public:
	Particle& emit(sf::Vector2f pos, sf::Vector2f vel, sf::Color color, float size, float sizeSpeed, float life, 
		ParticleShape shape, bool glow = false, float friction = 0.f);

	void update(float dt);
	void draw(sf::RenderWindow& window);

	bool isEmpty() const;
	void clear();

private:
	std::vector<Particle> particles;
};

