#pragma region Include
#include "AMateria.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
// Initialise une base de Materia avec un type vide.
AMateria::AMateria() : Type("")
{
}

// Initialise la Materia avec le type fourni.
AMateria::AMateria(std::string const &type) : Type(type)
{
}

// Construit la base de la Materia en copiant son type.
AMateria::AMateria(const AMateria& other) : Type(other.Type)
{
}

// Permet de detruire correctement une Materia via un pointeur AMateria.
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
// Retourne le type de la Materia par reference constante.
std::string const &AMateria::getType() const
{
	return (Type);
}

// Ne fait rien dans la classe de base ; Ice et Cure definissent leur propre action.
void AMateria::use(ICharacter& target)
{
	(void)target;
}
#pragma endregion
