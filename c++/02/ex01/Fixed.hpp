#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>

class Fixed
{
	#pragma region Attributs
	private:
		int					_rawBits;
		static const int	_fractionalBits = 8;
	#pragma endregion

	public:
		#pragma region Constructeurs et destructeur
		Fixed(void);
		Fixed(const int nbr);
		Fixed(const float nbr);
		~Fixed(void);
		Fixed(const Fixed& other);
		#pragma endregion

		#pragma region Operateur affectation
		Fixed& 			operator=(const Fixed& other);
		#pragma endregion

		#pragma region Acces aux bits bruts
		int				getRawBits(void) const;
		void			setRawBits(const int raw);
		#pragma endregion

		#pragma region Conversions
		float			toFloat( void ) const;
		int				toInt( void ) const;
		#pragma endregion
};

#pragma region Operateur de flux
std::ostream&	operator<<(std::ostream& output, const Fixed& fixed );
#pragma endregion

#endif
