#include "ClapTrap.hpp"

// Affiche un titre pour separer les differentes etapes des tests.
static void	printTest(const std::string& title)
{
	std::cout << "\n========== " << title << " ==========\n";
}

// Teste les actions et copies de ClapTrap, puis les cas sans vie ou energie.
int	main(void)
{
	printTest("BASIC ACTIONS");
	ClapTrap basic("Basic");
	basic.attack("a skag");
	basic.takeDamage(4);
	basic.beRepaired(2);

	printTest("ORTHODOX CANONICAL FORM");
	ClapTrap original("Original");
	ClapTrap copy(original);
	ClapTrap assigned("Assigned");
	assigned = original;
	copy.attack("copy target");
	assigned.attack("assigned target");

	printTest("NO ENERGY");
	ClapTrap tired("Tired");
	for (int i = 0; i < 10; ++i)
		tired.attack("the energy counter");
	tired.attack("one target too many");
	tired.beRepaired(5);

	printTest("NO HIT POINTS");
	ClapTrap destroyed("Destroyed");
	destroyed.takeDamage(10);
	destroyed.attack("a target after death");
	destroyed.beRepaired(5);
	destroyed.takeDamage(1);

	printTest("OVERKILL DAMAGE");
	ClapTrap overkill("Overkill");
	overkill.takeDamage(42);
	overkill.attack("a target after overkill");
	overkill.beRepaired(42);

	printTest("DESTRUCTION ORDER");
	return (0);
}
