#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <string>
#include <iostream>
#include <sstream>

class bigint
{
	private:
		std::string	_digits;

	public:
		bigint();
		bigint(unsigned int);
		bigint(const bigint& other);
		const std::string	GetDigit() const;
		bigint&	operator=(const bigint& other);

		bigint	operator+(const bigint& other) const;
		bigint&	operator+=(const bigint& other);

		bigint&	operator++();
		bigint	operator++(int);
		
		bigint	operator<<(unsigned int value);
		bigint&	operator<<=(unsigned int value);
		bigint	operator>>(unsigned int value);
		bigint&	operator>>=(unsigned int value);

		bigint	operator<<(const bigint& other);
		bigint&	operator<<=(const bigint& other);
		bigint	operator>>(const bigint& other);
		bigint&	operator>>=(const bigint& other);

		bool	operator==(const bigint& other)const;
		bool	operator!=(const bigint& other)const;
		bool	operator<(const bigint& other)const;
		bool	operator>(const bigint& other)const;
		bool	operator<=(const bigint& other)const;
		bool	operator>=(const bigint& other)const;
};

	std::ostream&	operator<<(std::ostream&, const bigint& other);
	unsigned int	ToUnsignedInt(const bigint& other);
#endif
