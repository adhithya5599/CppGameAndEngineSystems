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

class Player : public WhattaEngine::GameObject
{
public:
	void Movement(const char& key);
private:
};

class Enemy : public WhattaEngine::GameObject
{
public:
	void Movement();
private:
};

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

inline void Enemy::Movement()
{
	int randNum = rand() % 11;
	if (randNum >= 0 && randNum < 5)
		point2D += WhattaEngine::Point2D(2,0);
	else if (randNum >= 5 && randNum < 10)
		point2D += WhattaEngine::Point2D(0,2);
}

int main()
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
}