#ifndef SET_HPP
	#define SET_HPP

#include "searchable_bag.hpp"

class set
{
	private:
		searchable_bag*	_bag;
	
		public:
		set();
		set(const set &other);
		set(searchable_bag& other);
		set &operator=(const set &other);
		~set();

		bool has(int value) const;

		void insert(int value);
		void insert(int *values, int count);
		void print() const;
		void clear();

		searchable_bag& get_bag();
		const searchable_bag& get_bag() const;
};


#endif