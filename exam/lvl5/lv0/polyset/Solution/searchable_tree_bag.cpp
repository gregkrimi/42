/*
 * EXERCICE POLYSET
 * Implementer la forme canonique de searchable_tree_bag et exploiter l'ordre
 * de l'arbre binaire pour rechercher une valeur.
 */

#include "searchable_tree_bag.hpp"

searchable_tree_bag::searchable_tree_bag() : tree_bag()
{
}

searchable_tree_bag::searchable_tree_bag(
	const searchable_tree_bag &other) : tree_bag(other)
{
}

searchable_tree_bag &searchable_tree_bag::operator=(
	const searchable_tree_bag &other)
{
	if (this != &other)
		tree_bag::operator=(other);
	return (*this);
}

searchable_tree_bag::~searchable_tree_bag()
{
}

bool searchable_tree_bag::has(int value) const
{
	// current est const : has() lit l'arbre sans pouvoir le modifier.
	const node *current = tree;

	while (current != 0)
	{
		if (value == current->value)
			return (true);

		// Propriete d'un arbre de recherche : plus petit a gauche,
		// plus grand a droite. Une seule branche doit etre exploree.
		if (value < current->value)
			current = current->l;
		else
			current = current->r;
	}
	return (false);
}
