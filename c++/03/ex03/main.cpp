#include "DiamondTrap.hpp"

// Affiche un titre pour separer les differentes etapes des tests.
static void	printSection(const std::string& title)
{
	std::cout << "\n========== " << title << " ==========" << std::endl;
}

// Teste les deux noms, les capacites heritees et les copies de DiamondTrap.
int	main(void)
{
	printSection("CONSTRUCTION ET IDENTITE");
	DiamondTrap bob("Bob");
	bob.whoAmI();

	printSection("CAPACITES HERITEES");
	// attack() doit venir de ScavTrap et afficher les 30 degats de FragTrap.
	bob.attack("Junjun");
	bob.guardGate();
	bob.highFivesGuys();
	bob.takeDamage(30);
	bob.beRepaired(10);

	printSection("CONSTRUCTEUR DE COPIE");
	DiamondTrap copy(bob);
	copy.whoAmI();
	copy.attack("Copy target");

	printSection("OPERATEUR D'AFFECTATION");
	DiamondTrap assigned("Temporary");
	assigned = bob;
	assigned.whoAmI();
	assigned.attack("Assigned target");

	printSection("CONSTRUCTEUR PAR DEFAUT");
	DiamondTrap defaultRobot;
	defaultRobot.whoAmI();
	defaultRobot.attack("Default target");

	printSection("OBJET DETRUIT");
	DiamondTrap destroyed("Fragile");
	destroyed.takeDamage(100);
	destroyed.attack("Nobody");
	destroyed.beRepaired(10);

	printSection("DESTRUCTION EN ORDRE INVERSE");
	return (0);
}
