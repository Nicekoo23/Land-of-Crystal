#pragma once

enum PlayType {
	PLAY_ONCE = 0,
	LOOP = 1,
};

struct xorshiftr128plus_state {
	uint64_t s[2]; // seeds


};

struct xorshiftr {
	/* The state must be seeded so that it is not all zero */
	static uint64_t xorshiftr128plus(struct xorshiftr128plus_state* state)
	{
		uint64_t x = state->s[0];
		uint64_t const y = state->s[1];
		state->s[0] = y;
		x ^= x << 23; // shift & xor
		x ^= x >> 17; // shift & xor
		x ^= y; // xor
		state->s[1] = x + y;

		return x;
	}
};

