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
		Fixed(const Fixed& other);
		~Fixed(void);
		#pragma endregion

		#pragma region Operateur affectation
		Fixed&	operator=(const Fixed& other);
		#pragma endregion

		#pragma region Operateurs arithmetiques
		Fixed	operator+(const Fixed& other) const;
		Fixed	operator-(const Fixed& other) const;
		Fixed	operator/(const Fixed& other) const;
		Fixed	operator*(const Fixed& other) const;
		#pragma endregion

		#pragma region Incrementations et decrementations
		Fixed	&operator++(void);
		Fixed	operator++(int);
		Fixed	&operator--(void);
		Fixed	operator--(int);
		#pragma endregion

		#pragma region Minimum et maximum
		static	Fixed			&min(Fixed& a, Fixed& b);
		static	Fixed const		&min(const Fixed& a, const Fixed& b);
		
		static	Fixed			&max(Fixed& a, Fixed& b);
		static	Fixed const		&max(const Fixed& a, const Fixed& b);
		#pragma endregion

		#pragma region Operateurs de comparaison
		bool	operator<(const Fixed& other) const;
		bool	operator<=(const Fixed& other) const;
		bool	operator>(const Fixed& other) const;
		bool	operator>=(const Fixed& other) const;
		bool	operator==(const Fixed& other) const;
		bool	operator!=(const Fixed& other) const;
		#pragma endregion

		#pragma region Acces et conversions
		int		getRawBits(void) const;
		void	setRawBits(const int raw);
		float	toFloat(void) const;
		int		toInt(void) const;
		#pragma endregion
};

#pragma region Operateur de flux
std::ostream&	operator<<(std::ostream& output, const Fixed& fixed);
#pragma endregion

#endif
