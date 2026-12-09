#include <iostream>
#include "VFXManager.h"
#include "Effects/MuzzleFlash.h"
#include "Effects/BulletImpact.h"
#include "Effects/Explosion.h"

void VFXManager::update(float dt) {
	particles.update(dt);
	spawn.update(dt);
	death.update(dt);
	hit.update(dt);
}

void VFXManager::draw(sf::RenderWindow& window) {
	particles.draw(window);
	spawn.draw(window);
	death.draw(window);
	hit.draw(window);
}

//void VFXManager::playMuzzleFlash(sf::Vector2f pos, sf::Vector2f dir)
//{
//	std::cout << "MuzzleFlash called" << std::endl;
//}
//
//void VFXManager::playBulletImpact(sf::Vector2f pos, sf::Vector2f normal)
//{
//	std::cout << "BulletImpact called" << std::endl;
//}

void VFXManager::playExplosion(sf::Vector2f pos, sf::Color color)
{
	std::cout << "Explosion called" << std::endl;
	death.start(pos, color);
}

void VFXManager::playPlayerHit()
{
	std::cout << "PlayerHit called" << std::endl;
	hit.start();
}

void VFXManager::playSpawn(sf::Vector2f pos, sf::Color color) {
	std::cout << "Spawn called" << std::endl;
	spawn.start(pos, color);
}

bool VFXManager::isBurstFinished() const {
	return spawn.isBurstFinished();
}

float VFXManager::playerScale() const {
	return spawn.playerScale();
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