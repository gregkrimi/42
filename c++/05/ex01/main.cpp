#include "Bureaucrat.hpp"
#include "Form.hpp"
#include <iostream>

void	TestForm(std::string name, int	minGradeForSign, int minGradeForExec)
{
	try
	{
		Form	form(name, minGradeForSign, minGradeForExec);
		std::cout 	<< "Form: " << form.GetName() << "\n"
					<< "Grade required to sign: " << form.GetMinGradeForSign() << "\n" 
				  	<< "Grade required to execute: " << form.GetMinGradeForExec() << "\n"
					<< "Signed: " << (form.GetIsSigned() ? "yes" : "no") << std::endl;
		std::cout << "-------------------------------------" << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout	<< "Could not create " << name << ": " << e.what() << std::endl;
		std::cout << "-----------------------------------" << std::endl;
	}
}

void	tryToSign(std::string bureaucratName, int BureaucratGrade, std::string formName,
	int minGradeToSign, int minGradeToExec)
{
	try
	{
		Bureaucrat	bureaucrat(bureaucratName, BureaucratGrade);
		Form		form(formName, minGradeToSign, minGradeToExec);
		bureaucrat.signForm(form);
		std::cout << "Signed: " << (form.GetIsSigned() ? "yes" : "no") << std::endl;
	}
	catch(const std::exception& e)
	{
		std::cout << "Could not create bureaucrat or form: " << e.what() << '\n';
	}
}

void testCopyAndAssignment()
{
	Bureaucrat bureaucrat("Alice", 1);
	Form original("Original", 50, 20);
	Form destination("Destination", 100, 80);

	bureaucrat.signForm(original);
	Form copy(original);
	destination = original;
	std::cout << "Original: " << original << '\n';
	std::cout << "Copy: " << copy << '\n';
	std::cout << "Assignment (destination keeps its name and grades): "
		<< destination << std::endl;
}

int	main(void)
{
	std::cout << "=== Valid forms and grade limits ===" << std::endl;
	TestForm("Impot", 150, 1);
	TestForm("Permis", 1, 150);

	std::cout << "=== Invalid signing grade: 0, then 151 ===" << std::endl;
	TestForm("Signature high", 0, 50);
	TestForm("Signature low", 151, 50);
	std::cout << "=== Invalid execution grade: 0, then 151 ===" << std::endl;
	TestForm("Execution high", 50, 0);
	TestForm("Execution low", 50, 151);

	std::cout << "=== Signing: grade 1 and 50 succeed, 51 fails ===" << std::endl;
	tryToSign("Alice", 1, "Impot", 50, 20);
	tryToSign("Bob", 50, "Impot", 50, 20);
	tryToSign("Lucia", 51, "Impot", 50, 20);
	std::cout << "=== Invalid bureaucrat grade ===" << std::endl;
	tryToSign("Lucia", 151, "Impot", 50, 20);

	std::cout << "=== Copy and assignment ===" << std::endl;
	testCopyAndAssignment();

	return 0;
}
