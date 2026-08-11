#ifndef DIAMONDTRAP_HPP
#define DIAMONDTRAP_HPP

#pragma region Include
#include "FragTrap.hpp"
#include "ScavTrap.hpp"
#pragma endregion

#pragma region CLass
// L'heritage multiple forme un diamant : les deux chemins rejoignent
// l'unique base virtuelle ClapTrap.
class DiamondTrap : public ScavTrap, public FragTrap
{
	private:
		// Ce nom appartient a DiamondTrap et masque ClapTrap::_name.
		// Les deux attributs restent distincts malgre leur nom identique.
		std::string		_name;
	
	public:
		DiamondTrap();
		DiamondTrap(const std::string& name);
		DiamondTrap(const DiamondTrap& other);
		~DiamondTrap();
		DiamondTrap&	operator=(const DiamondTrap& other);
		void	whoAmI();

};
#pragma endregion

#endif
