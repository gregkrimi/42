#include "Cat.hpp"
#include "Dog.hpp"
#include <iostream>

// Teste le polymorphisme et verifie que les copies ont des Brain independants.
int main(void)
{
	std::cout << "\n=== ANIMAL ARRAY ===" << std::endl;
	const int size = 4;
	// Un pointeur Animal* peut pointer vers un Dog ou un Cat :
	// cela permet de ranger differents animaux dans un meme tableau.
	Animal* animals[size];

	for (int i = 0; i < size; i++)
	{
		if (i < size / 2)
			animals[i] = new Dog();
		else
			animals[i] = new Cat();
	}

	std::cout << "\nSounds:" << std::endl;
	for (int i = 0; i < size; i++)
	{
		std::cout << animals[i]->getType() << ": ";
		// makeSound est virtual : le son depend du vrai objet (Dog ou Cat),
		// et non du type du pointeur (Animal*).
		animals[i]->makeSound();
	}

	std::cout << "\nDeletion through Animal pointers:" << std::endl;
	// Le destructeur de Animal est virtual : delete appelle d'abord ~Dog/~Cat,
	// puis ~Animal. Le Brain est donc correctement libere.
	for (int i = 0; i < size; i++)
		delete animals[i];

	std::cout << "\n=== DOG DEEP COPY ===" << std::endl;
	{
		Dog original;
		original.GetBrain().SetIdea("The original dog wants to eat", 0);

		Dog copy(original);
		copy.GetBrain().SetIdea("The copied dog wants to sleep", 0);

		// Si les deux phrases sont differentes, la copie est bien profonde :
		// modifier le Brain de copy n'a pas modifie celui de original.
		std::cout << "Original: "
			<< original.GetBrain().GetIdea(0) << std::endl;
		std::cout << "Copy:     "
			<< copy.GetBrain().GetIdea(0) << std::endl;
	}

	std::cout << "\n=== CAT DEEP ASSIGNMENT ===" << std::endl;
	{
		Cat original;
		original.GetBrain().SetIdea("The original cat wants to climb", 0);

		Cat copy;
		copy = original;
		copy.GetBrain().SetIdea("The copied cat wants to sleep", 0);

		// Meme verification, cette fois pour l'operateur d'affectation.
		std::cout << "Original: "
			<< original.GetBrain().GetIdea(0) << std::endl;
		std::cout << "Copy:     "
			<< copy.GetBrain().GetIdea(0) << std::endl;
	}

	return (0);
}
