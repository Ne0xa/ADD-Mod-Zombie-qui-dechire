#include "Death.h"

void playerDeath(ParticleSystem& ps, sf::Vector2f pos, sf::Color playerColor) {

	ps.emit(pos, sf::Vector2f(0, 0), sf::Color::White, 20.f, 350.f, 0.2f, SHAPE_CIRCLE, true);
}