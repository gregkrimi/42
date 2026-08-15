#ifndef MATERIASOURCE_HPP
#define MATERIASOURCE_HPP

#pragma region Include
#include <string>
#include "IMateriaSource.hpp"
#pragma endregion

#pragma region Declaration
class AMateria;
#pragma endregion

#pragma region Class
class MateriaSource : public IMateriaSource
{
	private:
		// La source conserve au maximum quatre modeles de Materias. Ces modeles
		// servent uniquement a creer de nouveaux objets avec clone().
		AMateria* Templates[4];

	public:
		MateriaSource();
		MateriaSource(const MateriaSource& other);
		virtual ~MateriaSource();
		MateriaSource& operator=(const MateriaSource& other);

		virtual void learnMateria(AMateria* m);
		virtual AMateria* createMateria(std::string const & type);
};
#pragma endregion

#endif
