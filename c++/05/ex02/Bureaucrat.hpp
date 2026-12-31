#ifndef BUREAUCRAT_HPP
	#define BUREAUCRAT_HPP

#include <exception>
#include <iosfwd>
#include <string>

// A circular include occurs if Bureaucrat.hpp includes AForm.hpp
// and AForm.hpp also includes Bureaucrat.hpp.
// For example, the compiler starts reading AForm.hpp, then enters
// Bureaucrat.hpp. If that file includes AForm.hpp, its include guard prevents
// a second inclusion because AForm.hpp is already being read.
// The compiler may then encounter AForm in Bureaucrat.hpp before seeing
// its declaration, so it does not yet know that AForm is a class.
// The forward declaration below says that AForm exists without defining it.
// This is enough to declare a reference or pointer to that class.
// The .cpp file must include AForm.hpp when it needs the complete definition,
// for example to call its methods.
class AForm;

class Bureaucrat
{
	private:
		const std::string _name;
		int			_grade;

	public:
		Bureaucrat();
		Bureaucrat(const Bureaucrat& other);
		Bureaucrat& operator=(const Bureaucrat& other);
		~Bureaucrat();
		Bureaucrat(const std::string& name, int grade);

		const std::string& getName() const;
		int	getGrade() const;

		void	IncrementGrade();
		void	DecrementGrade();

		class GradeTooHighException : public std::exception
		{
			public:
				// virtual: allows this what() version to be used through std::exception.
				// const char*: provides access to text that cannot be modified.
				// what(): provides the error message.
				// const: the function does not modify the exception object.
				// throw(): promises that the function will not throw an exception.
				virtual const char* what() const throw();
		};

		class GradeTooLowException : public std::exception
		{
			public:
				virtual const char* what() const throw();
		};

		void signForm(AForm& form) const;
		void executeForm(const AForm& aform) const; 


};
	std::ostream& operator<<(std::ostream& out, const Bureaucrat& bureaucrat);

#endif
