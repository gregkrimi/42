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
		// Le Brain est alloue avec new : Dog en est responsable et doit le delete.
		Brain* brain;
		
	public:
		Dog();
		// Ces deux fonctions doivent faire une copie profonde du Brain.
		Dog(const Dog& other);
		Dog&	operator=(const Dog& other);
		virtual ~Dog();
		virtual void makeSound() const;

		Brain&		GetBrain();
		const Brain&	GetBrain() const;

};
#pragma endregion

#endif
