#ifndef IMATERIASOURCE_HPP
#define IMATERIASOURCE_HPP

#pragma region Include
#include <string>
#pragma endregion

#pragma region Declaration
// L'interface utilise uniquement des pointeurs AMateria* : une declaration anticipee
// suffit dans ce header. La definition complete sera incluse dans MateriaSource.cpp.
class AMateria;
#pragma endregion

#pragma region Class
// Le sujet impose cette interface exacte, sans forme canonique explicite. Aucun
// IMateriaSource.cpp n'est necessaire : le destructeur est deja implemente avec {},
// et les fonctions virtuelles pures (= 0) seront implementees par MateriaSource.cpp.
class IMateriaSource
{
	public:
		virtual ~IMateriaSource() {} // Ecriture directement imposee par le sujet.
		virtual void learnMateria(AMateria*) = 0;
		virtual AMateria* createMateria(std::string const & type) = 0;
};
#pragma endregion

#endif
