#ifndef CAT_HPP
#define CAT_HPP

#pragma region Include
#include "Animal.hpp"
#include "Brain.hpp"
#pragma endregion

#pragma region Class
class Cat : public Animal
{
	private:
		// Le Brain est alloue avec new : Cat en est responsable et doit le delete.
		Brain*	brain;

	public:
			Cat();
			// Ces deux fonctions doivent faire une copie profonde du Brain.
			Cat(const Cat&  other);
			Cat& operator=(const Cat& other);
			virtual	~Cat();
			virtual void makeSound() const;

			Brain&	GetBrain();
			const Brain& GetBrain() const;
};
#pragma endregion

#endif
