#include "DiamondTrap.hpp"

#pragma region Const Destr Operator
// La classe la plus derivee construit toujours elle-meme la base virtuelle.
// Ordre reel : ClapTrap, ScavTrap, FragTrap, puis les membres de DiamondTrap.
DiamondTrap::DiamondTrap()
: ClapTrap("Default_clap_name"), ScavTrap(), FragTrap(), _name("Default")
{
	// DiamondTrap combine les HP et degats de FragTrap avec l'energie de ScavTrap.
	_hit_points = 100;
	_energy_points = 50;
	_attack_damage = 30;
	std::cout << "DiamondTrap " << _name
		<< " default constructor called" << std::endl;
}
// Initialise les deux noms, avec 100 points de vie, 50 d'energie et 30 de degats.
DiamondTrap::DiamondTrap(const std::string& name)
:	ClapTrap(name + "_clap_name"), ScavTrap(name), FragTrap(name), _name(name)
{
	// Ces trois membres appartiennent a l'unique ClapTrap partage.
	_hit_points = 100;
	_energy_points = 50;
	_attack_damage = 30;
	std::cout << "DiamondTrap " << _name
		<< " constructor called" << std::endl;
}
// Copie la base ClapTrap partagee et le nom propre au DiamondTrap.
DiamondTrap::DiamondTrap(const DiamondTrap& other)
:	ClapTrap(other), ScavTrap(other), FragTrap(other), _name(other._name)
{
	// ClapTrap(other) copie la base virtuelle ; _name copie le nom du DiamondTrap.
	std::cout << "DiamondTrap " << _name
		<< " copy constructor called" << std::endl;
}
// Copie une seule fois la base ClapTrap partagee, puis le nom du DiamondTrap.
DiamondTrap&	DiamondTrap::operator=(const DiamondTrap& other)
{
	std::cout << "DiamondTrap assignment operator called" << std::endl;
	if (this != &other)
	{
		// ScavTrap et FragTrap n'ajoutent aucun attribut : copier directement
		// ClapTrap une seule fois suffit, puis on copie le nom propre a DiamondTrap.
		ClapTrap::operator=(other);
		_name = other._name;
	}
	return (*this);
}
#pragma endregion
// Affiche un message lors de la destruction de la partie DiamondTrap du robot.
DiamondTrap::~DiamondTrap()
{
	std::cout << "DiamondTrap " << _name << " destructor called" << std::endl;
}
#pragma region Method DiamondTrap
// Affiche le nom du DiamondTrap et celui de sa base ClapTrap.
void	DiamondTrap::whoAmI()
{
	// _name designe DiamondTrap::_name ; la qualification donne acces au
	// deuxieme nom, stocke dans la base ClapTrap.
	std::cout << "DiamondTrap name : " << _name  
	<< "\nClapTrap name : " << ClapTrap::_name 
	<< std::endl;
}
#pragma endregion
