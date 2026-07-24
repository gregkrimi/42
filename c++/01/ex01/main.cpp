#include "Zombie.hpp"

int	main(void)
{
	Zombie	*zombies;
	int		i;

	zombies = zombieHorde(10, "David");
	for (i = 0; i < 10; i++)
		zombies[i].announce();
	delete[] zombies;
	return (0);
}
