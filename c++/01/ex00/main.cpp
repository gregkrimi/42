#include "Zombie.hpp"

int main()
{
	Zombie*	popy = newZombie("poppy");

	popy->announce();
	delete popy;
	randomChump("yasuo");
	return (0);
}