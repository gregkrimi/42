#include "RobotomyRequestForm.hpp"

#include <cstdlib>
#include <iostream>

RobotomyRequestForm::RobotomyRequestForm() : 
	AForm("RobotomyRequestForm", 72, 45), _target("Target_Default")
{

}
RobotomyRequestForm::RobotomyRequestForm(const std::string& target) : 
	AForm("RobotomyRequestForm", 72, 45), _target(target)
{

}
RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm& other) : 
	AForm(other), _target(other._target)
{

}
RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm& other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return (*this);
}
RobotomyRequestForm::~RobotomyRequestForm()
{

}
void RobotomyRequestForm::ExecuteAction() const
{
	// rand() generates a number; % 2 gives the remainder, either 0 or 1.
	int resultat = std::rand() % 2;

	if (resultat == 0)
		std::cout << "Brrrrrr... drilling noises!\n" << _target 
			<< " has been robotomized successfully." << std::endl;

	else
		std::cout << "Brrrrrr... drilling noises!\n" 
			<< "Robotomy failed for " << _target << "." << std::endl;
}