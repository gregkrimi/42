#ifndef CLAPTRAP_HPP
#define CLAPTRAP_HPP

#pragma region include
#include <iostream>
#include <string>
#pragma endregion

#pragma region class
class ClapTrap 
{
	protected:
		std::string 		_name;
		unsigned int		_hit_points;
		unsigned int		_energy_points;
		unsigned int		_attack_damage;

	public:
					ClapTrap(void);
					ClapTrap(const std::string& name);
					ClapTrap(const ClapTrap& other);
					~ClapTrap();
		ClapTrap&	operator=(const ClapTrap& other);
		void 		attack(const std::string& target);
		void 		takeDamage(unsigned int amount);
		void 		beRepaired(unsigned int amount);
};
#pragma endregion

#endif
