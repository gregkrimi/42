#include "vect2.hpp"

vect2::vect2() 
{
	_values[0] = 0;
	_values[1] = 0;
}
vect2::vect2(const vect2& other)
{
	_values[0] = other._values[0];
	_values[1] = other._values[1];
}
vect2&	vect2::operator=(const vect2& other)
{
	if (this != &other)
	{
		_values[0] = other._values[0];
		_values[1] = other._values[1];
	}
	return (*this);
}
vect2::~vect2()
{

}
vect2::vect2(int x, int y)
{
	_values[0] = x;
	_values[1] = y;
}

int*	vect2::get_values()
{
	return (_values);
}
const int* vect2::get_values() const
{
	return (_values);
}
std::ostream&	operator<<(std::ostream& out, const vect2& other)
{
	out << "{" << other.get_values()[0] << ", " << other.get_values()[1] << "}";
	return (out);
}

int&	vect2::operator[](unsigned int value)
{
	return (_values[value]);
}
const int& vect2::operator[](unsigned int value) const
{
	return (_values[value]);
}
vect2& vect2::operator++()
{
	_values[0] += 1;
	_values[1] += 1;
	return (*this);
}
vect2	vect2::operator++(int)
{
	vect2	old(*this);

	++(*this);
	return (old);
}

vect2& vect2::operator--()
{
	_values[0] -= 1;
	_values[1] -= 1;
	return (*this);
}
vect2	vect2::operator--(int)
{
	vect2	old(*this);

	--(*this);
	return (old);
}

vect2	vect2::operator+(const vect2& other)const
{
	vect2	result(*this);

	result._values[0] += other._values[0];
	result._values[1] += other._values[1];
	return (result); 
}
vect2&	vect2::operator+=(const vect2& other)
{
	*this = *this + other;
	return (*this);
}

vect2	vect2::operator-(const vect2& other)const
{
	vect2	result(*this);

	result._values[0] -= other._values[0];
	result._values[1] -= other._values[1];
	return (result); 
}
vect2&	vect2::operator-=(const vect2& other)
{
	*this = *this - other;
	return (*this);
}

vect2	vect2::operator*(const vect2& other)const
{
	vect2 result(*this);

	result._values[0] *= other._values[0];
	result._values[1] *= other._values[1];
	return (result);
}

vect2	vect2::operator*(int value)const
{
	vect2 result(*this);

	result._values[0] *= value;
	result._values[1] *= value;
	return (result);
}
vect2	operator*(int value, const vect2& other)
{
	return (other * value);
}
vect2&	vect2::operator*=(int value)
{
	*this = *this * value;
	return (*this);
}
vect2	vect2::operator-()const
{
	vect2	result(*this);
	result *= -1;
	return (result);
}
bool	vect2::operator==(const vect2& other) const
{
	if (_values[0] == other._values[0] && _values[1] == other._values[1])
		return (true);
	return (false);
}
bool	vect2::operator!=(const vect2& other) const
{
	return (!(*this == other));
}