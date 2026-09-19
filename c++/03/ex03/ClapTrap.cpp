#include "ClapTrap.hpp"
#include <climits>

#pragma region Constructeur
// Initialise un nom vide, 10 points de vie, 10 d'energie et 0 de degats.
ClapTrap::ClapTrap(void)
:	_hit_points(10), _energy_points(10), _attack_damage(0)
{
	std::cout << "ClapTrap default constructor called" << std::endl;
}

// Initialise le nom fourni, 10 points de vie, 10 d'energie et 0 de degats.
ClapTrap::ClapTrap(const std::string& name)
:	_name(name), _hit_points(10), _energy_points(10), _attack_damage(0)
{
	std::cout << "ClapTrap " << _name << " constructor called" << std::endl;
}

// Construit un robot en copiant le nom et les statistiques de l'autre.
ClapTrap::ClapTrap(const ClapTrap& other)
:	_name(other._name), _hit_points(other._hit_points), 
	_energy_points(other._energy_points), _attack_damage(other._attack_damage)
{
	std::cout << "ClapTrap " << _name << " copy constructor called" << std::endl;
}
// Affiche un message lors de la destruction de la partie ClapTrap du robot.
ClapTrap::~ClapTrap()
{
	std::cout << "ClapTrap " << _name << " destructor called" << std::endl;
}
#pragma endregion

#pragma region Operator
// Recopie le nom et les statistiques du robot en evitant l'auto-affectation.
ClapTrap&	ClapTrap::operator=(const ClapTrap& other)
{
	
	if (this != &other)
	{
		std::cout << "ClapTrap " << this->_name << " assigned from ClapTrap "
			<< other._name << std::endl;
		this->_name = other._name;
		this->_hit_points = other._hit_points;
		this->_energy_points = other._energy_points;
		this->_attack_damage = other._attack_damage;
	}
	return (*this);
}
#pragma endregion

#pragma region ClapTrap Functions
// Annonce une attaque et consomme une energie si le robot a encore vie et energie.
void	ClapTrap::attack(const std::string& target)
{
	if (this->_hit_points > 0 && this->_energy_points > 0)
	{
		std::cout << "ClapTrap " << this->_name << " attacks " << target
			<< ", causing " << this->_attack_damage << " points of damage!"
			<< std::endl;
		this->_energy_points--;
		std::cout << _energy_points << " energy left !" << std::endl; 
	}
	else if (this->_energy_points == 0)
		std::cout << "ClapTrap " << this->_name
			<< " cannot attack: not enough energy points" << std::endl;
	else if (this->_hit_points == 0)
		std::cout << "ClapTrap " << this->_name
			<< " cannot attack: no hit points left" << std::endl;
}
// Retire les degats des points de vie, sans descendre sous zero.
void	ClapTrap::takeDamage(unsigned int amount)
{
	if (this->_hit_points > 0)
	{
		std::cout << "ClapTrap " << this->_name << " takes " << amount
			<< " points of damage!" << std::endl;
		if (amount >= this->_hit_points)
			this->_hit_points = 0;
		else
			this->_hit_points -= amount;
	}
	else
		std::cout << "ClapTrap " << this->_name
			<< " cannot take more damage: it is already destroyed" << std::endl;
}
// Rend des points de vie contre une energie, si possible, sans depasser UINT_MAX.
void 	ClapTrap::beRepaired(unsigned int amount)
{
	if (this->_hit_points > 0 && this->_energy_points > 0)
	{
		std::cout << "ClapTrap " << this->_name << " repairs itself for "
			<< amount << " hit points!" << std::endl;
		if (amount > UINT_MAX - this->_hit_points)
			this->_hit_points = UINT_MAX;
		else
			this->_hit_points += amount;
		this->_energy_points--;
	}
	else if (this->_energy_points == 0)
		std::cout << "ClapTrap " << this->_name
			<< " cannot repair itself: not enough energy points" << std::endl;
	else if (this->_hit_points == 0)
		std::cout << "ClapTrap " << this->_name
			<< " cannot repair itself: no hit points left" << std::endl;
}
#pragma endregion
