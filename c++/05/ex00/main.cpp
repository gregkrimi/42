#include "Bureaucrat.hpp"
#include <iostream>



void BureaucratTest(int Grade)
{
	std::string name = "Alice";
	// 1er test
	try
	{
		Bureaucrat bureaucrat(name, Grade);
		std::cout << bureaucrat <<  name <<" Is Valid !\n" << std::endl;
		bureaucrat.IncrementGrade();
		std::cout << bureaucrat << std::endl;
		bureaucrat.DecrementGrade();
		std::cout << bureaucrat << std::endl;
		bureaucrat.DecrementGrade();
		std::cout << bureaucrat << std::endl; 
		
		
	}
	catch(const std::exception& e)
	{
		std::cout << name << " : " << e.what() << '\n';
	
	}
	
}

void testCopieEtAffectation()
{
	Bureaucrat alice("Alice", 3);
	Bureaucrat copie(alice);
	Bureaucrat bob("Bob", 50);

	bob = alice;
	std::cout << "Copie : " << copie;
	std::cout << "Affectation : " << bob;
}

int	main(void)
{
    BureaucratTest(150);
    BureaucratTest(1);
    BureaucratTest(0);
    BureaucratTest(151);
    BureaucratTest(3);
	testCopieEtAffectation();
    return 0;
}
