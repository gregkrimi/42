#include "Intern.hpp"
#include <string>
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "iostream"

Intern::Intern()
{

}
Intern::Intern(const Intern& other)
{
	(void) other;
}
Intern& Intern::operator=(const Intern& other)
{
	(void) other;
	return (*this);
}
Intern::~Intern()
{

}

AForm*	CreateRobotomy(const std::string& target)
{
	return (new RobotomyRequestForm(target));
}
AForm* CreatePardon(const std::string& target)
{
    return (new PresidentialPardonForm(target));
}

AForm* CreateShrubbery(const std::string& target)
{
    return (new ShrubberyCreationForm(target));
}

AForm* Intern::makeForm(const std::string& name, const std::string& target)
{
	FormEntry forms[] = {
		{"robotomy request", &CreateRobotomy},
		{"presidential pardon", &CreatePardon},
		{"shrubbery creation", &CreateShrubbery}
	};

	for (int i = 0; i < 3; i++)
	{
		if (name == forms[i].name)
		{
			std::cout << "Intern creates " << name << std::endl;
			return (forms[i].create(target)); //  same as (*forms[i].create)(target);
		}
	}	
	std::cout << "Intern: unknown form name \"" << name << "\"." << std::endl;
	return (NULL);

}
