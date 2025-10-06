#include "stdafx.h"
#include "RNGComp.h"

xorshiftr128plus_state Randomizer::main_seed = { 11354684, 86534622 };

uint64_t Randomizer::getRandomNumber()
{
	return xorshiftr::xorshiftr128plus(&main_seed);
}