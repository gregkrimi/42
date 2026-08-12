#ifndef WRONGCAT_HPP
#define WRONGCAT_HPP

#pragma region Include
#include "WrongAnimal.hpp"
#pragma endregion

#pragma region Class
class WrongCat : public WrongAnimal
{
	public:
		WrongCat();
		WrongCat(const WrongCat& other);
		WrongCat& operator=(const WrongCat& other);
		~WrongCat();

			void	makeSound() const;
};
#pragma endregion

#endif
