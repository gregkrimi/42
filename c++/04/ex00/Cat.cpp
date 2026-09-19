#include "Cat.hpp"
#include <iostream>

#pragma region Canonical Form
// Construit la base de l'animal puis fixe son type a Cat.
Cat::Cat()
: Animal()
{
	type = "Cat";
	std::cout << "Cat default constructor called" << std::endl;
}
// Construit l'animal en copiant sa partie heritee.
Cat::Cat(const Cat& other)
: Animal(other)
{
	std::cout << "Cat copy constructor called" << std::endl;
}

// Copie la partie heritee de l'animal en evitant l'auto-affectation.
Cat&	Cat::operator=(const Cat& other)
{
	std::cout << "Cat copy assignment operator called" << std::endl;
	if (this != &other)
	{
		Animal::operator=(other);
	}
	return (*this);
}

// Affiche un message lors de la destruction de Cat, avant celle de sa base.
Cat::~Cat()
{
	std::cout << "Cat destructor called" << std::endl;
}
#pragma endregion

#pragma region Cat Methods
// Affiche le miaulement du chat.
void Cat::makeSound() const
{
	std::cout << "Meow" << std::endl;
}
#pragma endregion
