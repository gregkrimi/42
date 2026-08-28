#include "searchable_array_bag.hpp"
#include "searchable_tree_bag.hpp"
#include "set.hpp"

#include <cstdlib>
#include <iostream>

// FICHIER FOURNI : main de test present dans l'enonce complet.
int main(int argc, char **argv)
{
	searchable_bag *tree;
	searchable_bag *array;
	int values[] = {1, 2, 3, 4};

	if (argc == 1)
		return (1);
	tree = new searchable_tree_bag;
	array = new searchable_array_bag;
	for (int i = 1; i < argc; ++i)
	{
		tree->insert(std::atoi(argv[i]));
		array->insert(std::atoi(argv[i]));
	}
	tree->print();
	array->print();
	for (int i = 1; i < argc; ++i)
	{
		std::cout << tree->has(std::atoi(argv[i])) << std::endl;
		std::cout << array->has(std::atoi(argv[i])) << std::endl;
		std::cout << tree->has(std::atoi(argv[i]) - 1) << std::endl;
		std::cout << array->has(std::atoi(argv[i]) - 1) << std::endl;
	}
	tree->clear();
	array->clear();
	const searchable_array_bag tmp(
		static_cast<searchable_array_bag &>(*array));
	tmp.print();
	tmp.has(1);
	set array_set(*array);
	set tree_set(*tree);
	for (int i = 1; i < argc; ++i)
	{
		tree_set.insert(std::atoi(argv[i]));
		array_set.insert(std::atoi(argv[i]));
		array_set.has(std::atoi(argv[i]));
		array_set.print();
		array_set.get_bag().print();
		tree_set.print();
		array_set.clear();
		array_set.insert(values, 4);
		std::cout << std::endl;
	}
	return (0);
}
