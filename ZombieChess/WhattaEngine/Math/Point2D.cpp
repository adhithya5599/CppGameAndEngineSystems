#pragma once

#include <stdio.h>
#include <assert.h>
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

	Point2D Point2D::operator*=(const int i_offset)
	{
		m_x *= i_offset;
		m_y *= i_offset;
		return *this;
	}

	Point2D Point2D::operator/=(const int i_offset)
	{
		if (i_offset != 0)
		{
			m_x /= i_offset;
			m_y /= i_offset;
		}
		return *this;
	}

	Point2D Point2D::operator+(const Point2D& i_other)
	{
		return Point2D(m_x + i_other.m_x, m_y + i_other.m_y);
	}

	Point2D Point2D::operator-(const Point2D& i_other)
	{
		return Point2D(m_x - i_other.m_x, m_y - i_other.m_y);
	}

	Point2D Point2D::operator*(const int i_offset)
	{
		return Point2D(m_x * i_offset, m_y * i_offset);
	}

	Point2D Point2D::operator/(const int i_divisor)
	{
		if(i_divisor != 0)
			return Point2D(m_x/i_divisor, m_y/i_divisor);
		return *this;
	}

	bool Point2D::operator==(const Point2D& i_other)
	{
		return (m_x == i_other.m_x && m_y==i_other.m_y);
	}

	bool Point2D::operator!=(const Point2D& i_other)
	{
		return (m_x != i_other.m_x || m_y != i_other.m_y);
	}

	int Point2D::operator+()
	{
		return (m_x + m_y);
	}
	Point2D Point2D::operator-()
	{
		return Point2D(-m_x, -m_y);
	}

	Point2D operator*(const int i_scalar, Point2D& i_point)
	{
		return i_point * i_scalar;
	}

	void Point2D::Point2DUnitTest()
	{
		Point2D A(0, 1);
		Point2D B(2, 3);

		// equality
		bool bEqual = A == B;
		assert(bEqual == false);

		bEqual = B == Point2D(2, 3);
		assert(bEqual == true);

		// Inequality
		bool bNotEqual = A != B;
		assert(bNotEqual == true);

		bNotEqual = B != Point2D(2, 3);
		assert(bNotEqual == false);

		// Point2D + Point2D
		Point2D C = A + B;
		assert(C == Point2D(2, 4));

		// Point2D - Point2D
		C = B - A;
		assert(C == Point2D(2, 2));

		// Point2D * int
		C = A * 2;
		assert(C == Point2D(0, 2));

		// Point2D / int
		C = Point2D(6, 4) / 2;
		assert(C == Point2D(3, 2));

		// int * Point2D
		C = 2 * B;
		assert(C == Point2D(4, 6));

		// negate
		C = -B;
		assert(C == Point2D(-2, -3));

		 //Point2D += Point2D
		B += Point2D(2, 1);
		assert(B == Point2D(4, 4));

		 //Point2D -= Point2d
		B -= Point2D(2, 1);
		assert(B == Point2D(2, 3));

		// Point2D *= int
		B *= 2;
		assert(B == Point2D(4, 6));

		// Point2D /= int
		B /= 2;
		assert(B == Point2D(2, 3));
	}
}