#pragma once
#include <cstdint>

struct Block
{
	enum
	{
		Air = 0,
		Dirt,

		BLOCKS_COUNT,
	};

	std::uint16_t type = 0;
};