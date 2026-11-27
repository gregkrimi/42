#include "set.hpp"

set::set() : _bag(0)
{
}

set::set(searchable_bag &other) : _bag(&other)
{

}

set::set(const set& other): _bag(other._bag) 
{

}


set &set::operator=(const set &other)
{
	if (this != &other)
	{
		_bag = other._bag;
	}
	return (*this);
}

set::~set()
{
	
}

void set::insert(int value)
{
	if (_bag != 0 && !_bag->has(value))
	{
		_bag->insert(value);
	}
}

void set::insert(int *values, int count)
{
	for (int i = 0; _bag != 0 && i < count; i++)
		insert(values[i]);
}

void set::print() const
{
	if (_bag != 0)
	{
		_bag->print();
	}
}

void set::clear()
{
	if (_bag != 0)
	{
		_bag->clear();
	}
}
bool set::has(int value) const
{
	if (_bag == 0)
		return (false);
	return (_bag->has(value));
	
}

searchable_bag& set::get_bag()
{
	
		return (*_bag);
	
}
const searchable_bag& set::get_bag() const
{

		return (*_bag);
	
}