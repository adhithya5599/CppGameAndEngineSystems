
#include <stdio.h>
#include <iostream>
#include "GameObject.h"

namespace WhattaEngine
{
	void GameObject::SetName(char* i_name)
	{
		m_name = i_name;
	}
	const char* GameObject::GetName() const
	{
		return m_name;
	}
	//int GameObject::GetXPosition() const
	//{
	//	return point2D.;
	//}
	//int GameObject::GetYPosition() const
	//{
	//	return m_y;
	//}
	//const void GameObject::SetXPosition(const int i_x)
	//{
	//	m_x = i_x;
	//}
	//const void GameObject::SetYPosition(const int i_y)
	//{
	//	m_y = i_y;
	//}
	void GameObject::Print() const
	{
		printf("%s is at [  %d, %d]\n", GetName(), point2D.GetXPosition(), point2D.GetYPosition());
	}
	void GameObject::DeleteName() const
	{
		free(m_name);
	}
	GameObject::GameObject()
	{
		m_name = nullptr;
	}
	GameObject::~GameObject()
	{
		delete m_name;
	}
}

