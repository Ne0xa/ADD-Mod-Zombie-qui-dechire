#include "VFXSpawn.h"

void VFXSpawn::start(sf::Vector2f position, sf::Color color)
{
	pos = position;
	this->color = color;
	time = 0.f;
	emitTimer = 0.f;
	playing = true;
	particles.clear();
}

void VFXSpawn::update(float dt)
{
	particles.update(dt);
	if (!playing) return;

	time += dt;

	if (time < burstTime) {
		emitTimer += dt;
		while (emitTimer > emitDelay) {
			emitTimer -= emitDelay;
			float angle = randomFloat(0.f, 360.f);
			float dist = randomFloat(50.f, 95.f);
			float life = randomFloat(0.25f, 0.45f);
			sf::Vector2f vel(250.0f, sf::degrees(angle));
			particles.emit(pos, vel, color, 10.f, 5.f, life, SHAPE_CIRCLE, false);
		}
	}

	if (time >= totalTime && particles.isEmpty()) {
		playing = false;
	}

	if (playing && time < burstTime) {
		float t = time / burstTime;
		float r = 95.f * (1 - t);

		ring.setRadius(r);
		ring.setOrigin({ r, r });
		ring.setPosition(pos);
		ring.setFillColor(sf::Color::Transparent);
		ring.setOutlineThickness(2.f);
		ring.setOutlineColor(sf::Color(color.r, color.g, color.b, (60 + 195 * t)));
	}
}

void VFXSpawn::draw(sf::RenderWindow& window)
{
	if (playing && time < burstTime) {
		window.draw(ring, sf::RenderStates(sf::BlendAdd));
	}
	particles.draw(window);
}

bool VFXSpawn::isPlaying() const
{
	return playing;
}

bool VFXSpawn::isBurstFinished() const
{
	return time >= burstTime;
}

float VFXSpawn::playerScale() const
{
	if (time > totalTime) return 1.f;
	if (time < burstTime) return 0;
	float t = (time - burstTime) / (totalTime - burstTime);
	return t;
}
