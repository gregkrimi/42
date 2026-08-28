#include "bigint.hpp"

bigint::bigint():
_digits("0")
{

}
bigint::bigint(const bigint& other):
_digits(other._digits)
{

}
bigint::bigint(unsigned int value)
{
	std::stringstream stream;

	stream << value;
	_digits = stream.str();
}


const std::string	bigint::GetDigit() const
{
	return (_digits);
}

std::ostream&	operator<<(std::ostream& out, const bigint& other)
{
	out << other.GetDigit();
	return (out);
}

bigint	bigint::operator+(const bigint& other) const
{
	unsigned int	i;
	unsigned int	j;
	unsigned int	carry;
	unsigned int	sum;
	bigint			result;

	i = _digits.size();
	j = other._digits.size();
	carry = 0;
	result._digits.clear();

	while (i > 0 || j > 0 || carry > 0)
	{
		sum = carry;

		if (i > 0)
			sum += _digits[--i] - '0';
		if (j > 0)
			sum += other._digits[--j] - '0';
		result._digits.insert(result._digits.begin(), static_cast<char>((sum % 10) + '0'));
		carry = sum / 10;
	}
	return result;
}
bigint&	bigint::operator+=(const bigint& other)
{
	*this = *this + other;
	return (*this); 
}
bigint&	bigint::operator=(const bigint& other)
{
	if (this != &other)
	{
		this->_digits = other._digits;
	}
	return (*this);
}
bigint&	bigint::operator++()
{
	*this = *this + bigint(1);
	return (*this);
}
bigint	bigint::operator++(int)
{
	bigint	old(*this);

	*this = *this + bigint(1);
	return (old);
}
bigint	bigint::operator<<(unsigned int value)
{
	bigint	result(*this);

	if (result._digits != "0")
	{
		result._digits.append(value, '0');
	}
	return (result);

}
bigint&	bigint::operator<<=(unsigned int value)
{
	*this = *this << value;
	return (*this);
}
bigint	bigint::operator>>(unsigned int value)
{
	bigint	result(*this);

	if (value >= result._digits.size())
		result._digits = "0";
	else
	{
		result._digits.erase(result._digits.size() - value);
	}
	return (result);
}
bigint&	bigint::operator>>=(unsigned int value)
{
	*this = *this >> value;
	return (*this);
}
bigint	bigint::operator<<(const bigint& other)
{
	
	return (*this << ToUnsignedInt(other));
}
bigint&	bigint::operator<<=(const bigint& other)
{
	return (*this <<= ToUnsignedInt(other));
}
bigint	bigint::operator>>(const bigint& other)
{
	return (*this >> ToUnsignedInt(other));
}
bigint&	bigint::operator>>=(const bigint& other)
{
	return (*this >>= ToUnsignedInt(other));
}
unsigned int	ToUnsignedInt(const bigint& other)
{
	unsigned int		value;
	std::stringstream	stream;

	value = 0;
	stream << other.GetDigit();
	stream >> value;
	return (value);
}


bool	bigint::operator==(const bigint& other) const
{
	return (_digits == other._digits);
}
bool	bigint::operator!=(const bigint& other) const
{
	return (_digits != other._digits);
}
bool	bigint::operator<(const bigint& other) const
{
	if (_digits.size() == other._digits.size())
		return (_digits < other._digits);
	else
		return (_digits.size() < other._digits.size());
}
bool	bigint::operator>(const bigint& other) const
{
	if (_digits.size() == other._digits.size())
		return (_digits > other._digits);
	else
		return (_digits.size() > other._digits.size());
}
bool	bigint::operator<=(const bigint& other) const
{
	if (_digits.size() == other._digits.size())
		return (_digits <= other._digits);
	else
		return (_digits.size() <= other._digits.size());
}
bool	bigint::operator>=(const bigint& other) const
{
	if (_digits.size() == other._digits.size())
		return (_digits >= other._digits);
	else
		return (_digits.size() >= other._digits.size());
}
