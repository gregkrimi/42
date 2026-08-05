#include "Fixed.hpp"
#include <iostream>
#include <cmath>

#pragma region Constructeurs et destructeur
Fixed::Fixed(void) : _rawBits(0)
{
	std::cout << "Default constructor called" << std::endl;
}
Fixed::Fixed(const int nbr)
: _rawBits(nbr * (1 << _fractionalBits))
{
    std::cout << "Int constructor called" << std::endl;
}
Fixed::Fixed(const float nbr)
: _rawBits(static_cast<int>(roundf(nbr * (1 << _fractionalBits))))
{
	    std::cout << "Float constructor called" << std::endl;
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
#pragma endregion

#pragma region Operateur affectation
Fixed& Fixed::operator=(const Fixed& other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		_rawBits = other._rawBits;
	return (*this);
}
#pragma endregion

#pragma region Acces aux bits bruts
int	Fixed::getRawBits(void) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return (_rawBits);
}

void	Fixed::setRawBits(const int raw)
{
	_rawBits = raw;
}
#pragma endregion

#pragma region Conversions
float	Fixed::toFloat( void ) const
{
	return (static_cast<float>(_rawBits) / (1 << _fractionalBits));
}
int		Fixed::toInt( void ) const
{
	return (_rawBits / (1 << _fractionalBits));
}
#pragma endregion

#pragma region Operateur de flux
std::ostream& operator<<(std::ostream& output, const Fixed& fixed)
{
	output << fixed.toFloat();
	return (output);
}
#pragma endregion
