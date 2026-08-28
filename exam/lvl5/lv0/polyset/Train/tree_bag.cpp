#include "tree_bag.hpp"

#include <iostream>

tree_bag::tree_bag() : tree(0)
{
}

tree_bag::tree_bag(const tree_bag &other) : tree(copy_node(other.tree))
{
}

tree_bag &tree_bag::operator=(const tree_bag &other)
{
	if (this != &other)
	{
		destroy_tree(tree);
		tree = copy_node(other.tree);
	}
	return (*this);
}

tree_bag::~tree_bag()
{
	destroy_tree(tree);
}

tree_bag::node *tree_bag::extract_tree()
{
	node *result = tree;

	tree = 0;
	return (result);
}

void tree_bag::set_tree(node *new_tree)
{
	destroy_tree(tree);
	tree = new_tree;
}

void tree_bag::insert(int value)
{
	node *new_node = new node;

	new_node->value = value;
	new_node->l = 0;
	new_node->r = 0;
	if (tree == 0)
	{
		tree = new_node;
		return ;
	}
	node *current = tree;
	while (true)
	{
		if (value < current->value)
		{
			if (current->l == 0)
			{
				current->l = new_node;
				return ;
			}
			current = current->l;
		}
		else if (value > current->value)
		{
			if (current->r == 0)
			{
				current->r = new_node;
				return ;
			}
			current = current->r;
		}
		else
		{
			delete new_node;
			return ;
		}
	}
}

void tree_bag::insert(int *values, int count)
{
	for (int i = 0; i < count; ++i)
		insert(values[i]);
}

void tree_bag::print() const
{
	print_node(tree);
	std::cout << std::endl;
}

void tree_bag::clear()
{
	destroy_tree(tree);
	tree = 0;
}

void tree_bag::destroy_tree(node *current)
{
	if (current != 0)
	{
		destroy_tree(current->l);
		destroy_tree(current->r);
		delete current;
	}
}

void tree_bag::print_node(node *current)
{
	if (current != 0)
	{
		print_node(current->l);
		std::cout << current->value << " ";
		print_node(current->r);
	}
}

tree_bag::node *tree_bag::copy_node(node *current)
{
	if (current == 0)
		return (0);
	node *copy = new node;
	copy->value = current->value;
	copy->l = copy_node(current->l);
	copy->r = copy_node(current->r);
	return (copy);
}
