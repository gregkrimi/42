#include "Point.hpp"

#pragma region Constructeur Destructeur and =
Point::Point()
: _x(0), _y(0)
{

}
Point::Point(const float x, const float y)
: _x(x), _y(y)
{

}
Point::Point(const Point& other)
: _x(other._x), _y(other._y)
{

}
Point::~Point()
{

}
const Point&	Point::operator=(const Point& other)
{
	// Ne pas faire "*this = other" ici : cela rappellerait cet operateur
	// en boucle. _x et _y etant const, ils ne peuvent pas etre reaffectes.
	(void)other;
	
	return(*this);
}

#pragma endregion
#pragma region getter
const Fixed&	Point::get_point_x() const
{
	return (this->_x);
}
const Fixed&		Point::get_point_y() const
{
	return (this->_y);
}
#pragma endregion
