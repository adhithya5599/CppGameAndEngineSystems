#pragma once

#include "../Math/Vector4.h"
#include "GLib.h"
#include <string>

namespace WhattaEngine
{
	class GameObject
	{
	public:

		GameObject(float i_posX, float i_posY, float i_mass, float i_drag, std::string i_sprite);
		GameObject(float i_posX, float i_posY, std::string i_sprite);

		Vector4 GetPosition() const;
		Vector4 GetVelocity() const;

		void SetPosition(const float i_posX, const float i_posY);
		void SetVelocity(const float i_velX, const float i_velY);

		void AddForce(const Vector4& i_force);
		void Update(float i_dt);
		void ResetAcceleration();

		std::string GetSpriteData();

	private:
		Vector4 m_position;
		Vector4 m_velocity;
		Vector4 m_acceleration;

		float m_mass;
		float m_drag;

		std::string m_sprite;
	};
}