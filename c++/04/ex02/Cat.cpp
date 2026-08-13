#include "Cat.hpp"
#include <iostream>

#pragma region Canonical Form
Cat::Cat()
: Animal(), brain(new Brain())
{
	type = "Cat";
	std::cout << "Cat default constructor called" << std::endl;
}
Cat::Cat(const Cat& other)
: Animal(other), brain(new Brain(*other.brain))
{
	// Copie profonde : nouveau Brain, memes idees, adresses differentes.
	std::cout << "Cat copy constructor called" << std::endl;
}

Cat&	Cat::operator=(const Cat& other)
{
	std::cout << "Cat copy assignment operator called" << std::endl;
	if (this != &other)
	{
		// Le Brain existe deja : on copie son contenu, pas son adresse.
		*brain = *other.brain;
		Animal::operator=(other);
	}
	return (*this);
}

Cat::~Cat()
{
	std::cout << "Cat destructor called" << std::endl;
	// Cat est proprietaire du Brain cree avec new.
	delete brain;
}
#pragma endregion

#pragma region Cat Methods
void Cat::makeSound() const
{
	std::cout << "Meow" << std::endl;
}
Brain&	Cat::GetBrain()
{
	return (*brain);
}
const Brain& Cat::GetBrain() const
{
	return (*brain);
}
#pragma endregion
