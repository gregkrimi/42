#include "Weapon.hpp"


// Initialise l'arme avec le type fourni.
Weapon::Weapon(std::string type)
{
	this->type = type;
}

// Retourne le type de l'arme par reference constante pour eviter une copie.
const std::string& Weapon::getType() const
{
	return (type);
}
// Remplace le type de l'arme par le texte fourni.
void	Weapon::setType(std::string type)
{
	this->type = type;
}
