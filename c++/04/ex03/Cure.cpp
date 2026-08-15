#pragma region Include
#include <iostream>
#include "Cure.hpp"
#include "ICharacter.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
Cure::Cure() : AMateria("cure")
{
}

Cure::Cure(const Cure& other) : AMateria(other)
{
}

Cure::~Cure()
{
}

Cure& Cure::operator=(const Cure& other)
{
	if (this != &other)
		AMateria::operator=(other);
	return (*this);
}
#pragma endregion


#pragma region Methods
AMateria* Cure::clone() const
{
	// new reserve la memoire, appelle le constructeur de copie Cure(*this), puis
	// retourne l'adresse du nouvel objet en Cure*, convertible ici en AMateria*.
	// Le constructeur de copie construit l'objet mais ne retourne rien lui-meme.
	return (new Cure(*this));
}
void Cure::use(ICharacter& target)
{
	std::cout << "* heals " << target.getName() << "'s wounds *" << std::endl;
}
#pragma endregion
