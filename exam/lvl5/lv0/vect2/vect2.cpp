#include "vect2.hpp"

vect2::vect2()
{
	_values[0] = 0;
	_values[1] = 0;
}

vect2::vect2(int x, int y)
{
	_values[0] = x;
	_values[1] = y;
}

vect2::vect2(const vect2 &other)
{
	_values[0] = other._values[0];
	_values[1] = other._values[1];
}

vect2::~vect2()
{
}

vect2 &vect2::operator=(const vect2 &other)
{
	if (this != &other)
	{
		_values[0] = other._values[0];
		_values[1] = other._values[1];
	}
	return (*this);
}

int &vect2::operator[](unsigned int index)
{
	return (_values[index]);
}

const int &vect2::operator[](unsigned int index) const
{
	return (_values[index]);
}

vect2 vect2::operator+(const vect2 &other) const
{
	return (vect2(_values[0] + other._values[0],
			_values[1] + other._values[1]));
}

vect2 vect2::operator-(const vect2 &other) const
{
	return (vect2(_values[0] - other._values[0],
			_values[1] - other._values[1]));
}

vect2 vect2::operator-() const
{
	return (vect2(-_values[0], -_values[1]));
}

vect2 vect2::operator*(int scalar) const
{
	return (vect2(_values[0] * scalar, _values[1] * scalar));
}

vect2 &vect2::operator+=(const vect2 &other)
{
	_values[0] += other._values[0];
	_values[1] += other._values[1];
	return (*this);
}

vect2 &vect2::operator-=(const vect2 &other)
{
	_values[0] -= other._values[0];
	_values[1] -= other._values[1];
	return (*this);
}

vect2 &vect2::operator*=(int scalar)
{
	_values[0] *= scalar;
	_values[1] *= scalar;
	return (*this);
}

vect2 &vect2::operator++()
{
	++_values[0];
	++_values[1];
	return (*this);
}

vect2 vect2::operator++(int)
{
	vect2 old(*this);

	++(*this);
	return (old);
}

vect2 &vect2::operator--()
{
	--_values[0];
	--_values[1];
	return (*this);
}

vect2 vect2::operator--(int)
{
	vect2 old(*this);

	--(*this);
	return (old);
}

bool vect2::operator==(const vect2 &other) const
{
	return (_values[0] == other._values[0]
		&& _values[1] == other._values[1]);
}

bool vect2::operator!=(const vect2 &other) const
{
	return (!(*this == other));
}

vect2 operator*(int scalar, const vect2 &vector)
{
	return (vector * scalar);
}

std::ostream &operator<<(std::ostream &output, const vect2 &vector)
{
	output << "{" << vector[0] << ", " << vector[1] << "}";
	return (output);
}
