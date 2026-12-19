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

	std::cout << "\n--- Execution d'un formulaire non signe ---" << std::endl;
	try
	{
		pardon.execute(chef);
		std::cout << "Erreur : une exception etait attendue." << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur attendue : " << e.what() << std::endl;
	}

	std::cout << "\n--- Signature avec un grade insuffisant ---" << std::endl;
	try
	{
		// Il faut le grade 25 ou un grade superieur : de 1 a 25.
		pardon.beSigned(grade26);
		std::cout << "Erreur : une exception etait attendue." << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur attendue : " << e.what() << std::endl;
	}

	std::cout << "\n--- Signature avec le grade exact ---" << std::endl;
	try
	{
		pardon.beSigned(grade25);
		std::cout << pardon << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur inattendue : " << e.what() << std::endl;
	}

	std::cout << "\n--- Execution avec un grade insuffisant ---" << std::endl;
	try
	{
		// Il faut le grade 5 ou un grade superieur : de 1 a 5.
		pardon.execute(grade6);
		std::cout << "Erreur : une exception etait attendue." << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur attendue : " << e.what() << std::endl;
	}

	std::cout << "\n--- Execution avec le grade exact ---" << std::endl;
	try
	{
		pardon.execute(grade5);
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur inattendue : " << e.what() << std::endl;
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
		std::cout << "Erreur inattendue : " << e.what() << std::endl;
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
		std::cout << "Erreur inattendue : " << e.what() << std::endl;
	}
}

void testExecuteForm()
{
	Bureaucrat chef("Chef", 1);
	Bureaucrat grade6("Grade 6", 6);
	PresidentialPardonForm pardon("Trump");
	ShrubberyCreationForm fichierInvalide("/dev/null/arbre");

	std::cout << "\n--- executeForm : formulaire non signe ---" << std::endl;
	chef.executeForm(pardon); // Echec attendu : formulaire non signe.

	pardon.beSigned(chef);
	std::cout << "\n--- executeForm : grade insuffisant ---" << std::endl;
	grade6.executeForm(pardon); // Echec attendu : grade 5 requis.

	std::cout << "\n--- executeForm : execution reussie ---" << std::endl;
	chef.executeForm(pardon);

	std::cout << "\n--- executeForm : fichier impossible a ouvrir ---" << std::endl;
	fichierInvalide.beSigned(chef);
	// /dev/null est un fichier, donc on ne peut pas creer d'arbre dedans.
	chef.executeForm(fichierInvalide);
}

int main()
{
	// Initialise le generateur une seule fois pour les robotomies.
	std::srand(std::time(NULL));

	// Chaque test est protege : un grade invalide dans un constructeur
	// ne doit pas empecher les autres tests de s'executer.
	try
	{
		testPresidentialPardon();
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur dans le test PresidentialPardon : " << e.what() << std::endl;
	}

	try
	{
		testRobotomy();
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur dans le test Robotomy : " << e.what() << std::endl;
	}

	try
	{
		testShrubbery();
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur dans le test Shrubbery : " << e.what() << std::endl;
	}

	try
	{
		testExecuteForm();
	}
	catch (const std::exception& e)
	{
		std::cout << "Erreur dans le test executeForm : " << e.what() << std::endl;
	}
	return 0;
}
