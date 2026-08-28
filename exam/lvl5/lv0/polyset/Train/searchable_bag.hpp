#pragma once

#include "bag.hpp"

// FICHIER FOURNI : ajoute la capacite de rechercher une valeur.
class searchable_bag : virtual public bag
{
	public:
		virtual bool has(int value) const = 0;
};
