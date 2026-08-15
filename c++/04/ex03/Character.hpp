#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#pragma region Include
#include <string>
#include "ICharacter.hpp"
#pragma endregion

#pragma region Declaration
class AMateria;
#pragma endregion

#pragma region Class
class Character : public ICharacter
{
	private:
		// Le sujet construit chaque Character avec un nom. Il faut le conserver pour que
		// getName() puisse le retourner aux Materias lorsqu'elles affichent leur cible.
		std::string Name;
		// AMateria est abstraite : on ne peut pas creer un tableau d'objets AMateria.
		// Les pointeurs permettent de stocker differents types derives (Ice, Cure, etc.)
		// dans le meme inventaire et de representer un emplacement vide avec 0.
		AMateria* Inventory[4];

	public:
		Character();
		Character(std::string const & name);
		Character(const Character& other);
		virtual ~Character();
		Character& operator=(const Character& other);

		std::string const & getName() const;
		void equip(AMateria* m);
		void unequip(int idx);
		void use(int idx, ICharacter& target);
};
#pragma endregion

#endif
