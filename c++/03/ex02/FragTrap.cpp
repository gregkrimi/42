#include "FragTrap.hpp"

#pragma region Const Destr Operator
// Initialise un nom vide, 100 points de vie, 100 d'energie et 30 de degats.
FragTrap::FragTrap()
: ClapTrap()
{
	_hit_points = 100;
	_energy_points = 100;
	_attack_damage = 30;
	std::cout << "FragTrap default constructor called" << std::endl;
}
// Initialise le nom fourni, 100 points de vie, 100 d'energie et 30 de degats.
FragTrap::FragTrap(const std::string& name)
: ClapTrap(name)
{
	_hit_points = 100;
	_energy_points = 100;
	_attack_damage = 30;
	std::cout << "FragTrap " << _name << " constructor called" << std::endl;
}
// Construit un robot en copiant le nom et les statistiques de l'autre.
FragTrap::FragTrap(const FragTrap& other)
: ClapTrap(other)
{
	std::cout << "FragTrap copy constructor called" << std::endl;
}

// Affiche un message lors de la destruction de la partie FragTrap du robot.
FragTrap::~FragTrap()
{
	std::cout << "FragTrap " << _name << " destructor called" << std::endl;
}
// Recopie le nom et les statistiques du robot en evitant l'auto-affectation.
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
// Affiche une demande de high five sans consommer d'energie.
void	FragTrap::highFivesGuys()
{
	std::cout << "FragTrap " << _name << " asks for a high five!"
		<< std::endl;
}
#pragma endregion

