#include <iostream>
#include "Fixed.hpp"

// Teste la construction, la copie et l'affectation des valeurs brutes de Fixed.
int	main(void)
{
	Fixed a;
	Fixed b(a);
	Fixed c;
	
	c = b;
	std::cout << a.getRawBits() << std::endl;
	std::cout << b.getRawBits() << std::endl;
	std::cout << c.getRawBits() << std::endl;
	return 0;
}