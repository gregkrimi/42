#include "Cat.hpp"
#include "Dog.hpp"
#include <iostream>

// Manipule Dog et Cat via Animal abstraite, puis teste les copies de Brain.
int main(void)
{
	std::cout << "\n=== ABSTRACT CLASS ===" << std::endl;

	// Animal animal;
	// Cette ligne ne compile pas car Animal est une classe abstraite.
	// On peut cependant utiliser Animal* pour pointer vers un Dog ou un Cat.
	Animal* animals[2];
	animals[0] = new Dog();
	animals[1] = new Cat();

	// Grace a virtual, chaque objet utilise son propre makeSound().
	for (int i = 0; i < 2; i++)
	{
		std::cout << animals[i]->getType() << ": ";
		animals[i]->makeSound();
	}

	// Le destructeur de Animal est virtual : les destructeurs de Dog et Cat
	// sont appeles et leurs Brain sont correctement liberes.
	for (int i = 0; i < 2; i++)
		delete animals[i];

	std::cout << "\n=== DOG COPY CONSTRUCTOR ===" << std::endl;
	Dog originalDog;
	originalDog.GetBrain().SetIdea("original dog idea", 0);

	// La copie profonde cree un nouveau Brain independant.
	Dog copiedDog(originalDog);
	copiedDog.GetBrain().SetIdea("copied dog idea", 0);

	std::cout << "Original: "
		<< originalDog.GetBrain().GetIdea(0) << std::endl;
	std::cout << "Copy:     "
		<< copiedDog.GetBrain().GetIdea(0) << std::endl;

	std::cout << "\n=== CAT COPY ASSIGNMENT ===" << std::endl;
	Cat originalCat;
	originalCat.GetBrain().SetIdea("original cat idea", 0);

	Cat copiedCat;
	copiedCat = originalCat;
	copiedCat.GetBrain().SetIdea("copied cat idea", 0);

	// Si les deux textes sont differents, les Brain ne sont pas partages.
	std::cout << "Original: "
		<< originalCat.GetBrain().GetIdea(0) << std::endl;
	std::cout << "Copy:     "
		<< copiedCat.GetBrain().GetIdea(0) << std::endl;

	return (0);
}
