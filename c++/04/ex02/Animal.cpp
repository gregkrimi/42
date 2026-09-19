#include "Animal.hpp"
#include <iostream>

#pragma region Canonical Form
// Initialise le type de l'animal pour la classe Animal.
Animal::Animal()
: type("Animal")
{
	std::cout << "Animal default constructor called" << std::endl;
}
// Construit la base de l'animal en copiant le type de l'autre.
Animal::Animal(const Animal& other)
: type(other.type)
{
	std::cout << "Animal copy constructor called" << std::endl;
}
// Copie le type de l'autre animal en evitant l'auto-affectation.
Animal&	Animal::operator=(const Animal& other)
{
	std::cout << "Animal copy assignment operator called" << std::endl;
	if (this != &other)
	{
		type = other.type;
	}
	return (*this);
}

// Affiche un message lors de la destruction de la partie Animal.
Animal::~Animal()
{
	std::cout << "Animal destructor called" << std::endl;
}
#pragma endregion

#pragma region Animal Methods
// Affiche le son generique prevu dans la classe Animal.
void	Animal::makeSound() const
{
	// Une fonction virtuelle pure peut quand meme avoir une definition.
	// Le "= 0" du header suffit pour que Animal reste abstraite.
	std::cout << "Animal sound" << std::endl;
}

// Retourne le type de l'animal par reference constante.
std::string const& Animal::getType() const
{
	return (type);
}
#pragma endregion
