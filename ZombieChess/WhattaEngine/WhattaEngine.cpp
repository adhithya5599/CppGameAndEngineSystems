#include "WhattaEngine.h"
#include <assert.h>

#include "json.hpp"

namespace WhattaEngine
{
    std::vector<uint8_t> LoadFileToBuffer(const char* i_pFilename)
    {
		assert(i_pFilename != nullptr);

		std::vector<uint8_t> Buffer;

		FILE* pFile = nullptr;

		if (fopen_s(&pFile, i_pFilename, "rb") == 0)
		{
			assert(pFile != nullptr);

			int FileIOError = fseek(pFile, 0, SEEK_END);
			assert(FileIOError == 0);

			long FileSize = ftell(pFile);
			assert(FileSize >= 0);

			FileIOError = fseek(pFile, 0, SEEK_SET);
			assert(FileIOError == 0);

			Buffer.reserve(FileSize);
			Buffer.resize(FileSize);

			size_t FileRead = fread(&Buffer[0], 1, FileSize, pFile);
			assert(FileRead == FileSize);

			fclose(pFile);
		}

		return Buffer;
    }
	
	GameObject* CreateActor(const char* i_pScriptFilename)
	{
		using json = nlohmann::json;
		std::vector<uint8_t> ActorData = LoadFileToBuffer(i_pScriptFilename);
		if (!ActorData.empty())
		{
			json ActorJSON = json::parse(ActorData);
			std::string spriteData;
			if (ActorJSON.contains("render_data"))
			{
				spriteData = ActorJSON["render_data"]["sprite"].get<std::string>();
			}
			
			if (ActorJSON.contains("collision_data"))
				return new GameObject(ActorJSON["startPosition"][0], ActorJSON["startPosition"][1],
					ActorJSON["collision_data"]["mass"], ActorJSON["collision_data"]["drag"], spriteData, 
					ActorJSON["render_data"]["height"], ActorJSON["render_data"]["width"]);
			
			else
				return new GameObject(ActorJSON["startPosition"][0], ActorJSON["startPosition"][1], spriteData);
		}
		return nullptr;
	}
}
