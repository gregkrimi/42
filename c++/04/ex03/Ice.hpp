#ifndef ICE_HPP
#define ICE_HPP

#pragma region Include
#include "AMateria.hpp"
#pragma endregion

#pragma region Declaration
class ICharacter;
#pragma endregion

#pragma region Class
class Ice : public AMateria
{
	public:
		Ice();
		Ice(const Ice& other);
		virtual ~Ice();
		Ice& operator=(const Ice& other);

		virtual AMateria* clone() const;
		virtual void use(ICharacter& target);
};
#pragma endregion

#endif
