#pragma once

#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "Vector4.h"

namespace WhattaEngine
{
	Vector4::Vector4(const float i_x, const float i_y, const float i_z, const float i_w)
		: m_x(i_x), m_y(i_y), m_z(i_z), m_w(i_w)
	{
	}
	
	Vector4::Vector4(const Vector3& i_other, float i_w)
		: m_x(i_other.m_x), m_y(i_other.m_y), m_z(i_other.m_z), m_w(i_w)
	{
	}

	Vector4::Vector4()
		: m_x(0.0f), m_y(0.0f), m_z(0.0f), m_w(0.0f)
	{
	}

	float Vector4::GetXPosition() const
	{
		return m_x;
	}

	float Vector4::GetYPosition() const
	{
		return m_y;
	}

	float Vector4::GetZ() const
	{
		return m_z;
	}

	float Vector4::GetW() const
	{
		return m_w;
	}

	const void Vector4::SetXPosition(const float i_x)
	{
		m_x = i_x;
	}
	const void Vector4::SetYPosition(const float i_y)
	{
		m_y = i_y;
	}

	const void Vector4::SetZ(const float i_z)
	{
		m_z = i_z;
	}

	const void Vector4::SetW(const float i_w)
	{
		m_w = i_w;
	}

	Vector4 Vector4::operator=(const Vector4& i_offset)
	{
		if (this != &i_offset)
		{
			m_x = i_offset.m_x;
			m_y = i_offset.m_y;
			m_z = i_offset.m_z;
			m_w = i_offset.m_w;
		}
		return *this;
	}

	Vector4 Vector4::operator+=(const Vector4& i_offset)
	{
		m_x += i_offset.m_x;
		m_y += i_offset.m_y;
		m_z += i_offset.m_z;
		m_w += i_offset.m_w;
		return *this;
	}
	Vector4 Vector4::operator-=(const Vector4& i_offset)
	{
		m_x -= i_offset.m_x;
		m_y -= i_offset.m_y;
		m_z -= i_offset.m_z;
		m_w -= i_offset.m_w;
		return *this;
	}

	Vector4 Vector4::operator*=(const float i_offset)
	{
		m_x *= i_offset;
		m_y *= i_offset;
		m_z *= i_offset;
		m_w *= i_offset;
		return *this;
	}

	Vector4 Vector4::operator/=(const float i_offset)
	{
		if (i_offset != 0)
		{
			m_x /= i_offset;
			m_y /= i_offset;
			m_z /= i_offset;
			m_w /= i_offset;
		}
		return *this;
	}

	Vector4 Vector4::operator-(void)
	{
		return Vector4(-m_x, -m_y, -m_z, -m_w);
	}

	void Vector4::Normalize(Vector4& i_other)
	{
		float length = Length();
		if (length > 0.0f)
		{
			i_other /= length;
		}
	}

	float Vector4::Length() const
	{
		return sqrt(LengthSq());
	}

	float Vector4::LengthSq() const
	{
		return ((m_x * m_x) + (m_y * m_y) + (m_z * m_z) + (m_w * m_w));
	}

	Vector4 operator+(const Vector4& i_other, const Vector4& i_other_2)
	{
		return Vector4(i_other.GetXPosition() + i_other_2.GetXPosition(), 
			i_other.GetYPosition() + i_other_2.GetYPosition(), 
			i_other.GetZ() + i_other_2.GetZ(), i_other.GetW() + i_other_2.GetW());
	}

	Vector4 operator-(const Vector4& i_other, const Vector4& i_other_2)
	{
		return Vector4(i_other.GetXPosition() - i_other_2.GetXPosition(),
			i_other.GetYPosition() - i_other_2.GetYPosition(),
			i_other.GetZ() - i_other_2.GetZ(), i_other.GetW() - i_other_2.GetW());
	}

	Vector4 operator*(const Vector4& i_other, const float i_offset)
	{
		return Vector4(i_other.GetXPosition() * i_offset, i_other.GetYPosition() * i_offset,
			i_other.GetZ() * i_offset, i_other.GetW() * i_offset);
	}

	Vector4 operator/(const Vector4& i_other, const float i_divisor)
	{
		assert(i_divisor != 0);
		return Vector4(i_other.GetXPosition() / i_divisor, i_other.GetYPosition() / i_divisor,
			i_other.GetZ() / i_divisor, i_other.GetW() / i_divisor);
	}

	bool operator==(const Vector4& i_other, const Vector4& i_other_2)
	{
		return (i_other.GetXPosition() == i_other_2.GetXPosition() && 
			i_other.GetYPosition() == i_other_2.GetYPosition() &&
			i_other.GetZ() == i_other_2.GetZ() && i_other.GetW() == i_other_2.GetW());
	}

	bool operator!=(const Vector4& i_other, const Vector4& i_other_2)
	{
		return !(i_other == i_other_2);
	}

	float dot(const Vector4& i_other, const Vector4& i_other_2)
	{
		return ((i_other.GetXPosition() * i_other_2.GetXPosition()) + 
			(i_other.GetYPosition() * i_other_2.GetYPosition()) + 
			(i_other.GetZ() * i_other_2.GetZ()) + (i_other.GetW() * i_other_2.GetW()));
	}

	/*void Point2D::Point2DUnitTest()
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
	}*/
}