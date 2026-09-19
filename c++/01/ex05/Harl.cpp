#include "Harl.hpp"

// Affiche la plainte de Harl au niveau DEBUG.
void	Harl::debug(void)
{
	// Adjacent string literals are automatically joined by the compiler.
	// Splitting this long message keeps the source code readable.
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

// Cherche le niveau et appelle sa methode via un pointeur ; ignore les niveaux inconnus.
void	Harl::complain(std::string level)
{
	/*
	 *     levels[0] == "DEBUG"   -> functions[0] == &Harl::debug
	 *     levels[1] == "INFO"    -> functions[1] == &Harl::info
	 *     levels[2] == "WARNING" -> functions[2] == &Harl::warning
	 *     levels[3] == "ERROR"   -> functions[3] == &Harl::error
	 */
	std::string levels[4] = {
		"DEBUG",
		"INFO",
		"WARNING",
		"ERROR"
	};

	void	(Harl::*functions[4])(void) = {
		&Harl::debug,
		&Harl::info,
		&Harl::warning,
		&Harl::error
	};

	int	i;

	// Look for the string supplied by the caller in the levels array.
	for (i = 0; i < 4; i++)
	{
		if (level == levels[i])
		{
		
			(this->*functions[i])();
			// A level is unique, so there is no reason to continue searching.
			return ;
		}
	}
	// If the loop finishes, the supplied level was unknown: print nothing.
}
