#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#pragma region Include
#include <string>
#pragma endregion

#pragma region Class
class Animal
{
	protected:
		std::string		type;

	public:
	Animal();
	Animal(const Animal& other);
	Animal& operator=(const Animal& other);
	// Le destructeur reste virtual pour detruire correctement Dog/Cat
	// lorsqu'ils sont manipules avec un pointeur Animal*.
	virtual ~Animal();
	// A retenir : "= 0" rend cette fonction virtuelle pure.
	// Animal devient abstraite, mais impose makeSound() a ses classes derivees.
	virtual void makeSound() const = 0;
	std::string const& getType() const;
};
#pragma endregion

#endif
