#include "array_bag.hpp"

#include <iostream>

array_bag::array_bag() : data(0), size(0)
{
}

array_bag::array_bag(const array_bag &other) : data(0), size(other.size)
{
	if (size > 0)
		data = new int[size];
	for (int i = 0; i < size; ++i)
		data[i] = other.data[i];
}

array_bag &array_bag::operator=(const array_bag &other)
{
	if (this != &other)
	{
		delete [] data;
		data = 0;
		size = other.size;
		if (size > 0)
			data = new int[size];
		for (int i = 0; i < size; ++i)
			data[i] = other.data[i];
	}
	return (*this);
}

array_bag::~array_bag()
{
	delete [] data;
}

void array_bag::insert(int value)
{
	int *new_data = new int[size + 1];

	for (int i = 0; i < size; ++i)
		new_data[i] = data[i];
	new_data[size] = value;
	delete [] data;
	data = new_data;
	++size;
}

void array_bag::insert(int *values, int count)
{
	for (int i = 0; i < count; ++i)
		insert(values[i]);
}

void array_bag::print() const
{
	for (int i = 0; i < size; ++i)
		std::cout << data[i] << " ";
	std::cout << std::endl;
}

void array_bag::clear()
{
	delete [] data;
	data = 0;
	size = 0;
}
