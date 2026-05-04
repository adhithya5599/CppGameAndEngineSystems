#pragma once

#include "GameObject/GameObject.h"

namespace WhattaEngine
{
	class Collision
	{
		public:
			static bool DetectCrossTimes(float i_Object1Center, float i_Object1Extent, float i_Object2Center, float i_Object2Extent,
				float i_travel, float& o_tEnter, float& o_tExit);

			static bool SweptAABBCollision(const GameObject& i_obj1, const GameObject& i_obj2, float i_dt, float& o_CollisionTime);
	};
}
