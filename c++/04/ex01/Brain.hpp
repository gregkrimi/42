#ifndef BRAIN_HPP
#define BRAIN_HPP

#pragma region Include
#include <string>
#include <iostream>
#pragma endregion

#pragma region 
class Brain
{
	private:
		// Chaque Dog/Cat possede ses propres 100 idees.
		std::string	ideas[100];

	public:
		Brain();
		// Le constructeur de copie et l'operateur = copient les 100 idees.
		Brain(const Brain& other);
		Brain&	operator=(const Brain& other);
		~Brain();

		std::string	GetIdea(int i) const;
		void		SetIdea(const std::string& other, int i);

};
#pragma endregion

#endif
