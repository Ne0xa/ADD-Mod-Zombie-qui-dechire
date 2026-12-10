#include "Particle.h"
#include <cstdlib>

float randomFloat(float a, float b) {
	return a + (b - a) * (std::rand() / (float)RAND_MAX);
}