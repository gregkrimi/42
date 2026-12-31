#ifndef AFORM_HPP
	#define AFORM_HPP

#include <string>
#include <exception>
#include <ostream>

// A circular include occurs if AForm.hpp includes Bureaucrat.hpp
// and Bureaucrat.hpp also includes AForm.hpp.
// For example, the compiler starts reading AForm.hpp, then enters
// Bureaucrat.hpp. If that file includes AForm.hpp, its include guard prevents
// a second inclusion because AForm.hpp is already being read.
// The compiler may then encounter AForm in Bureaucrat.hpp before seeing
// its declaration, so it does not yet know that AForm is a class.
// A forward declaration says that a class exists without defining it.
// This is enough to declare a reference or pointer to that class.
// Here, it says that Bureaucrat exists. The .cpp file must include its header
// when it needs the complete definition, for example to call its methods.
class Bureaucrat;

class AForm
{
	private:
		// Members
		const std::string 	_name;
		const int			_minGradeForSign;
		const int			_minGradeForExec;
		bool				_isSigned;

		// Keep the derived class action private so derived classes cannot
		// call it directly. They can override it so execute() calls their version.
		
		virtual void ExecuteAction() const = 0;

	public :
		AForm();
		AForm(const AForm& other);
		AForm& operator=(const AForm& other);
		// The destructor must be virtual.
		virtual ~AForm();
		AForm(std::string name, int minGradeForSign, int minGradeForExec);

		const std::string& GetName() const;
		int GetMinGradeForSign() const;
		int GetMinGradeForExec() const;
		bool GetIsSigned() const;

		void beSigned(const Bureaucrat& bureaucrat);

		// Checks the grade and whether the form is signed.
		void execute(const Bureaucrat& bureaucrat) const;

	class GradeTooLowException : public std::exception
	{
		public:
			virtual const char* what() const throw();
	};

	class GradeTooHighException : public std::exception
	{
		public:
			virtual const char* what() const throw();
	};

	class FormNotSignedException : public std::exception
	{
		public:
			virtual const char* what() const throw();
	};

};
	std::ostream& operator<<(std::ostream& out, const AForm& form);

#endif
