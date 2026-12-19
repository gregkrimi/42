#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm(): _name("Default"), _minGradeForSign(1), _minGradeForExec(1), _isSigned(false)
{

}
AForm::AForm(const AForm& other): _name(other._name), _minGradeForSign(other._minGradeForSign),
	_minGradeForExec(other._minGradeForExec), _isSigned(other._isSigned)
{

}
AForm& AForm::operator=(const AForm& other)
{
	if (this != &other)
	{
		// Seul _isSigned peut changer : le nom et les grades sont const.
		// Ils sont initialises a la creation et gardent leurs valeurs ici.
		_isSigned = other._isSigned;
	}
	return (*this);
}
AForm::~AForm()
{

}
AForm::AForm(std::string name, int minGradeForSign, int minGradeForExec): _name(name), _minGradeForSign(minGradeForSign),
	_minGradeForExec(minGradeForExec), _isSigned(false)
{
	if (_minGradeForSign <= 0)
		throw GradeTooHighException();

	else if (_minGradeForSign >= 151)
		throw GradeTooLowException();

	if (_minGradeForExec <= 0)
		throw GradeTooHighException();

	else if (_minGradeForExec >= 151)
		throw GradeTooLowException();

}


const std::string& AForm::GetName() const
{
	return (_name);
}
int AForm::GetMinGradeForSign() const
{
	return (_minGradeForSign);
}
int AForm::GetMinGradeForExec() const
{
	return (_minGradeForExec);
}
bool AForm::GetIsSigned() const
{
	return (_isSigned);
}

const char* AForm::GradeTooHighException::what() const throw()
{
	return ("Grade is too high");
}

const char* AForm::GradeTooLowException::what() const throw()
{
	return ("Grade is too low");
}

const char* AForm::FormNotSignedException::what() const throw()
{
	return ("Form is not signed");
}

void AForm::beSigned(const Bureaucrat& bureaucrat)
{
	if (bureaucrat.getGrade() > _minGradeForSign)
		throw GradeTooLowException();
	_isSigned = true;
}

void AForm::execute(const Bureaucrat& bureaucrat) const
{
	if (_isSigned == false)
		throw FormNotSignedException();
	if (bureaucrat.getGrade() > _minGradeForExec)
		throw GradeTooLowException();
	
	// est virtual donc sera redefini ds les filles.
	// est private dc ne peut pas etre appeler par les filles car : 
	// ya les verifications a faire avant dc seulement execute peut l appeler.
	ExecuteAction();
}

std::ostream& operator<<(std::ostream& out, const AForm& form)
{
    out << "Name: " << form.GetName()
        << ", signed: " << (form.GetIsSigned() ? "yes" : "no")
        << ", grade to sign: " << form.GetMinGradeForSign()
        << ", grade to execute: " << form.GetMinGradeForExec();
    return out;
}
