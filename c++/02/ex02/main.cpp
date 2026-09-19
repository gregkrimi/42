#include <iostream>
#include "Fixed.hpp"

// Teste les calculs, comparaisons, incrementations et min/max de Fixed.
int	main(void)
{
	std::cout << "\n===== CANONICAL FORM AND CONVERSIONS =====\n";
	Fixed	original(42.42f);
	Fixed	copy(original);
	Fixed	assigned;

	assigned = original;
	std::cout << "original: " << original << std::endl;
	std::cout << "copy:     " << copy << std::endl;
	std::cout << "assigned: " << assigned << std::endl;
	std::cout << "toFloat:  " << original.toFloat() << std::endl;
	std::cout << "toInt:    " << original.toInt() << std::endl;

	int rawBits = original.getRawBits();
	Fixed rawCopy;
	rawCopy.setRawBits(rawBits);
	std::cout << "copy made with raw bits: " << rawCopy << std::endl;

	std::cout << "\n===== COMPARISONS =====\n";
	Fixed	small(2);
	Fixed	large(3);
	Fixed	equalToSmall(2);

	std::cout << std::boolalpha;
	std::cout << "2 <  3: " << (small < large) << " (expected true)\n";
	std::cout << "2 <= 3: " << (small <= large) << " (expected true)\n";
	std::cout << "3 >  2: " << (large > small) << " (expected true)\n";
	std::cout << "3 >= 2: " << (large >= small) << " (expected true)\n";
	std::cout << "2 == 2: " << (small == equalToSmall) << " (expected true)\n";
	std::cout << "2 != 3: " << (small != large) << " (expected true)\n";
	std::cout << std::noboolalpha;

	std::cout << "\n===== ARITHMETIC =====\n";
	Fixed	left(5.5f);
	Fixed	right(2);
	Fixed	sum(left + right);
	Fixed	difference(left - right);
	Fixed	product(left * right);
	Fixed	quotient(left / right);

	std::cout << "5.5 + 2 = " << sum << " (expected 7.5)\n";
	std::cout << "5.5 - 2 = " << difference << " (expected 3.5)\n";
	std::cout << "5.5 * 2 = " << product << " (expected 11)\n";
	std::cout << "5.5 / 2 = " << quotient << " (expected 2.75)\n";

	std::cout << "\n===== INCREMENT AND DECREMENT =====\n";
	Fixed	counter;
	Fixed	returnedValue;

	std::cout << "initial value: " << counter << std::endl;
	returnedValue = ++counter;
	std::cout << "++counter returned " << returnedValue
		<< ", counter is " << counter << std::endl;
	returnedValue = counter++;
	std::cout << "counter++ returned " << returnedValue
		<< ", counter is " << counter << std::endl;
	returnedValue = --counter;
	std::cout << "--counter returned " << returnedValue
		<< ", counter is " << counter << std::endl;
	returnedValue = counter--;
	std::cout << "counter-- returned " << returnedValue
		<< ", counter is " << counter << std::endl;

	std::cout << "\n===== NON-CONST MIN AND MAX =====\n";
	Fixed&	minimum = Fixed::min(small, large);
	Fixed&	maximum = Fixed::max(small, large);

	std::cout << "min(2, 3): " << minimum << " (expected 2)\n";
	std::cout << "max(2, 3): " << maximum << " (expected 3)\n";

	std::cout << "\n===== CONST MIN AND MAX =====\n";
	Fixed const	constSmall(4);
	Fixed const	constLarge(8);
	Fixed const&	constMinimum = Fixed::min(constSmall, constLarge);
	Fixed const&	constMaximum = Fixed::max(constSmall, constLarge);

	std::cout << "min(4, 8): " << constMinimum << " (expected 4)\n";
	std::cout << "max(4, 8): " << constMaximum << " (expected 8)\n";

	std::cout << "\n===== SUBJECT EXAMPLE =====\n";
	Fixed		a;
	Fixed const	b(Fixed(5.05f) * Fixed(2));

	std::cout << a << std::endl;
	std::cout << ++a << std::endl;
	std::cout << a << std::endl;
	std::cout << a++ << std::endl;
	std::cout << a << std::endl;
	std::cout << b << std::endl;
	std::cout << Fixed::max(a, b) << std::endl;
	return (0);
}
