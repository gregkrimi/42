#ifndef SET_HPP
	#define SET_HPP

#include "searchable_bag.hpp"

class set
{
	private:
		searchable_bag* bag;

	public:
		set();
		set(const set& other);
		set& operator=(const set& other);
		~set();

		set(searchable_bag& other);

		void insert(int value);
		void insert(int *values, int count);
		void print() const;
		void clear();

		bool has(int value) const;

		searchable_bag& get_bag();
		const searchable_bag& get_bag() const;
};


#endif