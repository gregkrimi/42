#include "ScavTrap.hpp"

#pragma region Constructeur and Destructeur
ScavTrap::ScavTrap(void)
: ClapTrap()
{
	_hit_points = 100;
	_energy_points = 50;
	_attack_damage = 20;
	std::cout << "ScavTrap default constructor called" << std::endl;
}
ScavTrap::ScavTrap(const std::string& name)
: ClapTrap(name)
{
	_hit_points = 100;
	_energy_points = 50;
	_attack_damage = 20;
	std::cout << "ScavTrap " << _name << " constructor called" << std::endl;
}
ScavTrap::ScavTrap(const ScavTrap& other)
: ClapTrap(other)
{
	std::cout << "ScavTrap " << _name << " copy constructor called"
		<< std::endl;
}

ScavTrap::~ScavTrap(void)
{
	std::cout << "ScavTrap " << _name << " destructor called" << std::endl;
}
#pragma endregion

#pragma region operator =
ScavTrap&	ScavTrap::operator=(const ScavTrap& other)
{
	if (this != &other)
	{
		ClapTrap::operator=(other);
	}
	return (*this);
}
#pragma endregion

#pragma region Fonctions Scavtrap
void	ScavTrap::attack(const std::string& target)
{
	if (_hit_points > 0 && _energy_points > 0)
	{
		std::cout << "ScavTrap " << _name << " attacks " << target
			<< ", causing " << _attack_damage << " points of damage!"
			<< std::endl;
		_energy_points--;
	}
	else if (_hit_points == 0)
		std::cout << "ScavTrap " << _name
			<< " cannot attack: no hit points left" << std::endl;
	else
		std::cout << "ScavTrap " << _name
			<< " cannot attack: not enough energy points" << std::endl;
}


void	ScavTrap::guardGate(void)
{
	std::cout << "ScavTrap " << _name
		<< " is now in Gate keeper mode!" << std::endl;
}

#pragma endregion
