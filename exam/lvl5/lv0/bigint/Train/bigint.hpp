#ifndef BIGINT_HPP
	#define BIGINT_HPP

#include <string>
#include <iostream>
#include <sstream>
#include <climits>

class bigint
{
	private:
		std::string _value;

	public:
		bigint();
		bigint(const bigint& other);
		~bigint();
		bigint&	operator=(const bigint& other);
		bigint(unsigned int value);

		bigint	operator+(const bigint& other) const;
		bigint&	operator+=(const bigint& other);

		bigint&	operator++();
		bigint	operator++(int);

		bigint	operator<<(unsigned int value) const;
		bigint	operator>>(unsigned int value) const;

		bigint&	operator<<=(unsigned int value);
		bigint&	operator>>=(unsigned int value);

		bigint&	operator>>=(const bigint& other);

		bool	operator>(const bigint& other)const;
		bool	operator>=(const bigint& other)const;
		bool	operator<(const bigint& other)const;
		bool	operator<=(const bigint& other)const;
		bool	operator==(const bigint& other)const;
		bool	operator!=(const bigint& other)const;



		const std::string get_value() const;

		unsigned int to_int()const;

};
	std::ostream&	operator<<(std::ostream& out, const bigint& other);
#endif