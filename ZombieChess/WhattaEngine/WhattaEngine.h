#pragma once

#include <vector>
#include "GameObject/GameObject.h"

namespace WhattaEngine
{
	std::vector<uint8_t> LoadFileToBuffer(const char* i_pFilename);
	GameObject* CreateActor(const char* i_pScriptFilename);
}