#pragma region Include
#include <iostream>
#include "MateriaSource.hpp"
#include "Character.hpp"
#include "Ice.hpp"
#include "Cure.hpp"
#pragma endregion

// Teste la creation, l'equipement, l'utilisation et les copies des Materias.
int main()
{
	#pragma region Subject_Test
	std::cout << "=== Test du sujet ===" << std::endl;

	IMateriaSource* src = new MateriaSource();
	Ice* 	ice = new Ice();
	Cure*	cure = new Cure();
	src->learnMateria(ice);
	src->learnMateria(cure);

	ICharacter* me = new Character("me");
	AMateria* tmp = src->createMateria("ice");
	me->equip(tmp);
	tmp = src->createMateria("cure");
	me->equip(tmp);

	ICharacter* bob = new Character("bob");
	me->use(0, *bob);
	me->use(1, *bob);
	#pragma endregion

	#pragma region Invalid_Cases
	std::cout << "\n=== Indices invalides et cases vides : aucune sortie attendue ===" << std::endl;
	me->use(-1, *bob);
	me->use(2, *bob);
	me->use(4, *bob);

	AMateria* unknown = src->createMateria("fire");
	if (unknown == 0)
		std::cout << "Le type fire est inconnu." << std::endl;
	#pragma endregion

	#pragma region Deep_Copy
	std::cout << "\n=== Copies profondes ===" << std::endl;
	{
		Character original("original");
		original.equip(src->createMateria("ice"));

		Character copied(original);
		Character assigned("assigned");
		assigned = original;

		original.use(0, *bob);
		copied.use(0, *bob);
		assigned.use(0, *bob);
		original = original; // Test de l'auto-affectation.
	}
	#pragma endregion

	#pragma region Unequip_Test
	std::cout << "\n=== Unequip : aucune utilisation apres le retrait ===" << std::endl;
	{
		Character holder("holder");
		AMateria* dropped = src->createMateria("cure");
		holder.equip(dropped);
		holder.unequip(0);
		holder.use(0, *bob);

		// unequip() ne delete pas la Materia : son adresse sauvegardee permet
		// de la liberer ici sans provoquer de fuite de memoire.
		delete dropped;
	}
	#pragma endregion

	#pragma region Capacity_Test
	std::cout << "\n=== Inventaire plein ===" << std::endl;
	{
		Character full("full");
		for (int i = 0; i < 4; i++)
		{
			if (i % 2 == 0)
				full.equip(src->createMateria("ice"));
			else
				full.equip(src->createMateria("cure"));
		}

		AMateria* rejected = src->createMateria("ice");
		full.equip(rejected);
		// L'inventaire est plein : full n'a pas pris possession de rejected.
		delete rejected;

		full.use(0, *bob);
		full.use(3, *bob);
	}
	#pragma endregion

	delete bob;
	delete me;
	delete src;
	return (0);
}
