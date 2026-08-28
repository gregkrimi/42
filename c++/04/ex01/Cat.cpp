#include "Cat.hpp"
#include <iostream>

#pragma region Canonical Form
Cat::Cat()
: Animal(), brain(new Brain())
{
	// Le constructeur de Animal est appele avant celui de Cat.
	type = "Cat";
	std::cout << "Cat default constructor called" << std::endl;
}
Cat::Cat(const Cat& other)
: Animal(other), brain(new Brain(*other.brain))
{
	// Copie profonde : on cree un nouveau Brain avec le contenu de l'ancien.
	// Les deux Cat ne partagent donc pas la meme adresse de Brain.
	std::cout << "Cat copy constructor called" << std::endl;
}

Cat&	Cat::operator=(const Cat& other)
{
	std::cout << "Cat copy assignment operator called" << std::endl;
	if (this != &other)
	{
		// Le Brain existe deja : on copie son contenu au lieu d'en allouer un autre.
		*brain = *other.brain;
		// On copie aussi la partie heritee de Animal (ici, type).
		Animal::operator=(other);
	}
	return (*this);
}

Cat::~Cat()
{
	std::cout << "Cat destructor called" << std::endl;
	// Chaque new doit avoir son delete pour eviter une fuite memoire.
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
