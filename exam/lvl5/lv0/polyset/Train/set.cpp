#include "set.hpp"

set::set()
:bag(0)
{

}

set::set(const set& other)
:	bag(other.bag)
{

}


set& set::operator=(const set& other)
{
	if (this != &other)
	{
		bag = other.bag;
	}
	return (*this);
}
set::~set()

{

}

set::set(searchable_bag& other)
: bag(&other)
{

}

void set::insert(int value)
{
	if (bag != 0)
	{
		if (!(bag->has(value)))
			bag->insert(value);
	}
}
void set::insert(int *values, int count)
{
	if (bag != 0 && count > 0)
	{
		for (int i = 0; i < count; i++)
		{
			if (!(bag->has(values[i])))
			{
				bag->insert(values[i]);
			}
		}
	}
}
void set::print() const
{
	if (bag != 0)
		bag->print();
}
void set::clear()
{
	if (bag != 0)
 		bag->clear();
}

bool set::has(int value) const
{
		if (bag == 0)
			return (false);
		return (bag->has(value));
}

searchable_bag& set::get_bag()
{
	return(*bag);
}

const searchable_bag& set::get_bag() const
{
	return (*bag);
}