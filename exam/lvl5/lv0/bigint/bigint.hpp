#ifndef BIGINT_HPP
# define BIGINT_HPP

# include <iostream>
# include <string>

class bigint
{
	private:
		std::string	_digits;

		unsigned int	toUnsignedInt() const;

	public:
		bigint();
		bigint(unsigned int value);
		bigint(const bigint &other);

		bigint	&operator=(const bigint &other);

		const std::string	&getDigits() const;

		bigint	operator+(const bigint &other) const;
		bigint	&operator+=(const bigint &other);

		bigint	&operator++();
		bigint	operator++(int);

		bigint	operator<<(unsigned int shift) const;
		bigint	operator>>(unsigned int shift) const;
		bigint	&operator<<=(unsigned int shift);
		bigint	&operator>>=(unsigned int shift);

		bigint	operator<<(const bigint &shift) const;
		bigint	operator>>(const bigint &shift) const;
		bigint	&operator<<=(const bigint &shift);
		bigint	&operator>>=(const bigint &shift);

		bool	operator==(const bigint &other) const;
		bool	operator!=(const bigint &other) const;
		bool	operator<(const bigint &other) const;
		bool	operator>(const bigint &other) const;
		bool	operator<=(const bigint &other) const;
		bool	operator>=(const bigint &other) const;
};

std::ostream	&operator<<(std::ostream &output, const bigint &value);

#endif
