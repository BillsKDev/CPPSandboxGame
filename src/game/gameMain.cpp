#include <raylib.h>
#include <gameMain.h>
#include <iostream>
#include <assetmanager.h>
#include <gameMap.h>
#include <helpers.h>
#include <raymath.h>

struct GameData
{
	GameMap gameMap;
	Camera2D camera;
}gameData;

AssetManager assetManager;


bool initGame()
{
	assetManager.loadAll();

	gameData.gameMap.create(30, 30);

	for (int y = 0; y < gameData.gameMap.h; y++)
		for (int x = 0; x < gameData.gameMap.w; x++)
		{
			if (y == 0)
				gameData.gameMap.getBlockUnsafe(x, y).type = Block::grassBlock;


			else
				gameData.gameMap.getBlockUnsafe(x, y).type = Block::pinkStone;
		}


	
	gameData.camera.target = { 0, 0 }; //start the camera at the top left corner of the map
	gameData.camera.rotation = 0.0f;
	gameData.camera.zoom = 100.0f;

	return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	float maxDeltaTime = 1.0f / 5.0f;
	if (deltaTime > maxDeltaTime) deltaTime = maxDeltaTime;

	gameData.camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f }; //keep the camera centered on the screen

	ClearBackground({ 75, 75, 150, 255 });

#pragma region camera movement

	if (IsKeyDown(KEY_A)) gameData.camera.target.x -= 7.0f * deltaTime;
	if (IsKeyDown(KEY_D)) gameData.camera.target.x += 7.0f * deltaTime;
	if (IsKeyDown(KEY_W)) gameData.camera.target.y -= 7.0f * deltaTime;
	if (IsKeyDown(KEY_S)) gameData.camera.target.y += 7.0f * deltaTime;

#pragma endregion

	Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
	int blockX = (int)floor(worldPos.x);
	int blockY = (int)floor(worldPos.y);

	if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
	{
		auto block = gameData.gameMap.getBlockSafe(blockX, blockY);
		if (block) *block = {};
	}
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		auto block = gameData.gameMap.getBlockSafe(blockX, blockY);
		if (block) block->type = Block::gold;
	}


	BeginMode2D(gameData.camera);

	Vector2 topLeftView = GetScreenToWorld2D({ 0, 0 }, gameData.camera);
	Vector2 bottomRightView = GetScreenToWorld2D({ (float)GetScreenWidth(), (float)GetScreenHeight() }, gameData.camera);

	int startXView = (int)floorf(topLeftView.x - 1);
	int endXView = (int)ceilf(bottomRightView.x + 1);
	int startYView = (int)floorf(topLeftView.y - 1);
	int endYView = (int)ceilf(bottomRightView.y + 1);

	startXView = Clamp(startXView, 0, gameData.gameMap.w - 1);
	endXView = Clamp(endXView, 0, gameData.gameMap.w - 1);

	startYView = Clamp(startYView, 0, gameData.gameMap.h - 1);
	endYView = Clamp(endYView, 0, gameData.gameMap.h - 1);


	for (int y = startYView; y <= endYView; y++)
		for (int x = startXView; x <= endXView; x++)
		{
			Block& block = gameData.gameMap.getBlockUnsafe(x, y);

			if (block.type != Block::air)
			{
				DrawTexturePro(assetManager.textures,
					getTextureAtlas(block.type, 0, 32, 32),
					{ (float)x, (float)y, 1.0f, 1.0f },
					{ 0, 0 },
					0.0f,
					WHITE);
			}
		}

	DrawTexturePro(assetManager.frame,
		{ 0, 0, (float)assetManager.frame.width, (float)assetManager.frame.height},
		{(float)blockX, (float)blockY, 1.0f, 1.0f },
		{ 0, 0 },
		0.0f,
		WHITE);

		EndMode2D();
		DrawFPS(10, 10);	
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
