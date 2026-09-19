#pragma region Include
#include <iostream>
#include "Ice.hpp"
#include "ICharacter.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
// Initialise une Materia dont le type est "ice".
Ice::Ice() : AMateria("ice")
{
}

// Construit une copie de la Materia en copiant sa base AMateria.
Ice::Ice(const Ice& other) : AMateria(other)
{
}

// Termine la vie de Ice avant la destruction de sa base AMateria.
Ice::~Ice()
{
}

// Delegue l'affectation a AMateria, qui conserve le type de la Materia.
Ice& Ice::operator=(const Ice& other)
{
	if (this != &other)
		AMateria::operator=(other);
	return (*this);
}
#pragma endregion

#pragma region Methods
// Alloue une copie independante de cette Materia Ice et retourne son adresse.
AMateria* Ice::clone() const
{
	// new cree une copie independante de l'Ice actuel et retourne son adresse.
	return (new Ice(*this));
}

// Affiche un tir de glace vers le personnage cible.
void Ice::use(ICharacter& target)
{
	std::cout << "* shoots an ice bolt at " << target.getName() << " *" << std::endl;
}
#pragma endregion
