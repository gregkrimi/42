#include "Intern.hpp"
#include "AForm.hpp"
#include <iostream>
#include "Bureaucrat.hpp"

int main()
{
	Intern intern;
	AForm* form;

	form = intern.makeForm("robotomy request", "Marvin");
	if (form != NULL)
	{
		std::cout << "Created: " << form->GetName() << std::endl;
		delete form;
	}

	form = intern.makeForm("presidential pardon", "Marvin");
	if (form != NULL)
	{
		try
		{
			Bureaucrat bureaucrat("Marvin", 1);
			form->beSigned(bureaucrat);
			form->execute(bureaucrat);
			std::cout << "Created: " << form->GetName() << std::endl;
			
		}
		catch(const std::exception& e)
		{
			std::cout << e.what() << '\n';
		}
		delete form;
	}
		

		

	form = intern.makeForm("shrubbery creation", "garden");
	if (form != NULL)
	{
		std::cout << "Created: " << form->GetName() << std::endl;
		delete form;
	}

	form = intern.makeForm("unknown form", "nobody");
	if (form == NULL)
		std::cout << "The form name is unknown." << std::endl;

	return (0);
}
