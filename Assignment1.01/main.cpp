//#pragma warning(disable : 4619 4616 4061 4265 4365 4571 4623 4625 4626 4628 4668 4710 4711 4746 4774 4820 4987 5026 5027 5031 5032 5039 5045 5219 5246 5264 26812)

#pragma once

#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <crtdbg.h>

class Player
{
	int m_x, m_y;
	char* m_name;
	
public:
	Player() 
		: m_x{ 0 }, m_y{ 0 }, m_name{ nullptr }
	{}
	~Player()
	{
		delete m_name;
	}
	void Movement(const char& key);
	void Print() const
	{
		printf("\nPlayer\n%s is at [  %d, %d]\n", m_name, m_x, m_y);
	}

	void SetName(char* name)
	{ m_name = name; }
	
	int GetXPosition() const
	{ return m_x; }
	int GetYPosition() const
	{ return m_y;}
};

class Enemy : public Player
{
	int m_x, m_y;
	char* m_name;

public:
	void Init(const int& x, const int& y, char* name);
	void Movement();
	void Print() const
	{
		printf("%s is at [  %d, %d]\n", m_name, m_x, m_y);
	}
	void DeleteName() const;
};

inline void Player::Movement(const char& key)
{
	switch (key)
	{
		case 'W':
			m_y += 1;
			break;
		case 'S':
			m_y -= 1;
			break;
		case 'D':
			m_x += 1;
			break;
		case 'A':
			m_x -= 1;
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

inline void Enemy::Init(const int& x, const int& y, char* name = nullptr)
{
	m_x = x;
	m_y = y;
	m_name = name;
}

inline void Enemy::Movement()
{
	int randNum = rand() % 11;
	if (randNum >= 0 && randNum < 5)
		m_x += 2;
	else if (randNum >= 5 && randNum < 10)
		m_y += 2;
}

void Enemy::DeleteName() const
{
	free(m_name);
}

int main()
{
	Player* player = new Player();
	char key;
	int nEnemy;
	srand((unsigned int)time(nullptr));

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
		char* enemyName = (char*)realloc(tempEnemyName,(strLength+1) * sizeof(char));
		int x = rand() % 101 - 50;
		int y = rand() % 101 - 50;
		enemy[i].Init(x, y, enemyName);
	}
	char* tempPlayerName = (char*)malloc(128 * sizeof(char));
	printf("\nEnter a name for the player: ");
	std::cin >> tempPlayerName;
	size_t strLength = strlen(tempPlayerName);
	char* playerName = (char*)realloc(tempPlayerName, (strLength + 1) * sizeof(char));
	player->SetName(playerName);
	
	printf("\nMonsters:\n");
	for (int i = nEnemy-1; i !=-1; i--)
	{
		enemy[i].Print();
	}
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
				if(enemy != nullptr)
					enemy[i].Init(x, y, enemyName);
			}
			nEnemy += newEnemyCount;
		}
		printf("\n");
		player->Movement((char)toupper(key));
		printf("\nMonsters:\n");
		for (int i = nEnemy  - 1; i != -1; i--)
		{
			if (enemy != nullptr)
			{
				enemy[i].Movement();
				enemy[i].Print();
			}
		}		
		//Kill enemy
		if (abs(player->GetXPosition() + player->GetYPosition()) % 6 == 0 && 
			player->GetYPosition() > 0 && nEnemy>0)
		{
			for (int i = 1; i < nEnemy; i++)
			{
				if(enemy != nullptr)
					enemy[i - 1] = enemy[i];
			}
			nEnemy--;
		}
		player->Print();
		printf("\nPress A to move left, D to move right, W to move up, S to move down or Q to quit") ;
		key = (char)_getch();
	}
	
	delete player;

	//Free memory Manually
	for (int i = 0; i != nEnemy; i++)
	{
		if (enemy != nullptr)
			enemy[i].DeleteName();
	}
	free(enemy);
	return 0;
}