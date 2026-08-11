#ifndef DOG_HPP
#define DOG_HPP

#pragma region Include
#include "Animal.hpp"
#pragma endregion

#pragma region Class
class Dog : public Animal
{
	public:
		Dog();
		Dog(const Dog& other);
		Dog&	operator=(const Dog& other);
		virtual ~Dog();
		virtual void makeSound() const;

};
#pragma endregion

#endif
