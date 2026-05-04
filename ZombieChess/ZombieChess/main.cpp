#pragma once

#define _CRTDBG_MAP_ALLOC
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <crtdbg.h>

#include "Math/Point2D.h"
#include "GameObject/GameObject.h"
#include "FrameTime/FrameTime.h"

#include <assert.h>
#include <stdint.h>
#include <Windows.h>

#include <DirectXColors.h>

#include "GLib.h"

bool g_isPlayerMoving;

class Player : public WhattaEngine::GameObject
{
public:
	
	Player(float i_posX, float i_posY, float i_mass, float i_drag);

	void Movement(const char& key);

	GLib::Point2D GetPosition() const;
	GLib::Point2D GetVelocity() const;

	void SetPosition(const float i_posX, const float i_posY);
	void SetVelocity(const float i_velX, const float i_velY);

	void AddForce(const GLib::Point2D& i_force);
	void Update(float i_dt);
	void RestAcceleration();

private:
	GLib::Point2D m_position;
	GLib::Point2D m_velocity;
	GLib::Point2D m_acceleration;

	float m_mass;
	float m_drag;
};

class Enemy : public WhattaEngine::GameObject
{
public:
	void Movement();
private:
};

Player::Player(float i_posX, float i_posY, float i_mass, float i_drag)
	: m_position({ i_posX, i_posY }), m_velocity({0.0f, 0.0f}), 
	m_acceleration({ 0.0f, 0.0f }),
	m_mass(i_mass), m_drag(i_drag)
{

}

inline void Player::Movement(const char& key)
{
	switch (key)
	{
	case 'W':
		point2D += WhattaEngine::Point2D(0,1);
		break;
	case 'S':
		point2D -= WhattaEngine::Point2D(0,1);
		break;
	case 'D':
		point2D += WhattaEngine::Point2D(1,0);
		break;
	case 'A':
		point2D -= WhattaEngine::Point2D(1,0);
		break;
	case 'Q':
		break;
	case 'U':
		break;
	default:
		printf("Unkown input\n");
		break;
	}
}

GLib::Point2D Player::GetPosition() const
{
	return m_position;
}

GLib::Point2D Player::GetVelocity() const
{
	return m_velocity;
}

void Player::SetPosition(const float i_posX, const float i_posY)
{
	m_position = { i_posX, i_posY };
}

void Player::SetVelocity(const float i_velX, const float i_velY)
{
	m_velocity = { i_velX, i_velY };
}

void Player::AddForce(const GLib::Point2D& i_force)
{
	m_acceleration.x += i_force.x / m_mass;
}

void Player::Update(float i_dt)
{
	GLib::Point2D drag = {-m_drag * m_velocity.x, -m_drag * m_velocity.y};
	AddForce(drag);

	m_velocity.x += m_acceleration.x * i_dt;
	m_position.x += m_velocity.x * i_dt;

	RestAcceleration();
}

void Player::RestAcceleration()
{
	m_acceleration = { 0.0f, 0.0f };
}

inline void Enemy::Movement()
{
	int randNum = rand() % 11;
	if (randNum >= 0 && randNum < 5)
		point2D += WhattaEngine::Point2D(2,0);
	else if (randNum >= 5 && randNum < 10)
		point2D += WhattaEngine::Point2D(0,2);
}

void* LoadFile(const char* i_pFilename, size_t& o_sizeFile);
GLib::Sprite* CreateSprite(const char* i_pFilename);

void TestKeyCallback(unsigned int i_VKeyID, bool bWentDown)
{
#ifdef _DEBUG
	const size_t	lenBuffer = 65;
	char			Buffer[lenBuffer];

	sprintf_s(Buffer, lenBuffer, "VKey 0x%04x went %s\n", i_VKeyID, bWentDown ? "down" : "up");
	OutputDebugStringA(Buffer);
#endif // __DEBUG
	if (bWentDown)
	{
		switch (i_VKeyID)
		{
		case VK_ESCAPE:
			PostQuitMessage(0);
			break;
		case 0x57:
			g_isPlayerMoving = true;
			break;
		default:
			break;
		}
	}
	else if(!bWentDown)
	{
		switch (i_VKeyID)
		{
		case 0x57:
			g_isPlayerMoving = false;
			break;
		default:
			break;
		}
	}
}

