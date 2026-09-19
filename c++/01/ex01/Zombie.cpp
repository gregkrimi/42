
#include "Zombie.hpp"

// Cree un zombie dont le nom est initialement vide.
Zombie::Zombie()
{
	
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

// Remplace le nom du zombie par celui fourni.
void	Zombie::ft_set_name(std::string name)
{
	this->name = name;
}
