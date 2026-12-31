#include "Form.hpp"
#include "Bureaucrat.hpp"

Form::Form(): _name("Default"), _minGradeForSign(1), _minGradeForExec(1), _isSigned(false)
{

}
Form::Form(const Form& other): _name(other._name), _minGradeForSign(other._minGradeForSign),
	_minGradeForExec(other._minGradeForExec), _isSigned(other._isSigned)
{

}
Form& Form::operator=(const Form& other)
{
	if (this != &other)
	{
		// Seul _isSigned peut changer : le nom et les grades sont const.
		// Ils sont initialises a la creation et gardent leurs valeurs ici.
		_isSigned = other._isSigned;
	}
	return (*this);
}
Form::~Form()
{

}
Form::Form(std::string name, int minGradeForSign, int minGradeForExec): _name(name), _minGradeForSign(minGradeForSign),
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


const std::string& Form::GetName() const
{
	return (_name);
}
int Form::GetMinGradeForSign() const
{
	return (_minGradeForSign);
}
int Form::GetMinGradeForExec() const
{
	return (_minGradeForExec);
}
bool Form::GetIsSigned() const
{
	return (_isSigned);
}

const char* Form::GradeTooHighException::what() const throw()
{
	return ("Grade is too high");
}

const char* Form::GradeTooLowException::what() const throw()
{
	return ("Grade is too low");
}

void Form::beSigned(const Bureaucrat& bureaucrat)
{
	if (bureaucrat.GetGrade() > _minGradeForSign)
		throw GradeTooLowException();
	_isSigned = true;
}


std::ostream& operator<<(std::ostream& out, const Form& form)
{
    out << "Name: " << form.GetName()
        << ", signed: " << (form.GetIsSigned() ? "yes" : "no")
        << ", grade to sign: " << form.GetMinGradeForSign()
        << ", grade to execute: " << form.GetMinGradeForExec();
    return out;
}

