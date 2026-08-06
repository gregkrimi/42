#include "Point.hpp"

static void	run_test(const char* name, const Point& a, const Point& b,
					const Point& c, float x, float y, bool expected)
{
	std::cout << "\n[TEST] " << name << std::endl;
	Point	point(x, y);
	bool	result = bsp(a, b, c, point);

	std::cout << "result:   " << result << std::endl;
	std::cout << "expected: " << expected << std::endl;
	std::cout << (result == expected ? "[OK]" : "[FAIL]") << std::endl;
}

int	main(void)
{
	Point	a(0.0f, 0.0f);
	Point	b(5.0f, 0.0f);
	Point	c(0.0f, 5.0f);

	std::cout << std::boolalpha;
	std::cout << "Triangle: A(0, 0), B(5, 0), C(0, 5)" << std::endl;

	run_test("inside", a, b, c, 1.0f, 1.0f, true);
	run_test("inside with reversed vertices", a, c, b, 1.0f, 1.0f, true);
	run_test("inside with decimal coordinates", a, b, c,
		1.25f, 2.5f, true);
	run_test("outside past the diagonal", a, b, c, 4.0f, 4.0f, false);
	run_test("outside on the left", a, b, c, -1.0f, 1.0f, false);
	run_test("on horizontal edge AB", a, b, c, 2.0f, 0.0f, false);
	run_test("on diagonal edge BC", a, b, c, 2.0f, 3.0f, false);
	run_test("on vertex A", a, b, c, 0.0f, 0.0f, false);

	return (0);
}
