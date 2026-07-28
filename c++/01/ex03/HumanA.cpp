#include "HumanA.hpp"
#include <iostream>

HumanA::HumanA(std::string name, Weapon& new_weaponA) 
	: _name(name), _weaponA(new_weaponA)
{

}
void	HumanA::attack()
{
	std::cout << _name << " attacks with their " << _weaponA.getType() << std::endl; 
}
