#ifndef HARL_HPP
#define HARL_HPP


#include <iostream>
#include <string>

class Harl
{
	private:
		/*
		 * All four functions have exactly the same signature. This is important
		 * because they will be stored together in one array of pointers to
		 * member functions inside complain().
		 */
		void debug( void );
		void info( void );
		void warning( void );
		void error( void );

	public:
		/*
		 * Search for the requested level and call its associated private method.
		 * An unknown level does not match anything, so no message is printed.
		 */
		void	complain( std::string level );
};


#endif
