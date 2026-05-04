#pragma once

#include "../Math/Point2D.h"
#include "GLib.h"

namespace WhattaEngine
{
	class GameObject
	{
	public:

		GameObject(float i_posX, float i_posY, float i_mass, float i_drag);

		GLib::Point2D GetPosition() const;
		GLib::Point2D GetVelocity() const;

		void SetPosition(const float i_posX, const float i_posY);
		void SetVelocity(const float i_velX, const float i_velY);

		void AddForce(const GLib::Point2D& i_force);
		void Update(float i_dt);
		void RestAcceleration();

	private:
		GLib::Point2D m_position;
		GLib::Point2D m_velocity;
		GLib::Point2D m_acceleration;

		float m_mass;
		float m_drag;
	};
}