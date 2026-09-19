#include "Fixed.hpp"
#include <iostream>

/*
 * Forme canonique orthodoxe : constructeur par defaut, constructeur de copie,
 * operateur d'affectation et destructeur. Le constructeur de copie cree un
 * nouvel objet, tandis que operator= remplace la valeur d'un objet deja cree.
 */
#pragma region Forme canonique orthodoxe
// La liste d'initialisation initialise l'attribut avant l'entree dans le corps.
Fixed::Fixed(void): _rawBits(0)
{
    std::cout << "Default constructor called" << std::endl;
}

// Affiche un message lors de la destruction du nombre a virgule fixe.
Fixed::~Fixed(void)
{
    std::cout << "Destructor called" << std::endl;
}
// Construit un nouveau Fixed en copiant la valeur brute de l'autre objet.
Fixed::Fixed(const Fixed& other) : _rawBits(0)
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}
// Copie la valeur brute de l'autre objet, sauf en cas d'auto-affectation.
Fixed& Fixed::operator=(const Fixed& other)
{
	std::cout << "Copy assignment operator called" << std::endl;
	// Evite l'auto-affectation (a = a). Retourner *this permet a = b = c.
	if (this != &other)
		_rawBits = other.getRawBits();
	return (*this);
}
#pragma endregion

#pragma region Acces aux bits bruts
// Retourne l'entier brut stocke, sans convertir sa valeur.
int		Fixed::getRawBits( void ) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return (_rawBits);
}
// Remplace directement l'entier brut stocke, sans conversion.
void	Fixed::setRawBits( int const raw )
{
	_rawBits = raw;
}
#pragma endregion
