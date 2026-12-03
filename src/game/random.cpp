#include "random.h"

float getRandomFloat(std::ranlux24_base& rng, float min, float max)
{
	std::uniform_real_distribution<float> dist(min, max);
	return dist(rng);
}

int getRandomInt(std::ranlux24_base& rng, int min, int max)
{
	std::uniform_real_distribution<float> dist(min, max);
	return dist(rng);
}

bool getRandomChance(std::ranlux24_base& rng, float chance, float min, float max)
{
	std::uniform_real_distribution<float> dist(min, max);
	return dist(rng);
}

bool getRandomBool(std::ranlux24_base& rng)
{
	std::uniform_int_distribution<int> dist(0, 1);
	return dist(rng) == 1;
}