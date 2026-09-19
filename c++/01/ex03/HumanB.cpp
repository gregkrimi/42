#include "HumanB.hpp"
#include <iostream>

// Initialise le nom du personnage avec un pointeur d'arme nul.
HumanB::HumanB(std::string name)
	: _name(name), _weaponB(NULL)
{

}

// Memorise l'adresse de l'arme fournie sans la copier.
void	HumanB::setWeapon(Weapon& new_weapon)
{
	_weaponB = &new_weapon;

}
// Affiche une attaque uniquement si une arme a ete attribuee.
void	HumanB::attack()
{
	if (_weaponB != NULL)
		std::cout << _name << " attacks with their " << _weaponB->getType() << std::endl; 
}
