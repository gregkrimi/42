#pragma region Include
#include "AMateria.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
AMateria::AMateria() : Type("")
{
}

AMateria::AMateria(std::string const &type) : Type(type)
{
}

AMateria::AMateria(const AMateria& other) : Type(other.Type)
{
}

AMateria::~AMateria()
{
}

// Type est un identifiant logique fixe par le constructeur de la classe concrete :
// Ice vaut "ice", Cure vaut "cure", etc. Deux objets de la meme classe ont deja le
// meme type, donc le recopier serait inutile. Le sujet demande ainsi de ne pas copier
// Type pendant une affectation afin que l'objet conserve l'identite fixee a sa creation.
AMateria& AMateria::operator=(const AMateria& other)
{
	(void)other;
	return (*this);
}
#pragma endregion

#pragma region Member_Functions
std::string const &AMateria::getType() const
{
	return (Type);
}

void AMateria::use(ICharacter& target)
{
	(void)target;
}
#pragma endregion
