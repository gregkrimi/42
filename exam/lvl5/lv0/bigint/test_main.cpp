#include "bigint.hpp"

#include <iostream>

int main()
{
	const bigint a(42);
	bigint b(21), c, d(1337), e(d);

	std::cout << "a = " << a << std::endl;
	std::cout << "b = " << b << std::endl;
	std::cout << "c = " << c << std::endl;
	std::cout << "d = " << d << std::endl;
	std::cout << "e = " << e << std::endl;
	std::cout << "a + b = " << a + b << std::endl;
	std::cout << "(c += a) = " << (c += a) << std::endl;
	std::cout << "++b = " << ++b << std::endl;
	std::cout << "b++ = " << b++ << std::endl;
	std::cout << "b after b++ = " << b << std::endl;
	std::cout << "(b << 10) + 42 = " << ((b << 10) + 42) << std::endl;
	std::cout << "(d <<= 4) = " << (d <<= 4) << std::endl;
	std::cout << "(d >>= 2) = " << (d >>= (const bigint)2) << std::endl;
	std::cout << "19 + 2 = " << (bigint(19) + bigint(2)) << std::endl;
	std::cout << "0 << 3 = " << (bigint(0) << 3) << std::endl;
	std::cout << "5 > 5 = " << (bigint(5) > bigint(5)) << std::endl;
	std::cout << "5 >= 5 = " << (bigint(5) >= bigint(5)) << std::endl;
	return (0);
}
