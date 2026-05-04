#pragma once

#include <stdio.h>
#include "Point2D.h"

namespace WhattaEngine
{
	Point2D::Point2D(const int i_x, const int i_y)
	{
		m_x = i_x;
		m_y = i_y;
	}
	Point2D::Point2D()
	{
		m_x = 0;
		m_y = 0;
	}
	int Point2D::GetXPosition() const
	{
		return m_x;
	}
	int Point2D::GetYPosition() const
	{
		return m_y;
	}
	const void Point2D::SetXPosition(const int i_x)
	{
		m_x = i_x;
	}
	const void Point2D::SetYPosition(const int i_y)
	{
		m_y = i_y;
	}

	Point2D Point2D::operator+=(const Point2D& i_offset)
	{
		m_x += i_offset.m_x;
		m_y += i_offset.m_y;
		return *this;
	}
	Point2D Point2D::operator-=(const Point2D& i_offset)
	{
		m_x -= i_offset.m_x;
		m_y -= i_offset.m_y;
		return *this;
	}

	int Point2D::operator+()
	{
		return (m_x + m_y);
	}
	int Point2D::operator-()
	{
		return (m_x - m_y);
	}
}