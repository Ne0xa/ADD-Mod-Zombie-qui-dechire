#pragma once
#include <SFML/Graphics.hpp>
#include "ParticleSystem.h"
#include "Effects/VFXSpawn.h"
#include "Effects/Explosion.h"
#include "Effects/VFXPlayerHit.h"
#include "Effects/BulletImpact.h"

class VFXManager
{
public:
	void update(float dt);
	void draw(sf::RenderWindow& window);

	void playBulletImpact(sf::Vector2f pos, sf::Color color);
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
	BulletImpact impact{ 40.f, 5.f, 0.3f };
	PlayerHit hit{ sf::Vector2f(1280.f, 720.f), 0.3f };
	PlayerHit hit{ sf::Vector2f(1920.f, 1080.f), 0.3f };
	static VFXManager* instance;
};

