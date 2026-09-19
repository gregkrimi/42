#include "WrongAnimal.hpp"
#include <iostream>

#pragma region Canonical Form
// Initialise le type de l'animal pour la classe WrongAnimal.
WrongAnimal::WrongAnimal()
: type("Wrong Animal")
{
	std::cout << "WrongAnimal default constructor called" << std::endl;
}
// Construit la base de l'animal en copiant le type de l'autre.
WrongAnimal::WrongAnimal(const WrongAnimal& other)
: type(other.type)
{
	std::cout << "WrongAnimal copy constructor called" << std::endl;
}

// Copie le type de l'autre animal en evitant l'auto-affectation.
WrongAnimal&	WrongAnimal::operator=(const WrongAnimal& other)
{
	std::cout << "WrongAnimal copy assignment operator called" << std::endl;
	if (this != &other)
	{
		type = other.type;
	}
	return (*this);
}

// Affiche un message lors de la destruction de la partie WrongAnimal.
WrongAnimal::~WrongAnimal()
{
	std::cout << "WrongAnimal destructor called" << std::endl;
}
#pragma endregion

#pragma region WrongAnimal Methods
// Retourne le type de l'animal par reference constante.
std::string const& WrongAnimal::getType() const
{
	return (type);
}

// Affiche le son de WrongAnimal ; cette methode non virtuelle depend du type du pointeur.
void	WrongAnimal::makeSound() const
{
	std::cout << "WrongAnimal sound" << std::endl;
}
#pragma endregion
