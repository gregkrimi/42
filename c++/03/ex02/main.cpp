#include "FragTrap.hpp"

// Affiche une ligne vide puis le titre de la prochaine etape du test.
void	ft_print(const std::string& texte)
{
	std::cout << std::endl;
	std::cout << texte << std::endl;
}

// Epuise les 100 points de vie d'un FragTrap puis tente de le faire agir.
void	testHitPoints(void)
{
	ft_print("========== 100 HIT POINTS ==========");
	FragTrap	tank("Tank");

	tank.takeDamage(100);
	tank.attack("a target");
	tank.beRepaired(10);
}

// Epuise les 100 points d'energie d'un FragTrap puis tente une attaque de plus.
void	testEnergyPoints(void)
{
	ft_print("========== 100 ENERGY POINTS ==========");
	FragTrap	battery("Battery");
	unsigned int	i;

	i = 0;
	while (i < 100)
	{
		battery.attack("a target");
		i++;
	}
	battery.attack("a target without energy");
}

// Teste les actions, les copies et les limites de vie et d'energie de FragTrap.
int	main(void)
{
	ft_print("========== ACTIONS ==========");
	FragTrap	robot("Fraggy");

	robot.attack("a target");
	robot.takeDamage(20);
	robot.beRepaired(10);
	robot.highFivesGuys();

	ft_print("========== CANONICAL FORM ==========");
	FragTrap	copy(robot);
	FragTrap	assigned;

	assigned = robot;
	copy.highFivesGuys();
	assigned.highFivesGuys();

	testHitPoints();
	testEnergyPoints();

	ft_print("========== DESTRUCTION ==========");
	return (0);
}
