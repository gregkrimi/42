#ifndef ICHARACTER_HPP
#define ICHARACTER_HPP

#pragma region Include
#include <string>
#pragma endregion


#pragma region Declaration
// ICharacter utilise seulement un pointeur AMateria* : le compilateur a uniquement
// besoin de savoir que la classe existe. Cette declaration anticipee suffit donc ici
// et evite l'inclusion circulaire ICharacter.hpp <-> AMateria.hpp. La definition
// complete de AMateria devra etre incluse dans Character.cpp lorsqu'elle y est utilisee.
class AMateria;
#pragma endregion

#pragma region Class
// Le sujet impose cette interface exacte, sans forme canonique explicite. Aucun
// ICharacter.cpp n'est necessaire : le destructeur est deja implemente avec {}, et
// les fonctions virtuelles pures (= 0) seront implementees par Character.cpp.
class ICharacter
{
	public:
			// Permet la destruction complete d'un personnage via un pointeur ICharacter.
			virtual ~ICharacter() {} // Ecriture directement imposee par le sujet.
		// Impose aux personnages de fournir leur nom par reference constante.
		virtual std::string const & getName() const = 0;
		// Definit l'operation d'ajout d'une Materia a l'inventaire du personnage.
		virtual void equip(AMateria* m) = 0;
		// Definit le retrait d'une Materia de l'inventaire sans la detruire.
		virtual void unequip(int idx) = 0;
		// Definit l'utilisation d'une Materia de l'inventaire sur une cible.
		virtual void use(int idx, ICharacter& target) = 0;
};
#pragma endregion

#endif
