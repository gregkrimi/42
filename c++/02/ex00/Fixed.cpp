#include "Fixed.hpp"
#include <iostream>

#pragma region Forme canonique orthodoxe
Fixed::Fixed(void): _rawBits(0)
{
    std::cout << "Default constructor called" << std::endl;
}

Fixed::~Fixed(void)
{
    std::cout << "Destructor called" << std::endl;
}
Fixed::Fixed(const Fixed& other) : _rawBits(0)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}
Fixed& Fixed::operator=(const Fixed& other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		_rawBits = other.getRawBits();
	return *this;
}
#pragma endregion

#pragma region Acces aux bits bruts
int		Fixed::getRawBits( void ) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return (_rawBits);
}
void	Fixed::setRawBits( int const raw )
{
	_rawBits = raw;
}
#pragma endregion
