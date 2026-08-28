/*
 * EXERCICE POLYSET
 * Implementer la forme canonique de searchable_array_bag et rechercher une
 * valeur en parcourant le tableau fourni par array_bag.
 */

#include "searchable_array_bag.hpp"

// array_bag construit et gere deja le tableau dynamique.
searchable_array_bag::searchable_array_bag() : array_bag()
{
}

// Appeler le constructeur parent produit une vraie copie du tableau.
searchable_array_bag::searchable_array_bag(
	const searchable_array_bag &other) : array_bag(other)
{
}

searchable_array_bag &searchable_array_bag::operator=(
	const searchable_array_bag &other)
{
	if (this != &other)
		array_bag::operator=(other);
	return (*this);
}

searchable_array_bag::~searchable_array_bag()
{
}

bool searchable_array_bag::has(int value) const
{
	// Un tableau non trie exige une recherche lineaire.
	for (int i = 0; i < size; ++i)
	{
		if (data[i] == value)
			return (true);
	}
	return (false);
}
