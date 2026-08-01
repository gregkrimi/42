#include "Harl.hpp"

void	Harl::debug(void)
{
	// Adjacent string literals are automatically joined by the compiler.
	// Splitting this long message keeps the source code readable.
	std::cout << "I love having extra bacon for my "
		"7XL-double-cheese-triple-pickle-special-ketchup burger. "
		"I really do!" << std::endl;
}

void	Harl::info(void)
{
	std::cout << "I cannot believe adding extra bacon costs more money. "
		"You didn't put enough bacon in my burger! If you did, "
		"I wouldn't be asking for more!" << std::endl;
}

void	Harl::warning(void)
{
	std::cout << "I think I deserve to have some extra bacon for free. "
		"I've been coming for years, whereas you started working here "
		"just last month." << std::endl;
}

void	Harl::error(void)
{
	std::cout << "This is unacceptable! I want to speak to the manager now."
		<< std::endl;
}

void	Harl::complain(std::string level)
{
	/*
	 * This first array contains every accepted input string.
	 * Its order is important because each index is linked to the same index
	 * in the functions array below:
	 *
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

	/*
	 * Read the declaration from the variable name outwards:
	 *
	 *     functions                    name of the variable
	 *     functions[4]                 an array containing four elements
	 *     Harl::*functions[4]          each element points to a Harl method
	 *     void (Harl::*functions[4])() each method returns void and takes
	 *                                  no argument
	 *
	 * A pointer to a member function is different from a regular function
	 * pointer: it identifies a method, but it still needs a Harl object on
	 * which that method will be executed.
	 */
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
			/*
			 * functions[i] selects the correct pointer to a member method.
			 * this points to the current Harl object.
			 * ->* binds that method pointer to the current object.
			 * The final () executes the resulting bound method.
			 *
			 * The parentheses are required because the method must be bound
			 * before it can be called:
			 *
			 *     (this->*functions[i])();
			 */
			(this->*functions[i])();
			// A level is unique, so there is no reason to continue searching.
			return ;
		}
	}
	// If the loop finishes, the supplied level was unknown: print nothing.
}
