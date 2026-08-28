#include "bigint.hpp"

#include <sstream>

bigint::bigint() : _digits("0")
{
}

bigint::bigint(unsigned int value)
{
	std::stringstream stream;

	stream << value;
	_digits = stream.str();
}

bigint::bigint(const bigint &other) : _digits(other._digits)
{
}

bigint &bigint::operator=(const bigint &other)
{
	if (this != &other)
		_digits = other._digits;
	return (*this);
}

const std::string &bigint::getDigits() const
{
	return (_digits);
}

bigint bigint::operator+(const bigint &other) const
{
	bigint				result;
	std::string::size_type	i;
	std::string::size_type	j;
	int					carry;

	result._digits.clear();
	i = _digits.size();
	j = other._digits.size();
	carry = 0;
	while (i > 0 || j > 0 || carry != 0)
	{
		int sum = carry;

		if (i > 0)
			sum += _digits[--i] - '0';
		if (j > 0)
			sum += other._digits[--j] - '0';
		result._digits.insert(result._digits.begin(),
			static_cast<char>((sum % 10) + '0'));
		carry = sum / 10;
	}
	return (result);
}

bigint &bigint::operator+=(const bigint &other)
{
	*this = *this + other;
	return (*this);
}

bigint &bigint::operator++()
{
	*this += bigint(1);
	return (*this);
}

bigint bigint::operator++(int)
{
	bigint old(*this);

	++(*this);
	return (old);
}

bigint bigint::operator<<(unsigned int shift) const
{
	bigint result(*this);

	if (result._digits != "0")
		result._digits.append(shift, '0');
	return (result);
}

bigint bigint::operator>>(unsigned int shift) const
{
	bigint result(*this);

	if (shift >= result._digits.size())
		result._digits = "0";
	else
		result._digits.erase(result._digits.size() - shift);
	return (result);
}

bigint &bigint::operator<<=(unsigned int shift)
{
	*this = *this << shift;
	return (*this);
}

bigint &bigint::operator>>=(unsigned int shift)
{
	*this = *this >> shift;
	return (*this);
}

unsigned int bigint::toUnsignedInt() const
{
	std::stringstream stream(_digits);
	unsigned int value;

	value = 0;
	stream >> value;
	return (value);
}

bigint bigint::operator<<(const bigint &shift) const
{
	return (*this << shift.toUnsignedInt());
}

bigint bigint::operator>>(const bigint &shift) const
{
	return (*this >> shift.toUnsignedInt());
}

bigint &bigint::operator<<=(const bigint &shift)
{
	*this = *this << shift;
	return (*this);
}

bigint &bigint::operator>>=(const bigint &shift)
{
	*this = *this >> shift;
	return (*this);
}

bool bigint::operator==(const bigint &other) const
{
	return (_digits == other._digits);
}

bool bigint::operator!=(const bigint &other) const
{
	return (!(*this == other));
}

bool bigint::operator<(const bigint &other) const
{
	if (_digits.size() != other._digits.size())
		return (_digits.size() < other._digits.size());
	return (_digits < other._digits);
}

bool bigint::operator>(const bigint &other) const
{
	return (other < *this);
}

bool bigint::operator<=(const bigint &other) const
{
	return (!(*this > other));
}

bool bigint::operator>=(const bigint &other) const
{
	return (!(*this < other));
}

std::ostream &operator<<(std::ostream &output, const bigint &value)
{
	output << value.getDigits();
	return (output);
}
