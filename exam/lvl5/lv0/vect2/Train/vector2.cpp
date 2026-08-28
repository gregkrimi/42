#include "vect2.hpp"

#pragma region Canonique 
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
vect2::vect2(const vect2& other)
{
	_values[0] = other._values[0];
	_values[1] = other._values[1];
}
vect2& vect2::operator=(const vect2& other)
{
	if (this != &other)
	{
		this->_values[0] = other._values[0];
		this->_values[1] = other._values[1];
	}
	return (*this);
}
#pragma endregion

vect2&	vect2::operator++()
{
	_values[0] = _values[0] + 1;
	_values[1] = _values[1] + 1;
	return (*this);
}
vect2	vect2::operator++(int)
{
	vect2	result(*this);

	_values[0] = _values[0] + 1;
	_values[1] = _values[1] + 1;
	return (result);

}
vect2&	vect2::operator--()
{
	_values[0] = _values[0] - 1;
	_values[1] = _values[1] - 1;
	return (*this);
}
vect2	vect2::operator--(int)
{
	vect2	result(*this);

	_values[0] = _values[0] - 1;
	_values[1] = _values[1] - 1;
	return (result);
}

vect2	vect2::operator+(const vect2& other) const
{
	vect2	result(*this);

	result._values[0] = result._values[0] + other._values[0];
	result._values[1] = result._values[1] + other._values[1];
	return (result);
}
vect2&	vect2::operator+=(const vect2& other)
{
	*this = *this + other;
	return (*this);
}

vect2	vect2::operator-(const vect2& other) const
{
	vect2	result(*this);

	result._values[0] = result._values[0] - other._values[0];
	result._values[1] = result._values[1] - other._values[1];
	return (result);
}
vect2&	vect2::operator-=(const vect2& other)
{
	*this = *this - other;
	return (*this);
}
vect2	vect2::operator-() const
{
	vect2 result(*this);

	result._values[0] = -result._values[0];
	result._values[1] = -result._values[1];
	return(result);
}

vect2	vect2::operator*(const vect2& other) const
{
	vect2 result(*this);

	result._values[0] = result._values[0] * other._values[0];
	result._values[1] = result._values[1] * other._values[1];
	return (result);

}

vect2	vect2::operator*(int value) const
{
	vect2 result(*this);

	result._values[0] = result._values[0] * value;
	result._values[1] = result._values[1] * value;
	return (result);

}

vect2&	vect2::operator*=(int value)
{
	*this = *this * value;
	return (*this);
}

vect2	operator*(int value, const vect2& other)
{
	return (other * value);
}

std::ostream& operator<<(std::ostream& out, const vect2& other)
{
	out << "{" << other[0] << "," << other[1] << "}";
	return (out);
}

const int&	vect2::operator[](unsigned int index) const
{
	return (_values[index]);
}

int&	vect2::operator[](unsigned int index)
{
	return (_values[index]);
}

bool	vect2::operator==(const vect2& other) const
{
	return (_values[0] == other._values[0] && _values[1] == other._values[1]);
}
bool	vect2::operator!=(const vect2& other) const
{
	return (!(*this == other));
}