#include "Harl.hpp"

// Affiche la plainte de Harl au niveau DEBUG.
void	Harl::debug(void)
{
	std::cout << "I love having extra bacon for my "
		"7XL-double-cheese-triple-pickle-special-ketchup burger. "
		"I really do!" << std::endl;
}

// Affiche la plainte de Harl au niveau INFO.
void	Harl::info(void)
{
	std::cout << "I cannot believe adding extra bacon costs more money. "
		"You didn't put enough bacon in my burger! If you did, "
		"I wouldn't be asking for more!" << std::endl;
}

// Affiche la plainte de Harl au niveau WARNING.
void	Harl::warning(void)
{
	std::cout << "I think I deserve to have some extra bacon for free. "
		"I've been coming for years, whereas you started working here "
		"just last month." << std::endl;
}

// Affiche la plainte de Harl au niveau ERROR.
void	Harl::error(void)
{
	std::cout << "This is unacceptable! I want to speak to the manager now."
		<< std::endl;
}

// Affiche le message prevu pour un niveau de plainte inconnu.
void	Harl::unknown(void)
{
	std::cout << "[ Probably complaining about insignificant problems ]"
		<< std::endl;
}

// Utilise le switch pour afficher le niveau demande et tous les niveaux plus graves.
void	Harl::complain(std::string arg)
{
	enum Level
	{
		DEBUG,
		INFO,
		WARNING,
		ERROR,
		UNKNOWN
	};

	std::string names[4] = {
		"DEBUG",
		"INFO",
		"WARNING",
		"ERROR"
	};
	int My_level = UNKNOWN;


	//-------------------------------------
	int	i;
	for (i = 0; i < 4; i++)
	{
		if (arg == names[i])
		{
			My_level = i;
		}
	}
	switch (My_level)
	{
		case DEBUG:
			std::cout << "[ DEBUG ]" << std::endl;
			debug();
			std::cout << std::endl;
			// fall through

		case INFO:
			std::cout << "[ INFO ]" << std::endl;
			info();
			std::cout << std::endl;
			// fall through

		case WARNING:
			std::cout << "[ WARNING ]" << std::endl;
			warning();
			std::cout << std::endl;
			// fall through

		case ERROR:
			std::cout << "[ ERROR ]" << std::endl;
			error();
			break;

		case UNKNOWN:
			unknown();
			break;
	}
}
