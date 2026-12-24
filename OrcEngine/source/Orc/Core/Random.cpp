#include "Core/Random.hpp"

#include <cstdint>
#include <limits>
#include <random>

namespace orc {

namespace {

struct RandomState
{
	uint32_t seed = std::random_device{}();
	std::mt19937 engine = std::mt19937(seed);
};

// Created on the first call, so that a static initializer in another file can use Random
RandomState& getState()
{
	static RandomState state;
	return state;
}

}

void Random::setSeed(uint32_t seed)
{
	RandomState& state = getState();
	state.seed = seed;
	state.engine.seed(seed);
}

uint32_t Random::getSeed()
{
	return getState().seed;
}

int32_t Random::nextInt()
{
	return nextInt(std::numeric_limits<int32_t>::min(), std::numeric_limits<int32_t>::max());
}

int32_t Random::nextInt(int32_t min, int32_t max)
{
	return std::uniform_int_distribution<int32_t>(min, max)(getState().engine);
}

float Random::nextFloat()
{
	return nextFloat(0.0f, 1.0f);
}

float Random::nextFloat(float min, float max)
{
	return std::uniform_real_distribution<float>(min, max)(getState().engine);
}

double Random::nextDouble()
{
	return nextDouble(0.0, 1.0);
}

double Random::nextDouble(double min, double max)
{
	return std::uniform_real_distribution<double>(min, max)(getState().engine);
}

}
