#include <iostream>
#include "VFXManager.h"
#include "Effects/BulletImpact.h"
#include "Effects/Explosion.h"

void VFXManager::update(float dt) {
	particles.update(dt);
	spawn->update(dt);
	death.update(dt);
	hit.update(dt);
	impact.update(dt);
}

void VFXManager::draw(sf::RenderWindow& window) {
	particles.draw(window);
	spawn->draw(window);
	death.draw(window);
	hit.draw(window);
	impact.draw(window);
}


void VFXManager::playBulletImpact(sf::Vector2f pos, sf::Color color)
{
	impact.start(pos, color);
}

void VFXManager::playExplosion(sf::Vector2f pos, sf::Color color)
{
	death.start(pos, color);
}

void VFXManager::playPlayerHit()
{
	hit.start();
}

void VFXManager::playSpawn(sf::Vector2f pos, sf::Color color) {
	spawn->start(pos, color);
}

bool VFXManager::isBurstFinished() const {
	return spawn->isBurstFinished();
}

float VFXManager::playerScale() const {
	return spawn->playerScale();
}

VFXManager* VFXManager::instance = nullptr;

VFXManager* VFXManager::getManager()
{
	if (instance == nullptr) 
	{
		instance = new VFXManager;
	}
	return instance;
}


VFXManager::VFXManager() 
{

}