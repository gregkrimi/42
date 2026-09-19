#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongCat.hpp"
#include <iostream>

// Compare les sons avec et sans methodes virtuelles, puis teste les copies.
int main(void)
{
	std::cout << "=== Subject polymorphism test ===" << std::endl;
	const Animal* meta = new Animal();
	const Animal* dog = new Dog();
	const Animal* cat = new Cat();

	std::cout << dog->getType() << ": ";
	dog->makeSound();
	std::cout << cat->getType() << ": ";
	cat->makeSound();
	std::cout << meta->getType() << ": ";
	meta->makeSound();

	delete cat;
	delete dog;
	delete meta;

	std::cout << std::endl;
	std::cout << "=== Canonical form tests ===" << std::endl;
	Dog originalDog;
	Dog copiedDog(originalDog);
	Dog assignedDog;
	assignedDog = originalDog;
	originalDog = originalDog;

	Cat originalCat;
	Cat copiedCat(originalCat);
	Cat assignedCat;
	assignedCat = originalCat;
	originalCat = originalCat;

	std::cout << copiedDog.getType() << ": ";
	copiedDog.makeSound();
	std::cout << assignedCat.getType() << ": ";
	assignedCat.makeSound();

	std::cout << std::endl;
	std::cout << "=== Wrong polymorphism test ===" << std::endl;
	WrongCat originalWrongCat;
	WrongCat copiedWrongCat(originalWrongCat);
	WrongCat assignedWrongCat;
	assignedWrongCat = originalWrongCat;
	assignedWrongCat = assignedWrongCat;

	WrongCat* wrongCat = new WrongCat();
	WrongAnimal* wrongAnimal = wrongCat;

	std::cout << wrongAnimal->getType() << " through WrongAnimal*: ";
	wrongAnimal->makeSound();
	std::cout << wrongCat->getType() << " directly: ";
	wrongCat->makeSound();
	delete wrongAnimal;

	return (0);
}