int WINAPI wWinMain(HINSTANCE i_hInstance, HINSTANCE i_hPrevInstance, LPWSTR i_lpCmdLine, int i_nCmdShow)
{
	// IMPORTANT: first we need to initialize GLib
	bool bSuccess = GLib::Initialize(i_hInstance, i_nCmdShow, "GLibTest", -1, 800, 600, true);

	if (bSuccess)
	{

		// IMPORTANT (if we want keypress info from GLib): Set a callback for notification of key presses
		GLib::SetKeyStateChangeCallback(TestKeyCallback);

		// Create a couple of sprites using our own helper routine CreateSprite
		GLib::Sprite* pGoodGuy = CreateSprite("..\\data\\GoodGuy.dds");
		GLib::Sprite* pBadGuy = CreateSprite("..\\data\\BadGuy.dds");

		bool bQuit = false;
		Player playerObject(-180.0f, -100.0f, 1.0f, 0.1f);
		do
		{
			float dt = WhattaEngine::Calc_LastFrameTime_ms();
			// IMPORTANT: We need to let GLib do it's thing. 
			GLib::Service(bQuit);

			if (!bQuit)
			{
				// IMPORTANT: Tell GLib that we want to start rendering
				GLib::BeginRendering(DirectX::Colors::Blue);
				// Tell GLib that we want to render some sprites
				GLib::Sprites::BeginRendering();

				playerObject.RestAcceleration();
				const float force = 20.0f;
				if (g_isPlayerMoving)
				{
					playerObject.AddForce({force, 0.0f});
					//static float			moveDist = .01f;
					//static float			moveDir = moveDist;

					//static GLib::Point2D	Offset = { -180.0f, -100.0f };

					//if (Offset.x < -220.0f)
						//moveDir = moveDist;
					//else if (Offset.x > -140.0f)
						//moveDir = -moveDist;

					//Offset.x += moveDir;

					// Tell GLib to render this sprite at our calculated location
				}
				playerObject.Update(dt);
				GLib::Render(*pGoodGuy, playerObject.GetPosition(), 0.0f, 0.0f);
				if (pBadGuy)
				{
					static float			moveDist = .02f;
					static float			moveDir = -moveDist;

					static GLib::Point2D	Offset = { 180.0f, -100.0f };

					if (Offset.x > 200.0f)
						moveDir = -moveDist;
					else if (Offset.x < 160.0f)
						moveDir = moveDist;

					Offset.x += moveDir;

					// Tell GLib to render this sprite at our calculated location
					GLib::Render(*pBadGuy, Offset, 0.0f, 0.0f);
				}

				// Tell GLib we're done rendering sprites
				GLib::Sprites::EndRendering();
				// IMPORTANT: Tell GLib we're done rendering
				GLib::EndRendering();
			}
		} while (bQuit == false);

		if (pGoodGuy)
			GLib::Release(pGoodGuy);
		if (pBadGuy)
			GLib::Release(pBadGuy);

		// IMPORTANT:  Tell GLib to shutdown, releasing resources.
		GLib::Shutdown();
	}

#if defined _DEBUG
	_CrtDumpMemoryLeaks();
#endif // _DEBUG

}

GLib::Sprite* CreateSprite(const char* i_pFilename)
{
	assert(i_pFilename);

	size_t sizeTextureFile = 0;

	// Load the source file (texture data)
	void* pTextureFile = LoadFile(i_pFilename, sizeTextureFile);

	// Ask GLib to create a texture out of the data (assuming it was loaded successfully)
	GLib::Texture* pTexture = pTextureFile ? GLib::CreateTexture(pTextureFile, sizeTextureFile) : nullptr;

	// exit if something didn't work
	// probably need some debug logging in here!!!!
	if (pTextureFile)
		delete[] pTextureFile;

	if (pTexture == nullptr)
		return nullptr;

	unsigned int width = 0;
	unsigned int height = 0;
	unsigned int depth = 0;

	// Get the dimensions of the texture. We'll use this to determine how big it is on screen
	bool result = GLib::GetDimensions(*pTexture, width, height, depth);
	assert(result == true);
	assert((width > 0) && (height > 0));

	// Define the sprite edges
	GLib::SpriteEdges	Edges = { -float(width / 2.0f), float(height), float(width / 2.0f), 0.0f };
	GLib::SpriteUVs	UVs = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f } };
	GLib::RGBA							Color = { 255, 255, 255, 255 };

	// Create the sprite
	GLib::Sprite* pSprite = GLib::CreateSprite(Edges, 0.1f, Color, UVs, pTexture);

	// release our reference on the Texture
	GLib::Release(pTexture);

	return pSprite;
}

