#include "math/Random.hpp"
#include <random>

using namespace Cry;

float Random::GetFloat(const float &min, const float &max) {
	return std::uniform_real_distribution<float>{min,max}(sGenerator);
}

int Random::GetInt(const int &min, const int &max) {
	return std::uniform_int_distribution<int>{min,max}(sGenerator);
}
