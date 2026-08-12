#include "Brain.hpp"


#pragma region Canonical Form

Brain::Brain()
{
	std::cout << "Brain default constructor called" << std::endl;
}
Brain::Brain(const Brain& other)
{
	std::cout << "Brain copy constructor called" << std::endl;
	for (int i = 0; i < 100; i++)
		ideas[i] = other.ideas[i];

}
Brain& Brain::operator=(const Brain& other)
{
	std::cout << "Brain copy assignment operator called" << std::endl;
	if (this != &other)
	{
		for (int i = 0; i < 100; i++)
			ideas[i] = other.ideas[i];
	}
	return (*this);
}

Brain::~Brain()
{
	std::cout << "Brain destructor called" << std::endl;
}
#pragma endregion

#pragma region Brain Methods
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
