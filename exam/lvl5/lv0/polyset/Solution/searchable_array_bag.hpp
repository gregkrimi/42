/*
 * EXERCICE POLYSET
 * Ajouter une fonction de recherche aux bags fournis, puis creer une classe
 * set qui les enveloppe afin d'interdire les doublons.
 *
 * ICI : declarer un array_bag dans lequel on peut rechercher une valeur.
 */

#ifndef SEARCHABLE_ARRAY_BAG_HPP
# define SEARCHABLE_ARRAY_BAG_HPP

# include "array_bag.hpp"
# include "searchable_bag.hpp"

// L'heritage multiple combine le stockage du array_bag et l'interface has().
class searchable_array_bag : public array_bag, public searchable_bag
{
	public:
		searchable_array_bag();
		searchable_array_bag(const searchable_array_bag &other);
		searchable_array_bag &operator=(const searchable_array_bag &other);
		~searchable_array_bag();

		bool has(int value) const;
};

#endif
