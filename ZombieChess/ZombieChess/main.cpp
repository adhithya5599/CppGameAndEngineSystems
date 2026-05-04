#pragma once

#define _CRTDBG_MAP_ALLOC
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <crtdbg.h>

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

		do
		{
			float dt = WhattaEngine::Calc_LastFrameTime_ms();
			float collTime;
			// IMPORTANT: We need to let GLib do it's thing. 
			GLib::Service(bQuit);

			if (!bQuit)
			{
				renderer.BeginRendering();
				playerObject->ResetAcceleration();
				const float force = 75.0f;

				if (g_isPlayerMovingOnY)
				{
					playerObject->AddForceY(WhattaEngine::Vector4(0.0f, force * y_direction, 0.0f, 0.0f));
					playerObject->UpdateY(dt);
				}
				if (g_isPlayerMovingOnX)
				{
					playerObject->AddForceX(WhattaEngine::Vector4(force * x_direction, 0.0f, 0.0f, 0.0f));
					playerObject->UpdateX(dt);
				}
				renderer.RenderSprite(*pGoodGuy, playerObject->GetPosition(), 0.0f, 0.0f);
				
				if (pBadGuy)
				{
					enemyObject->SetPosition(enemyObject->GetPosition().GetXPosition(), enemyObject->GetPosition().GetYPosition());
					renderer.RenderSprite(*pBadGuy, enemyObject->GetPosition(), 0.0f, 0.0f);
				}

				if (pBall)
				{
					float moveDir = 0.01f;
					if (WhattaEngine::Collision::SweptAABBCollision(*ballObject, *playerObject, dt, collTime))
					{
						hitCount++;
						if (hitCount >= 3)
							exit(0);
						ballObject->SetPosition(initalXPosition, initalYPosition);
					}
					else
					{
						//if (ballObject->GetPosition().GetXPosition() - ballObject->m_BB.m_extents.GetXPosition() ||
						//	ballObject->GetPosition().GetXPosition() + ballObject->m_BB.m_extents.GetXPosition() >= right)
						//{
						//	ballObject->SetVelocity(ballObject->GetVelocity().GetXPosition() * -1, 
						//		ballObject->GetVelocity().GetYPosition());

						//	if (ballObject->GetPosition().GetXPosition() < left + ballObject->m_BB.m_extents.GetXPosition())
						//		ballObject->SetPosition(left + ballObject->m_BB.m_extents.GetXPosition(),
						//			ballObject->GetPosition().GetYPosition());
						//	else if(ballObject->GetPosition().GetXPosition() > right - ballObject->m_BB.m_extents.GetXPosition())
						//		ballObject->SetPosition(right - ballObject->m_BB.m_extents.GetXPosition(),
						//			ballObject->GetPosition().GetYPosition());
						//}

						if (moveOnX)
						{
							ballObject->SetPosition(ballObject->GetPosition().GetXPosition() - moveDir,
								ballObject->GetPosition().GetYPosition());
						}
						else
						{
							ballObject->SetPosition(ballObject->GetPosition().GetXPosition(),
								ballObject->GetPosition().GetYPosition() - moveDir);
						}
						
						if (abs(ballObject->GetPosition().GetXPosition()) > screenWidth || 
							abs(ballObject->GetPosition().GetYPosition()) > screenHeight)
						{
							if (rand() % 2 == 0)
								moveOnX = false;
							else
								moveOnX = true;
							initalXPosition = rand() % 1000;
							initalYPosition = rand() % 760;
							ballObject->SetPosition(initalXPosition, initalYPosition);
						}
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