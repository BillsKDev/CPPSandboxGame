#include <raylib.h>
#include <gameMain.h>
#include <iostream>
#include <assetmanager.h>
#include <gameMap.h>

struct GameData
{
	GameMap gameMap;
}gameData;

AssetManager assetManager;


bool initGame()
{
	assetManager.loadAll();

	gameData.gameMap.create(30, 10);

	gameData.gameMap.getBlockUnsafe(0, 0).type = Block::Dirt;
	gameData.gameMap.getBlockUnsafe(1, 1).type = Block::Dirt;
	gameData.gameMap.getBlockUnsafe(2, 2).type = Block::Dirt;
	gameData.gameMap.getBlockUnsafe(3, 3).type = Block::Dirt;
	gameData.gameMap.getBlockUnsafe(4, 4).type = Block::Dirt;

	return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	float maxDeltaTime = 1.0f / 5.0f;
	if (deltaTime > maxDeltaTime) deltaTime = maxDeltaTime;

	ClearBackground({ 75, 75, 150, 255 });

	for (int y = 0; y < gameData.gameMap.h; y++)
		for (int x = 0; x < gameData.gameMap.w; x++)
		{
			Block& block = gameData.gameMap.getBlockUnsafe(x, y);

			if (block.type != Block::Air)
			{
				float size = 32.0f;
				float posX = x * size;
				float posY = y * size;

				DrawTexturePro(assetManager.dirtTexture, 
					Rectangle{0,0, 
					(float)assetManager.dirtTexture.width,
					(float)assetManager.dirtTexture.height }, 
					{posX, posY, size, size }, 
					{0,0}, 
					0.0f, 
					WHITE);
			}
		}
	return true;
}

void closeGame()
{
	std::cout << "\n\nCLOSED!!!!!!!!!\n\n";
}

void closeLevel()
{
	gameData = {};
}

void loadLevel()
{
	gameData = {};
}
