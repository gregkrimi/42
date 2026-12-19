#ifndef AFORM_HPP
	#define AFORM_HPP

#include <string>
#include <exception>
#include <ostream>

// Une inclusion circulaire se produit si AForm.hpp inclut Bureaucrat.hpp
// et que Bureaucrat.hpp inclut aussi AForm.hpp.
// Exemple : le compilateur commence a lire AForm.hpp, puis entre dans
// Bureaucrat.hpp. Si celui-ci inclut AForm.hpp, sa protection #ifndef empeche
// une deuxieme inclusion, car AForm.hpp est deja en cours de lecture.
// Le compilateur peut alors rencontrer AForm dans Bureaucrat.hpp avant d'avoir
// vu sa declaration : il ne sait pas encore que AForm est une classe.
// Une declaration anticipee indique qu'une classe existe sans la definir.
// Elle suffit notamment pour declarer une reference ou un pointeur vers elle.
// Ici, elle indique que Bureaucrat existe. Le .cpp doit inclure son header
// lorsqu'il a besoin de sa definition complete, par exemple pour ses methodes.
class Bureaucrat;

class AForm
{
	private:
		//attributs
		const std::string 	_name;
		const int			_minGradeForSign;
		const int			_minGradeForExec;
		bool				_isSigned;

		// lance l action de la classe fille. en private car
		// les filles ne doivent pas l appleler directement
		// mais elles peuvent la redefinir pour que execute appeler la version fille.
		virtual void ExecuteAction() const = 0;

	public :
		AForm();
		AForm(const AForm& other);
		AForm& operator=(const AForm& other);
		// ne pas oublier de mettre le destructeur en virtual
		virtual ~AForm();
		AForm(std::string name, int minGradeForSign, int minGradeForExec);

		const std::string& GetName() const;
		int GetMinGradeForSign() const;
		int GetMinGradeForExec() const;
		bool GetIsSigned() const;

		void beSigned(const Bureaucrat& bureaucrat);

		// sert a verifier le grade  et si le form est signer.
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
