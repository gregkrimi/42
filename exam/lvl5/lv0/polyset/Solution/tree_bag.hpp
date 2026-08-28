#pragma once

#include "bag.hpp"

// FICHIER FOURNI : implementation avec un arbre binaire de recherche.
class tree_bag : virtual public bag
{
	protected:
		struct node
		{
			node	*l;
			node	*r;
			int		value;
		};
		node *tree;

	public:
		tree_bag();
		tree_bag(const tree_bag &other);
		tree_bag &operator=(const tree_bag &other);
		~tree_bag();

		node *extract_tree();
		void set_tree(node *new_tree);
		virtual void insert(int value);
		virtual void insert(int *values, int count);
		virtual void print() const;
		virtual void clear();

	private:
		static void destroy_tree(node *current);
		static void print_node(node *current);
		static node *copy_node(node *current);
};
