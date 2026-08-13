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
		Brain*	brain;

	public:
			Cat();
			Cat(const Cat&  other);
			Cat& operator=(const Cat& other);
			virtual	~Cat();
			virtual void makeSound() const;

			Brain&	GetBrain();
			const Brain& GetBrain() const;
};
#pragma endregion

#endif
