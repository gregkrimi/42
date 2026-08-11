#ifndef SCAVTRAP_HPP
#define SCAVTRAP_HPP


#pragma region Include
#include "ClapTrap.hpp"
#pragma endregion

#pragma region Class
// L'heritage virtuel garantit que DiamondTrap ne contiendra qu'un seul
// sous-objet ClapTrap, partage par ses branches ScavTrap et FragTrap.
class ScavTrap : virtual public ClapTrap
{
	public:
		ScavTrap(void);
		ScavTrap(const std::string& name);
		ScavTrap(const ScavTrap& other);
		~ScavTrap(void);
		
		ScavTrap&	operator=(const ScavTrap& other);

		void	attack(const std::string& target);
		void	guardGate(void);
		
};
#pragma endregion

#endif
