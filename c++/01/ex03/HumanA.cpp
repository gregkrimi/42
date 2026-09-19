#include "HumanA.hpp"
#include <iostream>

// Initialise le nom et conserve une reference vers l'arme fournie.
HumanA::HumanA(std::string name, Weapon& new_weaponA) 
	: _name(name), _weaponA(new_weaponA)
{

}
// Affiche une attaque avec le type actuel de l'arme referencee.
void	HumanA::attack()
{
	std::cout << _name << " attacks with their " << _weaponA.getType() << std::endl; 
}
