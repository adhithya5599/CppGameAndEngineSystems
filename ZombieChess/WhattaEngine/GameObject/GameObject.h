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
		
		//int GetXPosition() const;
		//int GetYPosition() const;

		//const void SetXPosition(const int i_x);
		//const void SetYPosition(const int i_y);

		void Print() const;
		void DeleteName() const;

		Point2D point2D;
	
	private:
		//int m_x;
		//int m_y;
		char* m_name;
	};
}