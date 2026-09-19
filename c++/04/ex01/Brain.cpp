#include "Brain.hpp"


#pragma region Canonical Form

// Cree un Brain dont les cent idees sont des chaines vides.
Brain::Brain()
{
	std::cout << "Brain default constructor called" << std::endl;
}
// Copie les cent idees pour obtenir un Brain independant.
Brain::Brain(const Brain& other)
{
	std::cout << "Brain copy constructor called" << std::endl;
	// Un tableau C++ ne se copie pas avec une simple affectation :
	// on copie chaque idee pour obtenir un Brain independant.
	for (int i = 0; i < 100; i++)
		ideas[i] = other.ideas[i];

}
// Recopie les cent idees en evitant l'auto-affectation.
Brain& Brain::operator=(const Brain& other)
{
	std::cout << "Brain copy assignment operator called" << std::endl;
	if (this != &other)
	{
		// Cette verification protege notamment contre : brain = brain.
		for (int i = 0; i < 100; i++)
			ideas[i] = other.ideas[i];
	}
	return (*this);
}

// Affiche la destruction du Brain ; ses chaines sont liberees automatiquement.
Brain::~Brain()
{
	std::cout << "Brain destructor called" << std::endl;
}
#pragma endregion

#pragma region Brain Methods
// Retourne l'idee demandee, ou une chaine vide si l'indice est hors limites.
std::string Brain::GetIdea(int i) const
{
	const std::string	emptyIdea = "";

	if (i < 0 || i >= 100)
	{
		std::cout << "Invalid idea index" << std::endl;
		return (emptyIdea);
	}
	return (ideas[i]);
}
// Remplace l'idee a l'indice indique, uniquement s'il est compris entre 0 et 99.
void 		Brain::SetIdea(const std::string& other, int i)
{
	if (i < 0 || i >= 100)
	{
		std::cout << "Invalid idea index" << std::endl;
		return;
	}
	ideas[i] = other;
}
#pragma endregion
