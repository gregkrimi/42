#include "Dog.hpp"
#include <iostream>

#pragma region Canonical Form
Dog::Dog()
: Animal(), brain(new Brain())
{
	// Le constructeur de Animal est appele avant celui de Dog.
	type = "Dog";
	std::cout << "Dog default constructor called" << std::endl;
}
Dog::Dog(const Dog& other)
: Animal(other), brain(new Brain(*other.brain))
{
	// Copie profonde : on cree un nouveau Brain avec le contenu de l'ancien.
	// Les deux Dog ne partagent donc pas la meme adresse de Brain.
	std::cout << "Dog copy constructor called" << std::endl;
}
Dog&	Dog::operator=(const Dog& other)
{
	std::cout << "Dog copy assignment operator called" << std::endl;
	if (this != &other)
	{
		// Le Brain existe deja : on copie son contenu au lieu d'en allouer un autre.
		*brain = *other.brain;
		// On copie aussi la partie heritee de Animal (ici, type).
		Animal::operator=(other);
	}
	return (*this);
}

Dog::~Dog()
{
	std::cout << "Dog destructor called" << std::endl;
	// Chaque new doit avoir son delete pour eviter une fuite memoire.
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
