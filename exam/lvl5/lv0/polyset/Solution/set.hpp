/*
 * EXERCICE POLYSET
 * Creer un wrapper autour d'un searchable_bag. Il doit proposer les operations
 * d'un bag, permettre la recherche et refuser l'insertion des doublons.
 * Toutes les classes doivent respecter la forme canonique et le const.
 */

#ifndef SET_HPP
# define SET_HPP

# include "searchable_bag.hpp"

// set est un wrapper : il reutilise un searchable_bag existant et empeche
// l'insertion d'une valeur qui y est deja presente.
class set
{
	private:
		// set n'est pas proprietaire du sac et ne doit donc pas le delete.
		searchable_bag*	_bag;

	public:
		set();
		set(searchable_bag &source);
		set(const set &other);
		set &operator=(const set &other);
		~set();

		void insert(int value);
		void insert(int *values, int count);
		void print() const;
		void clear();
		bool has(int value) const;

		searchable_bag &get_bag();
		const searchable_bag &get_bag() const;
};

#endif
