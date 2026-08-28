/*
 * EXERCICE POLYSET
 * Ajouter une fonction de recherche aux bags fournis, puis creer une classe
 * set qui les enveloppe afin d'interdire les doublons.
 *
 * ICI : declarer un tree_bag dans lequel on peut rechercher une valeur.
 */

#ifndef SEARCHABLE_TREE_BAG_HPP
# define SEARCHABLE_TREE_BAG_HPP

# include "searchable_bag.hpp"
# include "tree_bag.hpp"

// Cette classe ajoute la recherche a l'arbre binaire fourni.
class searchable_tree_bag : public tree_bag, public searchable_bag
{
	public:
		searchable_tree_bag();
		searchable_tree_bag(const searchable_tree_bag &other);
		searchable_tree_bag &operator=(const searchable_tree_bag &other);
		~searchable_tree_bag();

		bool has(int value) const;
};

#endif
