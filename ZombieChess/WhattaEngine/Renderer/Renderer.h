#pragma once

//#include <DirectXColors.h>
#include "../Math/Vector4.h"
#include "GLib.h"

namespace WhattaEngine
{
	class Renderer
	{
	public:
		void* LoadFile(const char* i_pFilename, size_t& o_sizeFile);
		void BeginRendering();
		void EndRendering();
		GLib::Sprite* CreateSprite(const char* i_pFilename, unsigned int i_height = 0, unsigned int i_width = 0);
		void RenderSprite(const GLib::Sprite& i_sprite, const Vector4& i_location,
			const float i_depth, const float i_zRotRotation);
	};
}