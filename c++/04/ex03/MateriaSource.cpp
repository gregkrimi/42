#pragma region Include
#include "MateriaSource.hpp"
#include "AMateria.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
MateriaSource::MateriaSource()
{
	for (int i = 0; i < 4; i++)
		Templates[i] = 0;
}

MateriaSource::MateriaSource(const MateriaSource& other)
{
	for (int i = 0; i < 4; i++)
	{
		if (other.Templates[i])
			Templates[i] = other.Templates[i]->clone();
		else
			Templates[i] = 0;
	}
}

MateriaSource::~MateriaSource()
{
	for (int i = 0; i < 4; i++)
		delete Templates[i];
}

MateriaSource& MateriaSource::operator=(const MateriaSource& other)
{
	if (this != &other)
	{
		for (int i = 0; i < 4; i++)
		{
			delete Templates[i];
			Templates[i] = 0;
		}
		for (int i = 0; i < 4; i++)
		{
			if (other.Templates[i])
				Templates[i] = other.Templates[i]->clone();
		}
	}
	return (*this);
}
#pragma endregion

#pragma region methods
void MateriaSource::learnMateria(AMateria* m)
{
	if (m)
	{
		for (int i = 0; i < 4; i++)
		{
			if (Templates[i] == m)
				return;
		}
		for (int i = 0; i < 4; i++)
		{
			if (Templates[i] == 0)
			{
				Templates[i] = m;
				return ;
			}
		}
	}
}
AMateria* MateriaSource::createMateria(std::string const & type)
{
	for (int i = 0; i < 4; i++)
	{
		if (Templates[i])
		{
			if (Templates[i]->getType() == type)
				return (Templates[i]->clone());
		}
	}
	return (0);
}
#pragma endregion