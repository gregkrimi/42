#include "Zombie.hpp"

// Cree dix zombies, les fait parler puis libere le tableau.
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
