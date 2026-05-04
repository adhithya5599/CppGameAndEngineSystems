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

bool g_isPlayerMoving;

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
	WhattaEngine::Renderer renderer;
	
	// IMPORTANT: first we need to initialize GLib
	bool bSuccess = GLib::Initialize(i_hInstance, i_nCmdShow, "GLibTest", -1, 800, 600, true);

	if (bSuccess)
	{
		// IMPORTANT (if we want keypress info from GLib): Set a callback for notification of key presses
		GLib::SetKeyStateChangeCallback(TestKeyCallback);
		WhattaEngine::TestMatrix4();
		bool bQuit = false;
		
		//WhattaEngine::GameObject playerObject(-180.0f, -100.0f, 1.0f, 0.1f);
		WhattaEngine::GameObject* playerObject = WhattaEngine::CreateActor("..\\Config\\PlayerData.json");
		WhattaEngine::GameObject* enemyObject = WhattaEngine::CreateActor("..\\Config\\EnemyData.json");
		
		// Create a couple of sprites using our own helper routine CreateSprite
		GLib::Sprite* pGoodGuy = renderer.CreateSprite(playerObject->GetSpriteData().c_str());
		GLib::Sprite* pBadGuy = renderer.CreateSprite(enemyObject->GetSpriteData().c_str());

		do
		{
			float dt = WhattaEngine::Calc_LastFrameTime_ms();
			// IMPORTANT: We need to let GLib do it's thing. 
			GLib::Service(bQuit);

			if (!bQuit)
			{
				renderer.BeginRendering();
				playerObject->ResetAcceleration();
				const float force = 50.0f;
				
				if (g_isPlayerMoving)
				{
					playerObject->AddForce(WhattaEngine::Vector4(force, 0.0f, 0.0f, 0.0f));
				}
				
				playerObject->Update(dt);
				renderer.RenderSprite(*pGoodGuy, playerObject->GetPosition(), 0.0f, 0.0f);
				
				if (pBadGuy)
				{
					static float			moveDist = .02f;
					static float			moveDir = -moveDist;

					if (enemyObject->GetPosition().GetXPosition() > 200.0f)
						moveDir = -moveDist;
					else if (enemyObject->GetPosition().GetXPosition() < 160.0f)
						moveDir = moveDist;

					enemyObject->SetPosition(enemyObject->GetPosition().GetXPosition() + moveDir, enemyObject->GetPosition().GetYPosition());

					// Tell GLib to render this sprite at our calculated location
					renderer.RenderSprite(*pBadGuy, enemyObject->GetPosition(), 0.0f, 0.0f);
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