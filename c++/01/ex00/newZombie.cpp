#include "Zombie.hpp"

 // Alloue un zombie avec new et retourne son adresse, a liberer avec delete.
 Zombie* newZombie( std::string name )
 {
	Zombie* zombie = new Zombie(name);
	return (zombie);
 }