#include "Harl.hpp"

// Teste chacun des quatre niveaux de plainte de Harl.
int main(void)
{
	// Create the object on which the complaint methods will be executed.
	Harl harl;

	/*
	 * Test every valid level separately. In exercise 05, one call to
	 * complain() must print only the message associated with that exact level.
	 */
	harl.complain("DEBUG");
	harl.complain("INFO");
	harl.complain("WARNING");
	harl.complain("ERROR");
	return (0);
}
