/*
 * EXERCICE POLYSET
 * Deleguer les operations au searchable_bag enveloppe. Avant chaque insertion,
 * utiliser has() afin que chaque valeur ne soit presente qu'une seule fois.
 */

#include "set.hpp"

// Le constructeur par defaut ne possede encore aucun sac a envelopper.
set::set() : _bag(0)
{
}

// On conserve l'adresse du vrai sac : toutes les operations lui sont deleguees.
set::set(searchable_bag& source) : _bag(&source)
{
}

// La copie reste un wrapper vers le meme sac ; elle ne duplique pas celui-ci.
set::set(const set& other) : _bag(other._bag)
{
}

set &set::operator=(const set& other)
{
	if (this != &other)
		_bag = other._bag;
	return (*this);
}

// Le sac appartient au code qui l'a cree, donc rien n'est libere ici.
set::~set()
{
}

void set::insert(int value)
{
	// C'est ce test avant insertion qui transforme le bag en veritable set.
	if (_bag != 0 && !_bag->has(value))
		_bag->insert(value);
}

void set::insert(int *values, int count)
{
	// Il faut passer par insert(int) pour filtrer chaque doublon du tableau.
	for (int i = 0; _bag != 0 && i < count; ++i)
		insert(values[i]);
}

void set::print() const
{
	if (_bag != 0)
		_bag->print();
}

void set::clear()
{
	if (_bag != 0)
		_bag->clear();
}

bool set::has(int value) const
{
	if (_bag == 0)
		return (false);
	return (_bag->has(value));
}

searchable_bag &set::get_bag()
{
	return (*_bag);
}

const searchable_bag &set::get_bag() const
{
	return (*_bag);
}
