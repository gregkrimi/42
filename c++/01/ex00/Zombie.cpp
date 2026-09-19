
#include "Zombie.hpp"

// Initialise le zombie avec le nom fourni.
Zombie::Zombie(std::string name)
{
	this->name = name;
}

// Affiche le nom du zombie au moment de sa destruction.
Zombie::~Zombie()
{
    std::cout << name << " has been destroyed" << std::endl;
}
// Affiche le nom du zombie suivi de son cri.
void Zombie::announce( void )
{
	std::cout << name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}