#include "Dog.hpp"
#include <iostream>

#pragma region Canonical Form
// Initialise le type Dog et alloue son propre Brain.
Dog::Dog()
: Animal(), brain(new Brain())
{
	type = "Dog";
	std::cout << "Dog default constructor called" << std::endl;
}
// Copie le type et alloue un Brain independant contenant les memes idees.
Dog::Dog(const Dog& other)
: Animal(other), brain(new Brain(*other.brain))
{
	// Copie profonde : nouveau Brain, memes idees, adresses differentes.
	std::cout << "Dog copy constructor called" << std::endl;
}
// Copie les idees dans le Brain existant et recopie le type de l'animal.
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

// Libere le Brain de l'animal avant la destruction de sa base Animal.
Dog::~Dog()
{
	std::cout << "Dog destructor called" << std::endl;
	// Dog est proprietaire du Brain cree avec new.
	delete brain;
}
#pragma endregion

#pragma region Dog Methods

// Affiche l'aboiement du chien.
void Dog::makeSound() const
{
	std::cout << "Woof" << std::endl;
}

// Retourne une reference modifiable vers le Brain de l'animal.
Brain&		Dog::GetBrain()
{
	return (*brain);
}


// Retourne une reference constante vers le Brain de l'animal.
const Brain&	Dog::GetBrain() const
{
	return (*brain);
}

#pragma endregion
