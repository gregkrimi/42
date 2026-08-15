#ifndef CURE_HPP
#define CURE_HPP

#pragma region Include
#include "AMateria.hpp"
#pragma endregion

#pragma region Declaration
class ICharacter;
#pragma endregion

#pragma region Class
class Cure : public AMateria
{
	public:
		Cure();
		Cure(const Cure& other);
		virtual ~Cure();
		Cure& operator=(const Cure& other);

		virtual AMateria* clone() const;
		virtual void use(ICharacter& target);
};
#pragma endregion

#endif
