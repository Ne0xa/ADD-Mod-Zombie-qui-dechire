#include "ParticleSystem.h"

Particle& ParticleSystem::emit(sf::Vector2f pos, sf::Vector2f vel, sf::Color color, float size, float sizeSpeed, float life,
	ParticleShape shape, bool glow, float friction) 
{
	Particle p;
	p.pos = pos;
	p.vel = vel;
	p.color = color;
	p.size = size;
	p.sizeSpeed = sizeSpeed;
	return particles.back();
}

bool ParticleSystem::isEmpty() const {
	return particles.empty();
}

void ParticleSystem::clear() {
	particles.clear();
}