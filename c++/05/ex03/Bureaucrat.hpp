#ifndef BUREAUCRAT_HPP
	#define BUREAUCRAT_HPP

#include <exception>
#include <iosfwd>
#include <string>

// Une inclusion circulaire se produit si Bureaucrat.hpp inclut AForm.hpp
// et que AForm.hpp inclut aussi Bureaucrat.hpp.
// Exemple : le compilateur commence a lire AForm.hpp, puis entre dans
// Bureaucrat.hpp. Si celui-ci inclut AForm.hpp, sa protection #ifndef empeche
// une deuxieme inclusion, car AForm.hpp est deja en cours de lecture.
// Le compilateur peut alors rencontrer AForm dans Bureaucrat.hpp avant d'avoir
// vu sa declaration : il ne sait pas encore que AForm est une classe.
// La declaration anticipee ci-dessous lui indique que AForm existe, sans la
// definir. Elle suffit notamment pour declarer une reference ou un pointeur.
// Le .cpp doit inclure AForm.hpp lorsqu'il a besoin de sa definition complete,
// par exemple pour appeler ses methodes.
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
				// virtual : permet d'utiliser cette version de what() via std::exception.
				// const char* : donne acces a un texte qu'on ne peut pas modifier.
				// what() : fournit le message d'erreur.
				// const : la fonction ne modifie pas l'objet exception.
				// throw() : (placer apres une fonction) la fonction promet de ne pas lancer d'exception.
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
