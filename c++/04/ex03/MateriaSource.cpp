#pragma region Include
#include "MateriaSource.hpp"
#include "AMateria.hpp"
#pragma endregion

#pragma region Orthodox_Canonical_Form
// Initialise les quatre emplacements de modeles de Materias a vide.
MateriaSource::MateriaSource()
{
	for (int i = 0; i < 4; i++)
		Templates[i] = 0;
}

// Clone les modeles de l'autre source pour en posseder des copies independantes.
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

// Libere tous les modeles de Materias conserves par la source.
MateriaSource::~MateriaSource()
{
	for (int i = 0; i < 4; i++)
		delete Templates[i];
}

// Libere les anciens modeles puis clone ceux de l'autre source.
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
// Garde la Materia comme modele s'il reste une place et si son adresse est nouvelle.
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
				Templates[i] = m->clone();
				delete m;
				return ;
			}
		}
		delete m;
	}
}
// Clone le premier modele du type demande, ou retourne 0 si ce type est inconnu.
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