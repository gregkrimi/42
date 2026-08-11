#ifndef FRAGTRAP_HPP
#define FRAGTRAP_HPP

#pragma region Include
#include "ClapTrap.hpp"
#pragma endregion


#pragma region Canonical Orthodox Form
// Les deux parents de DiamondTrap doivent heriter virtuellement de ClapTrap.
// Sinon, DiamondTrap possederait deux ClapTrap et leurs membres seraient ambigus.
class FragTrap : virtual public ClapTrap
{
	public:
		//canonic form
		FragTrap();
		FragTrap(const std::string& name);
		FragTrap(const FragTrap& other);
		~FragTrap();
		FragTrap& operator=(const FragTrap& other);
		
		// functions
		void highFivesGuys(void);
};
#pragma endregion

#endif
