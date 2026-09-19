#ifndef AMATERIA_HPP
#define AMATERIA_HPP

#pragma region Include
#include <string>
#pragma endregion

#pragma region Declaration
// AMateria utilise seulement une reference ICharacter& : le compilateur a uniquement
// besoin de savoir que la classe existe. Cette declaration anticipee suffit donc ici
// et evite l'inclusion circulaire AMateria.hpp <-> ICharacter.hpp. La definition
// complete de ICharacter devra etre incluse dans AMateria.cpp si elle y est utilisee.
class ICharacter;
#pragma endregion

#pragma region Class
class AMateria
{
	protected:
		std::string Type;
		
	public:
		AMateria();
		AMateria(std::string const & type);
		AMateria(const AMateria& other);
		virtual ~AMateria();
		AMateria& operator=(const AMateria& other);
		std::string const & getType() const; //Returns the materia type
		// Impose aux classes derivees de creer et retourner une copie independante.
		virtual AMateria* clone() const = 0;
		virtual void use(ICharacter& target);
};
#pragma endregion

#endif
