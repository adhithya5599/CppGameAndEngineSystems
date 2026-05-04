#pragma once

#include "../Math/Point2D.h"

namespace WhattaEngine
{
	class GameObject
	{
	public:
		GameObject();
		~GameObject();

		void SetName(char* i_name);
		const char* GetName() const;

		void Print() const;
		void DeleteName() const;

		Point2D point2D;
	
	private:
		char* m_name;
	};
}