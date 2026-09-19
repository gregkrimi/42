#include "Zombie.hpp"

// Cree un zombie avec new puis un zombie local, et montre leur destruction.
int main()
{
	Zombie*	popy = newZombie("poppy");

	popy->announce();
	delete popy;
	randomChump("yasuo");
	return (0);
}