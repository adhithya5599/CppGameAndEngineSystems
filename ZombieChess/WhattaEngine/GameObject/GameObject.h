#pragma once

#include "../Math/Matrix4.h"
#include "GLib.h"
#include <string>

namespace WhattaEngine
{
	struct AABB
	{
		Vector4 m_center;
		Vector4 m_extents;
	};

	class GameObject
	{
	public:
		
		AABB m_BB;

		GameObject(float i_posX, float i_posY, float i_mass, float i_drag, std::string i_sprite, float i_height, float i_width);
		GameObject(float i_posX, float i_posY, std::string i_sprite);

		Vector4 GetPosition() const;
		Vector4 GetVelocity() const;

		Matrix4 GetWorldMatrix() const;

		void SetPosition(const float i_posX, const float i_posY);
		void SetVelocity(const float i_velX, const float i_velY);

		void AddForceX(const Vector4& i_force);
		void AddForceY(const Vector4& i_force);
		void UpdateX(float i_dt);
		void UpdateY(float i_dt);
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