#pragma region Include
#include <iostream>
#include "Ice.hpp"
#include "ICharacter.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
Ice::Ice() : AMateria("ice")
{
}

Ice::Ice(const Ice& other) : AMateria(other)
{
}

Ice::~Ice()
{
}

Ice& Ice::operator=(const Ice& other)
{
	if (this != &other)
		AMateria::operator=(other);
	return (*this);
}
#pragma endregion

#pragma region Methods
AMateria* Ice::clone() const
{
	// new cree une copie independante de l'Ice actuel et retourne son adresse.
	return (new Ice(*this));
}

void Ice::use(ICharacter& target)
{
	std::cout << "* shoots an ice bolt at " << target.getName() << " *" << std::endl;
}
#pragma endregion
