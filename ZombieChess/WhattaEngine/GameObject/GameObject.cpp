
#include <stdio.h>
#include <iostream>
#include "GameObject.h"

namespace WhattaEngine
{
	GameObject::GameObject(float i_posX, float i_posY, float i_mass, float i_drag, std::string i_sprite,
		float i_height, float i_width)
		: m_mass(i_mass), m_drag(i_drag), m_sprite(i_sprite), m_position(Vector4(i_posX, i_posY, 0.0f, 1.0f)),
		m_BB({ Vector4(0.0f, i_height / 2.0f, 0.0f, 0.0f), Vector4(i_width / 2.0f, i_height / 2.0f, 0.0f, 0.0f) })
	{
	}

	GameObject::GameObject(float i_posX, float i_posY, std::string i_sprite)
		: m_mass(0.0f), m_drag(0.0f), m_sprite(i_sprite)
	{
		m_position.SetXPosition(i_posX);
		m_position.SetYPosition(i_posY);
	}

	Vector4 GameObject::GetPosition() const
	{
		return m_position;
	}
	
	Vector4 GameObject::GetVelocity() const
	{
		return m_velocity;
	}

	Matrix4 GameObject::GetWorldMatrix() const
	{
		return Matrix4::CreateTranslationCV(m_position.GetXPosition(), m_position.GetYPosition(), 0.0f);
	}
	
	void GameObject::SetPosition(const float i_posX, const float i_posY)
	{
		//m_position = { i_posX, i_posY };
		m_position.SetXPosition(i_posX);
		m_position.SetYPosition(i_posY);
	}
	
	void GameObject::SetVelocity(const float i_velX, const float i_velY)
	{
		//m_velocity = { i_velX, i_velY };
		m_velocity.SetXPosition(i_velX);
		m_velocity.SetYPosition(i_velY);
	}
	
	void GameObject::AddForceX(const Vector4& i_force)
	{
		m_acceleration.SetXPosition(m_acceleration.GetXPosition() + i_force.GetXPosition() / m_mass);
		//m_acceleration.x += i_force.x / m_mass;
	}

	void GameObject::AddForceY(const Vector4& i_force)
	{
		m_acceleration.SetYPosition(m_acceleration.GetYPosition() + i_force.GetYPosition() / m_mass);
	}
	
	void GameObject::UpdateX(float i_dt)
	{
		//Point2D drag = { -m_drag * m_velocity.x, -m_drag * m_velocity.y };
		AddForceX(Vector4(-m_drag * m_velocity.GetXPosition(), -m_drag * m_velocity.GetYPosition(), 0.0f, 0.0f));

		//m_velocity.x += m_acceleration.x * i_dt;
		m_velocity.SetXPosition(m_velocity.GetXPosition() + m_acceleration.GetXPosition() * i_dt);
		//m_position.x += m_velocity.x * i_dt;
		m_position.SetXPosition(m_position.GetXPosition() + m_velocity.GetXPosition() * i_dt);

		ResetAcceleration();
	}

	void GameObject::UpdateY(float i_dt)
	{
		//Point2D drag = { -m_drag * m_velocity.x, -m_drag * m_velocity.y };
		AddForceY(Vector4(-m_drag * m_velocity.GetXPosition(), -m_drag * m_velocity.GetYPosition(), 0.0f, 0.0f));

		//m_velocity.x += m_acceleration.x * i_dt;
		m_velocity.SetYPosition(m_velocity.GetYPosition() + m_acceleration.GetYPosition() * i_dt);
		//m_position.x += m_velocity.x * i_dt;
		m_position.SetYPosition(m_position.GetYPosition() + m_velocity.GetYPosition() * i_dt);

		ResetAcceleration();
	}
	
	void GameObject::ResetAcceleration()
	{
		m_acceleration.SetXPosition(0.0f);
		m_acceleration.SetYPosition(0.0f);
	}
	std::string GameObject::GetSpriteData()
	{
		return m_sprite;
	}
}

