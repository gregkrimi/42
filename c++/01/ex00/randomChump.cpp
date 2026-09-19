#include "Zombie.hpp"

// Cree un zombie local qui parle puis est detruit a la fin de la fonction.
void randomChump( std::string name )
{
	Zombie	zombie(name);
	zombie.announce();
}