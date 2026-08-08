#include "ScavTrap.hpp"

static void	printTest(const std::string& title)
{
	std::cout << std::endl;
	std::cout << "========== " << title << " ==========" << std::endl;
}

static void	testBasicActions(void)
{
	printTest("BASIC SCAVTRAP ACTIONS");
	// La construction appelle d'abord ClapTrap, puis ScavTrap.
	ScavTrap	keeper("Serena");

	// attack() est redefinie par ScavTrap, les autres actions sont heritees.
	keeper.attack("an intruder");
	// Capacite propre a ScavTrap : elle ne consomme pas d'energie.
	keeper.guardGate();
	keeper.takeDamage(35);
	keeper.beRepaired(10);
	// A la fin de la fonction : destruction de ScavTrap, puis de ClapTrap.
}

static void	testCanonicalForm(void)
{
	printTest("ORTHODOX CANONICAL FORM");
	ScavTrap	original("Original");
	// Construction d'un nouvel objet a partir d'un objet existant.
	ScavTrap	copy(original);
	ScavTrap	assigned("Assigned");

	// Affectation entre deux objets qui existent deja.
	assigned = original;
	// Les copies doivent conserver les statistiques de l'objet original.
	copy.attack("copy target");
	assigned.attack("assigned target");
}

static void	testNoHitPoints(void)
{
	printTest("NO HIT POINTS");
	ScavTrap	destroyed("Destroyed");

	// ScavTrap commence avec 100 HP : ces degats le mettent a zero.
	destroyed.takeDamage(100);
	// Un objet sans HP ne peut ni attaquer ni se reparer.
	destroyed.attack("a target after destruction");
	destroyed.beRepaired(20);
}

int	main(void)
{
	testBasicActions();
	testCanonicalForm();
	testNoHitPoints();

	printTest("END OF TESTS");
	return (0);
}
