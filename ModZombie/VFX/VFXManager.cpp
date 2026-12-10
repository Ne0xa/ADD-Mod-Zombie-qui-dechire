#include "VFXManager.h"
#include "Effects/MuzzleFlash.h"
#include "Effects/BulletImpact.h"
#include "Effects/Explosion.h"
#include "Effects/Death.h"

void VFXManager::update(float dt) {
	particles.update(dt);
	spawn.update(dt);
}

void VFXManager::draw(sf::RenderWindow& window) {
	particles.draw(window);
	spawn.draw(window);
}

void VFXManager::playSpawn(sf::Vector2f pos, sf::Color color) {
	spawn.start(pos, color);
}

bool VFXManager::PlayerVisible() const {
	return spawn.playerVisible();
}

float VFXManager::playerScale() const {
	return spawn.playerScale();
}