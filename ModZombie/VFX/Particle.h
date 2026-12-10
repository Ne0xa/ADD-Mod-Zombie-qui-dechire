#pragma once
#include <SFML/Graphics.hpp>

//const float PI = 3.14f;

float randomFloat(float a, float b);

enum ParticleShape {
	SHAPE_CIRCLE,
	SHAPE_SQUARE,
	SHAPE_LINE,
	SHAPE_RING
};

struct Particle {
	sf::Vector2f pos;
	sf::Vector2f vel;
	sf::Color color;
	float size;
	float sizeSpeed;
	float life;
	float maxLife;
	float friction;
	float rotate;
	float rotateSpeed;
	ParticleShape shape;
	bool glow;
};
