#include "gameMap.h"

void GameMap::create(int w, int h)
{
	*this = {};
	mapData.resize(w * h);

	this->w = w;
	this->h = h;

	for (Block& e : mapData) e = {}; //clear the block data
}

Block& GameMap::getBlockUnsafe(int x, int y)
{
	return mapData[x + y * w];
}

Block* GameMap::getBlockSafe(int x, int y)
{
	if (x < 0 || x >= w || y < 0 || y >= h) return nullptr;
	return &mapData[y * w + x];
}