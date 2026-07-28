#include "HumanB.hpp"
#include <iostream>

HumanB::HumanB(std::string name)
	: _name(name), _weaponB(NULL)
{

}

void	HumanB::setWeapon(Weapon& new_weapon)
{
	_weaponB = &new_weapon;

}
void	HumanB::attack()
{
	if (_weaponB != NULL)
		std::cout << _name << " attacks with their " << _weaponB->getType() << std::endl; 
}
