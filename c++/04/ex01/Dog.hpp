#ifndef DOG_HPP
#define DOG_HPP

#pragma region Include
#include "Animal.hpp"
#include "Brain.hpp"
#pragma endregion

#pragma region Class
class Dog : public Animal
{
	private:
		Brain* brain;
		
	public:
		Dog();
		Dog(const Dog& other);
		Dog&	operator=(const Dog& other);
		virtual ~Dog();
		virtual void makeSound() const;

		Brain&		GetBrain();
		const Brain&	GetBrain() const;

};
#pragma endregion

#endif
