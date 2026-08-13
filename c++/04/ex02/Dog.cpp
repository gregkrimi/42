#include "Dog.hpp"
#include <iostream>

#pragma region Canonical Form
Dog::Dog()
: Animal(), brain(new Brain())
{
	type = "Dog";
	std::cout << "Dog default constructor called" << std::endl;
}
Dog::Dog(const Dog& other)
: Animal(other), brain(new Brain(*other.brain))
{
	// Copie profonde : nouveau Brain, memes idees, adresses differentes.
	std::cout << "Dog copy constructor called" << std::endl;
}
Dog&	Dog::operator=(const Dog& other)
{
	std::cout << "Dog copy assignment operator called" << std::endl;
	if (this != &other)
	{
		// Le Brain existe deja : on copie son contenu, pas son adresse.
		*brain = *other.brain;
		Animal::operator=(other);
	}
	return (*this);
}

Dog::~Dog()
{
	std::cout << "Dog destructor called" << std::endl;
	// Dog est proprietaire du Brain cree avec new.
	delete brain;
}
#pragma endregion

#pragma region Dog Methods

void Dog::makeSound() const
{
	std::cout << "Woof" << std::endl;
}

Brain&		Dog::GetBrain()
{
	return (*brain);
}


const Brain&	Dog::GetBrain() const
{
	return (*brain);
}

#pragma endregion