void* LoadFile(const char* i_pFilename, size_t& o_sizeFile)
{
	assert(i_pFilename != NULL);

	FILE* pFile = NULL;

	errno_t fopenError = fopen_s(&pFile, i_pFilename, "rb");
	if (fopenError != 0)
		return NULL;

	assert(pFile != NULL);

	int FileIOError = fseek(pFile, 0, SEEK_END);
	assert(FileIOError == 0);

	long FileSize = ftell(pFile);
	assert(FileSize >= 0);

	FileIOError = fseek(pFile, 0, SEEK_SET);
	assert(FileIOError == 0);

	uint8_t* pBuffer = new uint8_t[FileSize];
	assert(pBuffer);

	size_t FileRead = fread(pBuffer, 1, FileSize, pFile);
	assert(FileRead == FileSize);

	fclose(pFile);

	o_sizeFile = FileSize;

	return pBuffer;
}

/*int main()
{
	Player* player = new Player();
	char key;
	int nEnemy;
	srand((unsigned int)time(nullptr));

	// Check all opeartor overloading
	player->point2D.Point2DUnitTest();

	printf("Welcome To Moster Chase!!!\n");
	printf("\nHow many monsters to start with: ");
	std::cin >> nEnemy;

	Enemy* enemy = (Enemy*)malloc(nEnemy * sizeof(Enemy));

	for (int i = 0; i != nEnemy; i++)
	{
		char* tempEnemyName = (char*)malloc(128 * sizeof(char));
		printf("Enter a name of monster %d: ", i);
		std::cin >> tempEnemyName;
		size_t strLength = strlen(tempEnemyName);
		char* enemyName = (char*)realloc(tempEnemyName, (strLength + 1) * sizeof(char));
		int x = rand() % 101 - 50;
		int y = rand() % 101 - 50;
		enemy[i].SetName(enemyName);
		enemy[i].point2D.SetXPosition(x);
		enemy[i].point2D.SetYPosition(y);
	}
	char* tempPlayerName = (char*)malloc(128 * sizeof(char));
	printf("\nEnter a name for the player: ");
	std::cin >> tempPlayerName;
	size_t strLength = strlen(tempPlayerName);
	char* playerName = (char*)realloc(tempPlayerName, (strLength + 1) * sizeof(char));
	player->SetName(playerName);

	printf("\nMonsters:\n");
	for (int i = nEnemy - 1; i != -1; i--)
	{
		enemy[i].Print();
	}
	printf("\nPlayer: ");
	player->Print();
	printf("Press A to move left, D to move right, W to move up, S to move down or Q to quit");
	key = (char)_getch();
	while (toupper(key) != 'Q')
	{
		int newEnemyCount = 0;
		if (key == 'U')
		{
			newEnemyCount++;
			Enemy* newEnemy = (Enemy*)realloc(enemy, (nEnemy + newEnemyCount) * sizeof(Enemy));
			enemy = newEnemy;
			for (int i = nEnemy; i != (nEnemy + newEnemyCount); i++)
			{
				char* enemyName = (char*)malloc(5 * sizeof(char));
				if (enemyName != nullptr)
				{
					strcpy_s(enemyName, 5, "Noob");
				}
				int x = rand() % 101 - 50;
				int y = rand() % 101 - 50;
				if (enemy != nullptr)
				{
					enemy[i].SetName(enemyName);
					enemy[i].point2D.SetXPosition(x);
					enemy[i].point2D.SetYPosition(y);
				}					
			}
			nEnemy += newEnemyCount;
		}
		printf("\n");
		player->Movement((char)toupper(key));
		printf("\nMonsters:\n");
		for (int i = nEnemy - 1; i != -1; i--)
		{
			if (enemy != nullptr)
			{
				enemy[i].Movement();
				enemy[i].Print();
			}
		}
		//Kill enemy
		if (abs(+player->point2D) % 6 == 0 &&
			player->point2D.GetYPosition() > 0 && nEnemy > 0)
		{
			for (int i = 1; i < nEnemy; i++)
			{
				if (enemy != nullptr)
					enemy[i - 1] = enemy[i];
			}
			nEnemy--;
		}
		printf("\nPlayer: ");
		player->Print();
		printf("\nPress A to move left, D to move right, W to move up, S to move down or Q to quit");
		key = (char)_getch();
	}

	//Free the heap memory
	delete player;
	for (int i = 0; i < nEnemy; i++)
	{
		enemy[i].DeleteName();
	}
	free(enemy);

	//_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	//_CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
	//_CrtDumpMemoryLeaks();

	return 0;
}*/