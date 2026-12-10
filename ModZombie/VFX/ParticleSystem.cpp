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
	p.life = life;
	p.maxLife = life;
	p.friction = friction;
	p.rotate = 0.f;
	p.rotateSpeed = 0.f;
	p.shape = shape;
	p.glow = glow;
	particles.push_back(p);
	return particles.back();
}

void ParticleSystem::update(float dt) {

	for (int i = particles.size() - 1; i >= 0; i--) {
		Particle& p = particles[i];
		p.life -= dt;

		if (p.life <= 0) {
			particles.erase(particles.begin() + i);
			continue;
		}

		p.pos += p.vel * dt;
		p.vel -= p.vel * p.friction * dt;
		p.size += p.sizeSpeed * dt;

		if (p.size < 0.f) p.size = 0.f;
		p.rotate += p.rotateSpeed * dt;
 	}
}

void ParticleSystem::draw(sf::RenderWindow& window) {
	sf::RenderStates normal = sf::RenderStates::Default;
	sf::RenderStates additive(sf::BlendAdd);

	sf::CircleShape circle;
	sf::RectangleShape rect;

	for (size_t i = 0; i < particles.size(); i++) {
		Particle& p = particles[i];
		if (p.size <= 0.1f) continue;

		sf::Color c = p.color;
		c.a = (p.color.a * p.life / p.maxLife);

		sf::RenderStates states = p.glow ? additive : normal;

		if (p.shape = SHAPE_CIRCLE) {
			circle.setRadius(p.size);
			circle.setOrigin({ p.size, p.size });

			circle.setPosition(p.pos);
			circle.setFillColor(c);

			circle.setOutlineThickness(0.f);
			window.draw(circle, states);
		}
		else if (p.shape = SHAPE_SQUARE) {
			rect.setSize(sf::Vector2(p.size, p.size));
			rect.setOrigin({ p.size / 2.f, p.size / 2.f });
			rect.setPosition(p.pos);
			//rect.setRotation();
			rect.setFillColor(c);
			window.draw(rect, states);
		}
		else if (p.shape = SHAPE_LINE) {
			rect.setSize(sf::Vector2f(p.size, 2.f));
			rect.setOrigin({p.size / 2.f, 1.f});
			rect.setPosition(p.pos);
			rect.setFillColor(c);
			window.draw(rect, states);
		}
		else if (p.shape = SHAPE_RING) {
			circle.setRadius(p.size);
			circle.setOrigin({ p.size, p.size });
			circle.setPosition(p.pos);

			circle.setFillColor(sf::Color::Transparent);
			circle.setOutlineColor(c);

			circle.setOutlineThickness(2.f);
			window.draw(circle, states);
		}
	}

}

bool ParticleSystem::isEmpty() const {
	return particles.empty();
}

void ParticleSystem::clear() {
	particles.clear();
}