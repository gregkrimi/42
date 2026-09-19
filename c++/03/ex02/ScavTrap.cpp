#include "ScavTrap.hpp"

#pragma region Constructeur and Destructeur
// Initialise un nom vide, 100 points de vie, 50 d'energie et 20 de degats.
ScavTrap::ScavTrap(void)
: ClapTrap()
{
	_hit_points = 100;
	_energy_points = 50;
	_attack_damage = 20;
	std::cout << "ScavTrap default constructor called" << std::endl;
}
// Initialise le nom fourni, 100 points de vie, 50 d'energie et 20 de degats.
ScavTrap::ScavTrap(const std::string& name)
: ClapTrap(name)
{
	_hit_points = 100;
	_energy_points = 50;
	_attack_damage = 20;
	std::cout << "ScavTrap " << _name << " constructor called" << std::endl;
}
// Construit un robot en copiant le nom et les statistiques de l'autre.
ScavTrap::ScavTrap(const ScavTrap& other)
: ClapTrap(other)
{
	std::cout << "ScavTrap " << _name << " copy constructor called"
		<< std::endl;
}

// Affiche un message lors de la destruction de la partie ScavTrap du robot.
ScavTrap::~ScavTrap(void)
{
	std::cout << "ScavTrap " << _name << " destructor called" << std::endl;
}
#pragma endregion

#pragma region operator =
// Recopie le nom et les statistiques du robot en evitant l'auto-affectation.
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
// Annonce une attaque et consomme une energie si le robot a encore vie et energie.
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


// Affiche l'entree en mode gardien sans modifier les statistiques.
void	ScavTrap::guardGate(void)
{
	std::cout << "ScavTrap " << _name
		<< " is now in Gate keeper mode!" << std::endl;
}

#pragma endregion
