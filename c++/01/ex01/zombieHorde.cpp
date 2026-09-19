#include "Zombie.hpp"

// Alloue N zombies portant le meme nom, ou retourne 0 si N est invalide.
Zombie*	zombieHorde(int N, std::string name)
{
	Zombie	*zombies;
	int		i;

	// A horde cannot contain a negative or zero number of zombies.
	if (N <= 0)
		return (0);
	zombies = new Zombie[N];
	for (i = 0; i < N; i++)
		zombies[i].ft_set_name(name);
	return (zombies);
}
