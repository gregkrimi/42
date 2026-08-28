#ifndef VECT2_HPP
#define VECT2_HPP

#include <iostream>
#include <sstream>

class vect2
{
	private:
		int	_values[2];

	public:
		vect2();
		vect2(const vect2& other);
		vect2(int x, int y);
		vect2& operator=(const vect2& other);

		vect2&	operator++();
		vect2	operator++(int);

		vect2&	operator--();
		vect2	operator--(int);

		vect2	operator+(const vect2& other) const;
		vect2&	operator+=(const vect2& other);

		vect2	operator-(const vect2& other) const;
		vect2&	operator-=(const vect2& other);
		vect2	operator-() const;

		vect2	operator*( int value) const;
		vect2	operator*(const vect2& other) const;
		vect2&	operator*=( int value);

		int&	operator[](unsigned int index);
		const int&	operator[](unsigned int index) const;

		bool	operator==(const vect2& other) const;
		bool	operator!=(const vect2& other) const;
};
	std::ostream& operator<<(std::ostream& out, const vect2& other);
	vect2	operator*(int value, const vect2& other);

#endif