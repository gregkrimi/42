#pragma region Include
#include <iostream>
#include "Cure.hpp"
#include "ICharacter.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
// Initialise une Materia dont le type est "cure".
Cure::Cure() : AMateria("cure")
{
}

// Construit une copie de la Materia en copiant sa base AMateria.
Cure::Cure(const Cure& other) : AMateria(other)
{
}

// Termine la vie de Cure avant la destruction de sa base AMateria.
Cure::~Cure()
{
}

// Delegue l'affectation a AMateria, qui conserve le type de la Materia.
Cure& Cure::operator=(const Cure& other)
{
	if (this != &other)
		AMateria::operator=(other);
	return (*this);
}
#pragma endregion


#pragma region Methods
// Alloue une copie independante de cette Materia Cure et retourne son adresse.
AMateria* Cure::clone() const
{
	// new reserve la memoire, appelle le constructeur de copie Cure(*this), puis
	// retourne l'adresse du nouvel objet en Cure*, convertible ici en AMateria*.
	// Le constructeur de copie construit l'objet mais ne retourne rien lui-meme.
	return (new Cure(*this));
}
// Affiche un soin des blessures du personnage cible.
void Cure::use(ICharacter& target)
{
	std::cout << "* heals " << target.getName() << "'s wounds *" << std::endl;
}
#pragma endregion
