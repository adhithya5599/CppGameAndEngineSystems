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

		Point2D operator+=(const Point2D& i_offset);
		Point2D operator-=(const Point2D& i_offset);

		int operator+();
		int operator-();

	private:
		int m_x;
		int m_y;
	};
}

