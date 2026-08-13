#include "Animal.hpp"
#include <iostream>

#pragma region Canonical Form
Animal::Animal()
: type("Animal")
{
	std::cout << "Animal default constructor called" << std::endl;
}
Animal::Animal(const Animal& other)
: type(other.type)
{
	std::cout << "Animal copy constructor called" << std::endl;
}
Animal&	Animal::operator=(const Animal& other)
{
	std::cout << "Animal copy assignment operator called" << std::endl;
	if (this != &other)
	{
		type = other.type;
	}
	return (*this);
}

Animal::~Animal()
{
	std::cout << "Animal destructor called" << std::endl;
}
#pragma endregion

#pragma region Animal Methods
void	Animal::makeSound() const
{
	// Une fonction virtuelle pure peut quand meme avoir une definition.
	// Le "= 0" du header suffit pour que Animal reste abstraite.
	std::cout << "Animal sound" << std::endl;
}

std::string const& Animal::getType() const
{
	return (type);
}
#pragma endregion
