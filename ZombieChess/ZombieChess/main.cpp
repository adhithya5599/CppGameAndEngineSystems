#pragma once

#define _CRTDBG_MAP_ALLOC
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <crtdbg.h>
#include <random>

#include "Math/Matrix4.h"
#include "GameObject/GameObject.h"
#include "FrameTime/FrameTime.h"
#include "Renderer/Renderer.h"

#include <assert.h>
#include <stdint.h>
#include <Windows.h>

#include <DirectXColors.h>
#include "GLib.h"

#include "WhattaEngine.h"

#include "json.hpp"
#include "Collision.h"

bool g_isPlayerMovingOnX, g_isPlayerMovingOnY;
int x_direction = 0;
int y_direction = 0;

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
			g_isPlayerMovingOnY = true;
			y_direction = 1;
			break;
		case 0x53:
			g_isPlayerMovingOnY = true;
			y_direction = -1;
			break;
		case 0x44:
			g_isPlayerMovingOnX = true;
			x_direction = 1;
			break;
		case 0x41:
			g_isPlayerMovingOnX = true;
			x_direction = -1;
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
			g_isPlayerMovingOnY = false;
			break;
		case 0x53:
			g_isPlayerMovingOnY = false;
			break;
		case 0x41:
			g_isPlayerMovingOnX = false;
			break;
		case 0x44:
			g_isPlayerMovingOnX = false;
			break;
		default:
			break;
		}
	}
}

int WINAPI wWinMain(HINSTANCE i_hInstance, HINSTANCE i_hPrevInstance, LPWSTR i_lpCmdLine, int i_nCmdShow)
{
	std::srand(time(nullptr));
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distr(-250, 250);

	WhattaEngine::Renderer renderer;
	
	const float screenWidth = 1000.0f;
	const float screenHeight = 760.0f;

	const float left = 0.0f;
	const float right = screenWidth;
	const float top = 0.0f;
	const float bottom = screenHeight;
	bool moveOnX = true;

	// IMPORTANT: first we need to initialize GLib
	bool bSuccess = GLib::Initialize(i_hInstance, i_nCmdShow, "GLibTest", -1, screenWidth, screenHeight, true);

	if (bSuccess)
	{
		// IMPORTANT (if we want keypress info from GLib): Set a callback for notification of key presses
		GLib::SetKeyStateChangeCallback(TestKeyCallback);
		WhattaEngine::TestMatrix4();
		bool bQuit = false;
		
		//WhattaEngine::GameObject playerObject(-180.0f, -100.0f, 1.0f, 0.1f);
		WhattaEngine::GameObject* playerObject = WhattaEngine::CreateActor("..\\Config\\PlayerData.json");
		WhattaEngine::GameObject* enemyObject = WhattaEngine::CreateActor("..\\Config\\EnemyData.json");
		WhattaEngine::GameObject* ballObject = WhattaEngine::CreateActor("..\\Config\\BallData.json");

		// Create a couple of sprites using our own helper routine CreateSprite
		GLib::Sprite* pGoodGuy = renderer.CreateSprite(playerObject->GetSpriteData().c_str());
		GLib::Sprite* pBadGuy = renderer.CreateSprite(enemyObject->GetSpriteData().c_str());
		GLib::Sprite* pBall = renderer.CreateSprite(ballObject->GetSpriteData().c_str(), 156, 163);

		float initalXPosition = ballObject->GetPosition().GetXPosition();
		float initalYPosition = ballObject->GetPosition().GetYPosition();

		int hitCount = 0;

		float ballSpeedX = static_cast<float>(distr(gen));
		float ballSpeedY = static_cast<float>(distr(gen));

		ballObject->SetVelocity(-abs(ballSpeedX), ballSpeedY);

		do
		{
			float dt = WhattaEngine::Calc_LastFrameTime_ms();
			float collTime;
			// IMPORTANT: We need to let GLib do it's thing. 
			GLib::Service(bQuit);

			if (!ballSpeedX || !ballSpeedY)
			{
				ballSpeedX = static_cast<float>(distr(gen));
				ballSpeedY = static_cast<float>(distr(gen));
			}

			if (!bQuit)
			{
				renderer.BeginRendering();
				playerObject->ResetAcceleration();
				const float force = 75.0f;

				if (g_isPlayerMovingOnY)
				{
					playerObject->AddForce(WhattaEngine::Vector4(0.0f, force * y_direction, 0.0f, 0.0f));
				}
				if (g_isPlayerMovingOnX)
				{
					playerObject->AddForce(WhattaEngine::Vector4(force * x_direction, 0.0f, 0.0f, 0.0f));
				}
				playerObject->Update(dt);
				renderer.RenderSprite(*pGoodGuy, playerObject->GetPosition(), 0.0f, 0.0f);
				
				if (pBadGuy)
				{
					enemyObject->SetPosition(enemyObject->GetPosition().GetXPosition(), enemyObject->GetPosition().GetYPosition());
					renderer.RenderSprite(*pBadGuy, enemyObject->GetPosition(), 0.0f, 0.0f);
				}

				if (pBall)
				{
					if (WhattaEngine::Collision::SweptAABBCollision(*ballObject, *playerObject, dt, collTime))
					{
						hitCount++;
						if (hitCount >= 3)
							exit(0);
						ballSpeedX = static_cast<float>(distr(gen));
						ballSpeedY = static_cast<float>(distr(gen));
						ballObject->SetVelocity(-abs(ballSpeedX), ballSpeedY);
						ballObject->SetPosition(initalXPosition, initalYPosition);
						ballObject->Update(dt);
					}
					else
					{
						if (ballObject->GetPosition().GetXPosition() < -(screenWidth / 2))
						{
							ballSpeedX = static_cast<float>(distr(gen));
							ballSpeedY = static_cast<float>(distr(gen));
							ballObject->SetVelocity(-abs(ballSpeedX), ballSpeedY);
							ballObject->SetPosition(initalXPosition, initalYPosition);
						}
						//else if (ballObject->GetPosition().GetXPosition() > (screenWidth) / 2)
						//{
						//	ballObject->SetVelocity(-abs(ballSpeedX), ballSpeedY);
						//	speedFactor++;
						//}
						else if (ballObject->GetPosition().GetYPosition() < -(screenHeight) / 2)
						{
							if (ballSpeedX > 0.0f)
								ballSpeedX = -abs(ballSpeedX);
							ballObject->SetVelocity(ballSpeedX, abs(ballSpeedY));
						}
						else if (ballObject->GetPosition().GetYPosition() > (screenHeight) / 2)
						{
							if (ballSpeedX > 0.0f)
								ballSpeedX = -abs(ballSpeedX);
							ballObject->SetVelocity(ballSpeedX, -abs(ballSpeedY));
						}
						ballObject->Update(dt);
					}
					renderer.RenderSprite(*pBall, ballObject->GetPosition(), 0.0f, 0.0f);
				}

				renderer.EndRendering();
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