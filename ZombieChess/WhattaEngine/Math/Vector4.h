#pragma once

namespace WhattaEngine
{
	class Vector3
	{
	public:
		float m_x, m_y, m_z;
	};
	class Vector4
	{
	public:

		Vector4(const float i_x, const float i_y, const float i_z, const float i_w);
		Vector4(const Vector3& i_other, float i_w = 0.0f);
		Vector4();

		float GetXPosition() const;
		float GetYPosition() const;
		float GetZ() const;
		float GetW() const;

		const void SetXPosition(const float i_x);
		const void SetYPosition(const float i_y);
		const void SetZ(const float i_z);
		const void SetW(const float i_w);
		//void Point2DUnitTest();
		
		Vector4 operator=(const Vector4& i_offset);
		Vector4 operator+=(const Vector4& i_offset);
		Vector4 operator-=(const Vector4& i_offset);
		Vector4 operator*=(const float i_offset);
		Vector4 operator/=(const float i_offset);

		Vector4 operator-(void);

		void Normalize(Vector4& i_other);
		//Vector4 Normalized() const;

		float Length() const;
		float LengthSq() const;

		static const Vector4 Zero;

		//friend Vector4 operator*(const float i_scalar, Vector4& i_point);

	private:
		float m_x, m_y, m_z, m_w;
	};
	
	Vector4 operator+(const Vector4& i_other, const Vector4& i_other_2);
	Vector4 operator-(const Vector4& i_other, const Vector4& i_other_2);
	Vector4 operator*(const Vector4& i_other, const float i_offset);
	Vector4 operator/(const Vector4& i_other, const float i_divisor);
	bool operator==(const Vector4& i_other, const Vector4& i_other_2);
	bool operator!=(const Vector4& i_other, const Vector4& i_other_2);

	float dot(const Vector4& i_other, const Vector4& i_other_2);
}

