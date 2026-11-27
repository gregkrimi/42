#include "bigint.hpp"
#include <sstream>
bigint::bigint()
:_number("0")
{

}
bigint::bigint(const bigint& other)
:_number(other._number)
{

}
bigint::~bigint()
{

}

bigint::bigint(unsigned int number)
{
	std::stringstream stream;

	stream << number;
	_number = stream.str();
}

bigint& bigint::operator=(const bigint& other)
{
	if (this != &other)
	{
		this->_number = other._number;
	}
	return (*this);
}

std::string	bigint::get_value() const
{
	return (_number);
}

std::ostream&	operator<<(std::ostream& out, const bigint& other)
{
	out << other.get_value();
	return (out);
}

bigint bigint::operator+(const bigint& other) const
{
	bigint result;
	int		i;
	int		j;
	int		carry = 0;
	int		sum = 0;

	result._number.clear();
	i = _number.size();
	j = other._number.size();

	while (i > 0 || j > 0 || carry != 0)
	{
		sum = carry;
		if (i > 0)
		{
			sum += _number[--i] - '0';
		}
		if (j > 0)
		{
			sum += other._number[--j] - '0';
		}
		result._number.insert(result._number.begin(), static_cast<char>(sum % 10) + '0');
		carry = sum / 10;
	}
	return (result);
}

bigint& bigint::operator+=(const bigint& other)
{
	*this = *this + other;
	return (*this);
}

bigint& bigint::operator++()
{
	*this += bigint(1);
	return(*this);
}
bigint bigint::operator++(int)
{
	bigint	old(*this);

	++(*this);
	return (old);
}
bigint bigint::operator<<(unsigned int value) const
{
	bigint	result(*this);
	
	if (result._number != "0")
		result._number.append(value, '0');
	return (result);

}
bigint bigint::operator>>(unsigned int value) const
{
	bigint result(*this);
	unsigned int	i;

	i = static_cast<unsigned int>(_number.size());
	if (value >= i)
	{
		result = bigint(0);
		return (result);
	}
	result._number.erase(i - value);
	return (result);
}
bigint& bigint::operator<<=(unsigned int value)
{
	*this = *this << value;
	return (*this);
}
bigint& bigint::operator>>=(unsigned int value)
{
	*this = *this >> value;
	return (*this);
}
unsigned int bigint::to_unsigned_int() const
{
	std::stringstream stream(_number);
	unsigned int	value = 0;

	stream >> value;
	return (value);
}

bigint& bigint::operator>>=(const bigint& other)
{
	*this = *this >> other.to_unsigned_int();
	return (*this);
}

bool bigint::operator==(const bigint& other) const
{
	return (_number == other._number);
}
bool bigint::operator!=(const bigint& other) const
{
	return (!(*this == other));
}
bool bigint::operator<(const bigint& other) const
{
	if (_number.size() != other._number.size())
		return (_number.size() < other._number.size());
	return (_number < other._number);
}
bool bigint::operator>(const bigint& other) const
{
		if (_number.size() != other._number.size())
		return (_number.size() > other._number.size());
	return (_number > other._number);
}
bool bigint::operator<=(const bigint& other) const
{
	return  (!(*this > other));
}
bool bigint::operator>=(const bigint& other) const
{
	return (!(*this < other));
}