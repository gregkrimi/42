#include "WrongCat.hpp"
#include <iostream>

#pragma region Canonical Form
// Construit la base de l'animal puis fixe son type a WrongCat.
WrongCat::WrongCat()
: WrongAnimal()
{
	type = "WrongCat";
	std::cout << "WrongCat default constructor called" << std::endl;
}
// Construit l'animal en copiant sa partie heritee.
WrongCat::WrongCat(const WrongCat& other)
: WrongAnimal(other)
{
	std::cout << "WrongCat copy constructor called" << std::endl;
}
// Copie la partie heritee de l'animal en evitant l'auto-affectation.
WrongCat&	WrongCat::operator=(const WrongCat& other)
{
	std::cout << "WrongCat copy assignment operator called" << std::endl;
	if (this != &other)
	{
		WrongAnimal::operator=(other);
	}
	return (*this);
}

// Affiche un message lors de la destruction de WrongCat, avant celle de sa base.
WrongCat::~WrongCat()
{
	std::cout << "WrongCat destructor called" << std::endl;
}
#pragma endregion

#pragma region WrongCat Methods
// Affiche le miaulement de WrongCat lors d'un appel direct a sa methode.
void	WrongCat::makeSound() const
{
	std::cout << "Wrong meow" << std::endl;
}
#pragma endregion
