#ifndef POINT_HPP
#define POINT_HPP

#include "Fixed.hpp"
#include <iostream>


enum where_is_the_point
{
	on_the_line,
	left_side,
	right_side
};

class Point
{
	private:
		Fixed const	_x;
		Fixed const	_y;

	public:
		Point();
		Point(const float x, const float y);
		Point(const Point& other);
		~Point();
		const Point&	operator=(const Point& other);
		const Fixed&		get_point_x() const;
		const Fixed&		get_point_y() const;
		
};
bool bsp( Point const a, Point const b, Point const c, Point const point);
#endif
