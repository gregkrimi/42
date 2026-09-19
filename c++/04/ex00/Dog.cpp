#include "Dog.hpp"
#include <iostream>

#pragma region Canonical Form
// Construit la base de l'animal puis fixe son type a Dog.
Dog::Dog()
: Animal()
{
	type = "Dog";
	std::cout << "Dog default constructor called" << std::endl;
}
// Construit l'animal en copiant sa partie heritee.
Dog::Dog(const Dog& other)
: Animal(other)
{
	std::cout << "Dog copy constructor called" << std::endl;
}
// Copie la partie heritee de l'animal en evitant l'auto-affectation.
Dog&	Dog::operator=(const Dog& other)
{
	std::cout << "Dog copy assignment operator called" << std::endl;
	if (this != &other)
	{
		Animal::operator=(other);
	}
	return (*this);
}

// Affiche un message lors de la destruction de Dog, avant celle de sa base.
Dog::~Dog()
{
	std::cout << "Dog destructor called" << std::endl;
}
#pragma endregion

#pragma region Dog Methods
// Affiche l'aboiement du chien.
void Dog::makeSound() const
{
	std::cout << "Woof" << std::endl;
}
#pragma endregion
