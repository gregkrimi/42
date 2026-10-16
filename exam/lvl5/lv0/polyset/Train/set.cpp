#include "set.hpp"

#include <cstdlib>

set::set()
:bag(NULL)
{

}
set::set(searchable_bag& bag)
:bag(&bag)
{

}
set::~set()
{

}
set::set(const set& set)
{
	this->bag = set.bag;
}
set& set::operator=(const set& other)
{
	if (this != &other)
	{
		this->bag = other.bag;
	}
	return (*this);
}
void set::insert(int value)
{
	if (bag != NULL && !(has(value)))
		bag->insert(value);
}
void set::insert(int *values, int count)
{
	if (bag != NULL)
	{
	
		for (int i = 0; i < count; i++)
		{
			insert(values[i]);
		}
	}
}
void set::print() const
{
	if (bag != NULL)
	{
		bag->print();
	}
}
void set::clear()
{
	if (bag != NULL)
	{
		bag->clear();
	}
}
bool set::has(int value) const
{
	if (bag != NULL)
	{
		return (bag->has(value));
	}
	return (false);
}

searchable_bag&	set::get_bag()
{
	return (*bag);
}
const searchable_bag& set::get_bag()const
{
	return (*bag);
}