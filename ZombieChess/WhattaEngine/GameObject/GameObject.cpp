
#include <stdio.h>
#include <iostream>
#include "GameObject.h"

namespace WhattaEngine
{
	GameObject::GameObject(float i_posX, float i_posY, float i_mass, float i_drag)
		: m_position({ i_posX, i_posY }), m_velocity({ 0.0f, 0.0f }),
		m_acceleration({ 0.0f, 0.0f }),
		m_mass(i_mass), m_drag(i_drag)
	{

	}

	GLib::Point2D GameObject::GetPosition() const
	{
		return m_position;
	}
	
	GLib::Point2D GameObject::GetVelocity() const
	{
		return m_velocity;
	}
	
	void GameObject::SetPosition(const float i_posX, const float i_posY)
	{
		m_position = { i_posX, i_posY };
	}
	
	void GameObject::SetVelocity(const float i_velX, const float i_velY)
	{
		m_velocity = { i_velX, i_velY };
	}
	
	void GameObject::AddForce(const GLib::Point2D& i_force)
	{
		m_acceleration.x += i_force.x / m_mass;
	}
	
	void GameObject::Update(float i_dt)
	{
		GLib::Point2D drag = { -m_drag * m_velocity.x, -m_drag * m_velocity.y };
		AddForce(drag);

		m_velocity.x += m_acceleration.x * i_dt;
		m_position.x += m_velocity.x * i_dt;

		RestAcceleration();
	}
	
	void GameObject::RestAcceleration()
	{
		m_acceleration = { 0.0f, 0.0f };
	}
}

