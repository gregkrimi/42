#ifndef BIGINT_HPP
	#define BIGINT_HPP

#include <string>
#include <iostream>

class bigint
{
	private:
	std::string	_number;

	public:
	bigint();
	bigint(const bigint& other);
	~bigint();
	bigint& operator=(const bigint& other);

	bigint(unsigned int other);

	std::string	get_value() const;

	bigint operator+(const bigint& other) const;
	bigint& operator+=(const bigint& other);

	bigint& operator++();
	bigint operator++(int);

	bigint operator<<(unsigned int value) const;
	bigint operator>>(unsigned int value) const;
	bigint& operator<<=(unsigned int value);
	bigint& operator>>=(unsigned int value);
	bigint& operator>>=(const bigint& other);

	unsigned int to_unsigned_int() const;

	bool operator==(const bigint& other) const;
	bool operator!=(const bigint& other) const;
	bool operator<(const bigint& other) const;
	bool operator>(const bigint& other) const;
	bool operator<=(const bigint& other) const;
	bool operator>=(const bigint& other) const;
};
	std::ostream& operator<<(std::ostream&, const bigint& other);
#endif