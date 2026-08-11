#ifndef CAT_HPP
#define CAT_HPP

#pragma region Include
#include "Animal.hpp"
#pragma endregion

#pragma region Class
class Cat : public Animal
{
	public:
			Cat();
			Cat(const Cat&  other);
			Cat& operator=(const Cat& other);
			virtual	~Cat();
				virtual void makeSound() const;
};
#pragma endregion

#endif
