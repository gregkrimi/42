#include "Fixed.hpp"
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

Fixed::Fixed(const Fixed& other) : _rawBits(0)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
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
float	Fixed::toFloat(void) const
{
	return (static_cast<float>(_rawBits) / (1 << _fractionalBits));
}

int	Fixed::toInt(void) const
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

#pragma region Calcul
// Additionner/soustraire les raw bits fonctionne car les deux valeurs ont la meme echelle.
Fixed	Fixed::operator+(const Fixed& other) const
{
	Fixed	result;

	result._rawBits = this->_rawBits + other._rawBits;
	return (result);
}

Fixed	Fixed::operator-(const Fixed& other) const
{
	Fixed	result;

	result._rawBits = this->_rawBits - other._rawBits;
	return (result);
}

/*
 * _rawBits does not directly contain the real value:
 * it contains the value multiplied by 2^8, which is 256.
 *
 * Example:
 * Fixed(2) -> _rawBits = 512
 * Fixed(3) -> _rawBits = 768
 * The result of 2 * 3 must have _rawBits = 6 * 256 = 1536.
 *
 * toFloat() * other.toFloat() produces the real value 6.
 * Do not store this 6 directly in _rawBits, because a raw value of 6
 * represents 6 / 256. Convert 6 back to a fixed-point number using the
 * Fixed(float) constructor, which applies the factor of 256.
 */
Fixed	Fixed::operator*(const Fixed& other) const
{
	float	multiplication;

	multiplication = this->toFloat() * other.toFloat();
	return (Fixed(multiplication));
}

Fixed	Fixed::operator/(const Fixed& other) const
{
	if (other._rawBits == 0)
	{
		std::cout << "ERROR : Cannot divide by 0" << std::endl;
		return (Fixed(0));
	}
	float	divide;

	divide = this->toFloat() / other.toFloat();
	return (Fixed(divide));
}
#pragma endregion

#pragma region Comparaison
// Meme echelle pour tous les Fixed : comparer les raw bits compare les valeurs reelles.
bool	Fixed::operator<(const Fixed& other) const
{
	if (this->_rawBits < other._rawBits)
		return (true);
	return (false);
}

bool Fixed::operator<=(const Fixed& other) const
{
	if (this->_rawBits <= other._rawBits)
		return (true);
	return (false);
}

bool Fixed::operator>(const Fixed& other) const
{
	if (this->_rawBits > other._rawBits)
		return (true);
	return (false);
}

bool Fixed::operator>=(const Fixed& other) const
{
	if (this->_rawBits >= other._rawBits)
		return (true);
	return (false);
}

bool	Fixed::operator!=(const Fixed& other) const
{
	if (this->_rawBits != other._rawBits)
		return (true);
	return (false);
}

bool Fixed::operator==(const Fixed& other) const
{
	if (this->_rawBits == other._rawBits)
		return (true);
	return (false);
}
#pragma endregion

#pragma region incrementations et decrementations
/*
 * Prefixe (++a) : modifie puis retourne l'objet par reference.
 * Postfixe (a++) : le parametre int distingue la surcharge et une copie de
 * l'ancienne valeur est retournee. Un raw bit vaut l'epsilon 1 / 256.
 */
Fixed&	Fixed::operator++()
{
	this->_rawBits++;
	return(*this);
}

Fixed	Fixed::operator++(int)
{
	Fixed	old_value;

	old_value = *this;
	this->_rawBits++;
	return(old_value);
}
Fixed&	Fixed::operator--()
{
	this->_rawBits--;
	return(*this);	
}

Fixed	Fixed::operator--(int)
{
	Fixed old_value;

	old_value = *this;
	this->_rawBits--;
	return(old_value);
}
#pragma endregion

#pragma region min and max
/*
 * min/max sont static : appel avec Fixed::min(...) sans objet particulier.
 * Les references evitent une copie ; la surcharge const garantit qu'un objet
 * const ne pourra pas devenir modifiable a travers la reference retournee.
 */
const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
	if (a < b)
		return (a);
	return (b);
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
	if (a > b)
		return (a);
	return (b);
}
Fixed&	Fixed::min(Fixed& a, Fixed& b)
{
	if (a < b)
		return (a);
	return (b);
}
Fixed&	Fixed::max(Fixed& a, Fixed& b)
{
	if (a > b)
		return (a);
	return (b);
}
#pragma endregion
