#include "Cat.hpp"
#include <iostream>

#pragma region Canonical Form
// Initialise le type Cat et alloue son propre Brain.
Cat::Cat()
: Animal(), brain(new Brain())
{
	// Le constructeur de Animal est appele avant celui de Cat.
	type = "Cat";
	std::cout << "Cat default constructor called" << std::endl;
}
// Copie le type et alloue un Brain independant contenant les memes idees.
Cat::Cat(const Cat& other)
: Animal(other), brain(new Brain(*other.brain))
{
	// Copie profonde : on cree un nouveau Brain avec le contenu de l'ancien.
	// Les deux Cat ne partagent donc pas la meme adresse de Brain.
	std::cout << "Cat copy constructor called" << std::endl;
}

// Copie les idees dans le Brain existant et recopie le type de l'animal.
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

// Libere le Brain de l'animal avant la destruction de sa base Animal.
Cat::~Cat()
{
	std::cout << "Cat destructor called" << std::endl;
	// Chaque new doit avoir son delete pour eviter une fuite memoire.
	delete brain;
}
#pragma endregion

#pragma region Cat Methods
// Affiche le miaulement du chat.
void Cat::makeSound() const
{
	std::cout << "Meow" << std::endl;
}
// Retourne une reference modifiable vers le Brain de l'animal.
Brain&	Cat::GetBrain()
{
	return (*brain);
}
// Retourne une reference constante vers le Brain de l'animal.
const Brain& Cat::GetBrain() const
{
	return (*brain);
}
#pragma endregion
