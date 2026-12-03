#pragma once
#include <SFML/Graphics.hpp>
#include "ParticleSystem.h"
#include "Effects/Spawn.h"

class VFXManager
{
public:
	void update(float dt);
	void draw(sf::RenderWindow& window);

	void playMuzzleFlash(sf::Vector2f pos, sf::Vector2f dir);
	void playBulletImpact(sf::Vector2f pos, sf::Vector2f normal);
	void playExplosion(sf::Vector2f pos, sf::Color color);
	void playPlayerDeath(sf::Vector2f pos, sf::Color color);

	void playSpawn(sf::Vector2f pos, sf::Color color);
	bool PlayerVisible() const;
	float playerScale() const;

private:
	ParticleSystem particles;
	Spawn spawn;

};

