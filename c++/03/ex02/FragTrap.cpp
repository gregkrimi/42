#include "FragTrap.hpp"

#pragma region Const Destr Operator
FragTrap::FragTrap()
: ClapTrap()
{
	_hit_points = 100;
	_energy_points = 100;
	_attack_damage = 30;
	std::cout << "FragTrap default constructor called" << std::endl;
}
FragTrap::FragTrap(const std::string& name)
: ClapTrap(name)
{
	_hit_points = 100;
	_energy_points = 100;
	_attack_damage = 30;
	std::cout << "FragTrap " << _name << " constructor called" << std::endl;
}
FragTrap::FragTrap(const FragTrap& other)
: ClapTrap(other)
{
	std::cout << "FragTrap copy constructor called" << std::endl;
}

FragTrap::~FragTrap()
{
	std::cout << "FragTrap " << _name << " destructor called" << std::endl;
}
FragTrap&	FragTrap::operator=(const FragTrap& other)
{
	std::cout << "FragTrap assignment operator called" << std::endl;
	if (this != &other)
	{
		ClapTrap::operator=(other);
	}
	return (*this);
}
#pragma endregion
#pragma region Functions
void	FragTrap::highFivesGuys()
{
	std::cout << "FragTrap " << _name << " asks for a high five!"
		<< std::endl;
}
#pragma endregion

