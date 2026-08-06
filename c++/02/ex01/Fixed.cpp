#include "Fixed.hpp"
#include <iostream>
#include <cmath>

/*
 * Avec 8 bits fractionnaires, le facteur d'echelle vaut 2^8 = 256.
 * _rawBits stocke valeur_reelle * 256 : un int est multiplie exactement,
 * tandis qu'un float est arrondi vers la valeur representable la plus proche.
 */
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
// Ces conversions annulent le facteur 256 ; toInt perd la partie fractionnaire.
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
// Retourner le flux permet de chainer les insertions : cout << a << b.
std::ostream& operator<<(std::ostream& output, const Fixed& fixed)
{
	output << fixed.toFloat();
	return (output);
}
#pragma endregion
