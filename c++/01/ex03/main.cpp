#include "Weapon.hpp"
#include "HumanA.hpp"
#include "HumanB.hpp"


// Montre comment HumanA et HumanB utilisent une arme dont le type change.
int main()
{
	{
		Weapon club = Weapon("crude spiked club");
		HumanA bob("Bob", club);
		bob.attack();
		club.setType("some other type of club");
		bob.attack();
	}
	{
		Weapon club = Weapon("crude spiked club");
		HumanB jim("Jim");
		jim.setWeapon(club);
		jim.attack();
		club.setType("some other type of club");
		jim.attack();
	}
return (0);
}