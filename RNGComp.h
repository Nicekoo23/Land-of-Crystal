#pragma once

class Randomizer {
private:
	static xorshiftr128plus_state main_seed;
public:
	[[nodiscard]] static uint64_t getRandomNumber();
};