#include "bigint.hpp"



bigint::bigint()
: _value("0")
{
	
}
bigint::bigint(const bigint& other)
: _value(other._value)
{

}
bigint::~bigint()
{

}
bigint&	bigint::operator=(const bigint& other)
{
	if (this != &other)
	{
		_value = other._value;
	}
	return (*this);
}

bigint::bigint(unsigned int value)
{
	std::stringstream stream;

	stream << value;
	_value = stream.str();
}
std::ostream&	operator<<(std::ostream& out, const bigint& other)
{
	out << other.get_value();
	return (out);

}

unsigned int bigint::to_int()const
{
	unsigned int result = 0;
	unsigned int digit;
	unsigned int i = 0;

	digit = _value[i] - '0';
	while (i < _value.size())
	{
		digit = _value[i] - '0';
		if (result > (UINT_MAX - digit) / 10)
			return (0);
		result = result * 10 + digit;
		i++;
	}
	return (result);
}

bigint bigint::operator+(const bigint& other) const
{
	bigint	result;
	size_t	i = _value.size();
	size_t	j = other._value.size();
	int		carry = 0;
	int		sum;

	result._value.clear();
	while (carry != 0 || i > 0 || j > 0)
	{
		sum = carry;
		if (i > 0)
			sum += this->_value[--i] - '0';
		if (j > 0)
			sum += other._value[--j] - '0';
		result._value.insert(result._value.begin(), static_cast<char>((sum % 10) + '0'));
		carry = sum / 10;
	}
	return (result);
}
bigint&	bigint::operator+=(const bigint& other)
{
	*this = *this + other;
	return (*this);	
}

bigint&	bigint::operator++()
{
	*this = *this + bigint(1);
	return (*this);

}

bigint	bigint::operator++(int)
{
	bigint	old = *this;

	++(*this);
	return (old);
}

bigint	bigint::operator<<(unsigned int value) const
{
	bigint	result = *this;

	if (result._value != "0")
		result._value.append(value, '0');
	return (result);
}

bigint	bigint::operator>>(unsigned int value) const
{
	bigint	result = *this;

	if (value >= result._value.size())
		result._value = "0";
	else
	{
		result._value.erase(result._value.size() - value);
	}
	return (result);
}

const std::string bigint::get_value() const
{
	return (this->_value);
}

bigint&	bigint::operator<<=(unsigned int value)
{
	*this = *this << value;
	return (*this);
}
bigint&	bigint::operator>>=(unsigned int value)
{
	*this = *this >> value;
	return (*this);
}

bigint&	bigint::operator>>=(const bigint& other)
{
	std::stringstream stream;
	stream << _value.size();
	std::string size = stream.str();

	if (size.size() < other._value.size() || other._value.size() == size.size() && other._value >= size)
	{
		_value = "0";
		return (*this);
	}
	*this = *this >>= other.to_int();
	return (*this);
}
bool	bigint::operator>(const bigint& other)const
{
	if (this->_value.size() != other._value.size())
		return (this->_value.size() > other._value.size());
	return (this->_value > other._value);
}
bool	bigint::operator>=(const bigint& other)const
{
	return (*this > other || *this == other);
}
bool	bigint::operator<(const bigint& other)const
{
	if (this->_value.size() != other._value.size())
		return (this->_value.size() < other._value.size());
	return (this->_value < other._value);
}

bool	bigint::operator<=(const bigint& other)const
{
	return(!(*this > other));
}
bool	bigint::operator==(const bigint& other)const
{
	return (this->_value == other._value);
}
bool	bigint::operator!=(const bigint& other)const
{
	return (this->_value != other._value);
}