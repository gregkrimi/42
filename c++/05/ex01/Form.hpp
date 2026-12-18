#ifndef Form_hpp
	#define Form_hpp

#include <string>
#include <exception>
#include <ostream>

// Une inclusion circulaire se produit si Form.hpp inclut Bureaucrat.hpp
// et que Bureaucrat.hpp inclut aussi Form.hpp.
// Exemple : le compilateur commence a lire Form.hpp, puis entre dans
// Bureaucrat.hpp. Si celui-ci inclut Form.hpp, sa protection #ifndef empeche
// une deuxieme inclusion, car Form.hpp est deja en cours de lecture.
// Le compilateur peut alors rencontrer Form dans Bureaucrat.hpp avant d'avoir
// vu sa declaration : il ne sait pas encore que Form est une classe.
// Une declaration anticipee indique qu'une classe existe sans la definir.
// Elle suffit notamment pour declarer une reference ou un pointeur vers elle.
// Ici, elle indique que Bureaucrat existe. Le .cpp doit inclure son header
// lorsqu'il a besoin de sa definition complete, par exemple pour ses methodes.
class Bureaucrat;

class Form
{
	private:
		const std::string 	_name;
		const int			_minGradeForSign;
		const int			_minGradeForExec;
		bool				_isSigned;
	
	public :
		Form();
		Form(const Form& other);
		Form& operator=(const Form& other);
		~Form();
		Form(std::string name, int minGradeForSign, int minGradeForExec);

		const std::string& GetName() const;
		int GetMinGradeForSign() const;
		int GetMinGradeForExec() const;
		bool GetIsSigned() const;

		void beSigned(const Bureaucrat& bureaucrat);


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

};
	std::ostream& operator<<(std::ostream& out, const Form& form);

#endif
