#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#pragma region Include
#include <string>
#pragma endregion

#pragma region Class
class Animal
{
	protected:
		// protected : Dog et Cat peuvent modifier le type, mais pas le main.
		std::string		type;

	public:
	Animal();
	Animal(const Animal& other);
	Animal& operator=(const Animal& other);
	// A retenir : le destructeur doit etre virtuel si on delete un Dog/Cat
	// a travers un pointeur Animal*. Sinon, le destructeur derive peut ne pas etre appele.
	virtual ~Animal();
	// virtual active le polymorphisme : avec Animal* animal = new Dog(),
	// animal->makeSound() appelle Dog::makeSound().
	virtual void makeSound() const;
	std::string const& getType() const;
};
#pragma endregion

#endif
