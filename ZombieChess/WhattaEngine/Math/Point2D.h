#pragma once

namespace WhattaEngine
{
	class Point2D
	{
	public:

		Point2D(const int i_x, const int i_y);
		Point2D();

		int GetXPosition() const;
		int GetYPosition() const;

		const void SetXPosition(const int i_x);
		const void SetYPosition(const int i_y);
		void Point2DUnitTest();

		Point2D operator+=(const Point2D& i_offset);
		Point2D operator-=(const Point2D& i_offset);
		Point2D operator*=(const int i_offset);
		Point2D operator/=(const int i_offset);
		Point2D operator+(const Point2D& i_other);
		Point2D operator-(const Point2D& i_other);
		Point2D operator*(const int i_offset);
		Point2D operator/(const int i_divisor);
		bool operator==(const Point2D& i_other);
		bool operator!=(const Point2D& i_other);
		int operator+();
		Point2D operator-();

		friend Point2D operator*(const int i_scalar, Point2D& i_point);

	private:
		int m_x;
		int m_y;
	};
}

