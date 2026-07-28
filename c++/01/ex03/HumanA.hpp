#ifndef HUMANA_HPP
#define HUMANA_HPP

#include "Weapon.hpp"
#include <string>

class HumanA
{
	private:
		std::string _name;
		Weapon& _weaponA;
	public:
		HumanA(std::string name, Weapon& new_weaponA);
		void	attack();
};

#endif
