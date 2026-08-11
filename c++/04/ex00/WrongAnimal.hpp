#ifndef WRONGANIMAL_HPP
#define WRONGANIMAL_HPP

#pragma region Include
#include <string>
#pragma endregion

#pragma region Class
class WrongAnimal
{
	protected:
		std::string	type;

	public:
		WrongAnimal();
		WrongAnimal(const WrongAnimal& other);
		WrongAnimal& operator=(const WrongAnimal& other);
			virtual ~WrongAnimal();

		void 				makeSound() const;
			std::string	const&	getType() const;
};
#pragma endregion

#endif
