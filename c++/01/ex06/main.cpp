#include "Harl.hpp"

// Lit le niveau demande en argument et lance le filtre de Harl.
int	main(int argc, char **argv)
{
	
	Harl	harl;

	if (argc != 2)
	{
		std::cout << "usage  need 1 argument" << std::endl;
		return (1);
	}
	std::string arg = argv[1];
	harl.complain(arg);
	return (0);
}