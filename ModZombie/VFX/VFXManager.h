#pragma once
#include <SFML/Graphics.hpp>
#include "ParticleSystem.h"
#include "Effects/VFXSpawn.h"
#include "Effects/Explosion.h"
#include "Effects/VFXPlayerHit.h"

class VFXManager
{
public:
	void update(float dt);
	void draw(sf::RenderWindow& window);

	//void playMuzzleFlash(sf::Vector2f pos, sf::Vector2f dir);
	//void playBulletImpact(sf::Vector2f pos, sf::Vector2f normal);
	void playExplosion(sf::Vector2f pos, sf::Color color);
	void playPlayerHit();

	void playSpawn(sf::Vector2f pos, sf::Color color);
	bool isBurstFinished() const;
	float playerScale() const;
	VFXManager();
	static VFXManager* getManager();

private:
	ParticleSystem particles;
	VFXSpawn* spawn = new VFXSpawn;
	Explosion death{ 80.f, 10.f, 0.5f };
	PlayerHit hit{ sf::Vector2f(1920.f, 1080.f), 0.3f };
	static VFXManager* instance;
};

