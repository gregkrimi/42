#include "Bureaucrat.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

void testPresidentialPardon()
{
	Bureaucrat chef("Chef", 1);
	Bureaucrat grade5("Grade 5", 5);
	Bureaucrat grade6("Grade 6", 6);
	Bureaucrat grade25("Grade 25", 25);
	Bureaucrat grade26("Grade 26", 26);

	PresidentialPardonForm pardon("Trump");

	std::cout << "\n--- Executing an unsigned form ---" << std::endl;
	try
	{
		pardon.execute(chef);
		std::cout << "Error: an exception was expected." << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Expected error: " << e.what() << std::endl;
	}

	std::cout << "\n--- Signing with an insufficient grade ---" << std::endl;
	try
	{
		// Grade 25 or higher is required: from 1 to 25.
		pardon.beSigned(grade26);
		std::cout << "Error: an exception was expected." << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Expected error: " << e.what() << std::endl;
	}

	std::cout << "\n--- Signing with the required grade ---" << std::endl;
	try
	{
		pardon.beSigned(grade25);
		std::cout << pardon << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Unexpected error: " << e.what() << std::endl;
	}

	std::cout << "\n--- Executing with an insufficient grade ---" << std::endl;
	try
	{
		// Grade 5 or higher is required: from 1 to 5.
		pardon.execute(grade6);
		std::cout << "Error: an exception was expected." << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Expected error: " << e.what() << std::endl;
	}

	std::cout << "\n--- Executing with the required grade ---" << std::endl;
	try
	{
		pardon.execute(grade5);
	}
	catch (const std::exception& e)
	{
		std::cout << "Unexpected error: " << e.what() << std::endl;
	}
}

void testRobotomy()
{
	Bureaucrat chef("Chef", 1);
	RobotomyRequestForm robotomy("Wali");
	std::cout << "\n--- RobotomyRequestForm ---" << std::endl;
	try
	{
		robotomy.beSigned(chef);
		robotomy.execute(chef);
	}
	catch (const std::exception& e)
	{
		std::cout << "Unexpected error: " << e.what() << std::endl;
	}
}

void testShrubbery()
{
	Bureaucrat chef("Chef", 1);
	ShrubberyCreationForm jardin("test_jardin");
	std::cout << "\n--- ShrubberyCreationForm ---" << std::endl;
	try
	{
		jardin.beSigned(chef);
		jardin.execute(chef);
	}
	catch (const std::exception& e)
	{
		std::cout << "Unexpected error: " << e.what() << std::endl;
	}
}

void testExecuteForm()
{
	Bureaucrat chef("Chef", 1);
	Bureaucrat grade6("Grade 6", 6);
	PresidentialPardonForm pardon("Trump");
	ShrubberyCreationForm fichierInvalide("/dev/null/arbre");

	std::cout << "\n--- executeForm : unsigned form ---" << std::endl;
	chef.executeForm(pardon); // Expected failure: the form is unsigned.

	pardon.beSigned(chef);
	std::cout << "\n--- executeForm : insufficient grade ---" << std::endl;
	grade6.executeForm(pardon); // Expected failure: grade 5 is required.

	std::cout << "\n--- executeForm : successful execution ---" << std::endl;
	chef.executeForm(pardon);

	std::cout << "\n--- executeForm : unable to open file ---" << std::endl;
	fichierInvalide.beSigned(chef);
	// /dev/null is a file, so a tree cannot be created inside it.
	chef.executeForm(fichierInvalide);
}

int main()
{
	// Seed the random number generator based on the current time,
	// once for the robotomy tests.
	std::srand(std::time(NULL));

	// Each test is protected so an invalid grade in a constructor
	// does not prevent the other tests from running.
	try
	{
		testPresidentialPardon();
	}
	catch (const std::exception& e)
	{
		std::cout << "Error in PresidentialPardon test: " << e.what() << std::endl;
	}

	try
	{
		testRobotomy();
	}
	catch (const std::exception& e)
	{
		std::cout << "Error in Robotomy test: " << e.what() << std::endl;
	}

	try
	{
		testShrubbery();
	}
	catch (const std::exception& e)
	{
		std::cout << "Error in Shrubbery test: " << e.what() << std::endl;
	}

	try
	{
		testExecuteForm();
	}
	catch (const std::exception& e)
	{
		std::cout << "Error in executeForm test: " << e.what() << std::endl;
	}
	return 0;
}
