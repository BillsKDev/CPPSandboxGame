#pragma once 
#include <raylib.h>

struct AssetManager
{
	Texture2D dirtTexture = {};

	void loadAll();
};