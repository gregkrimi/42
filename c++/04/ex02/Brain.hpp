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
		std::string	ideas[100];

	public:
		Brain();
		Brain(const Brain& other);
		Brain&	operator=(const Brain& other);
		~Brain();

		std::string	GetIdea(int i) const;
		void		SetIdea(const std::string& other, int i);

};
#pragma endregion

#endif
