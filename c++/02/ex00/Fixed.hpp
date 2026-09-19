#ifndef FIXED_HPP
#define FIXED_HPP

class Fixed
{
	#pragma region Attributs
	private:
		int					_rawBits;
		// static const = Constante commune a tous les objets, sans copie par objet.
		static const int	_fractionalBits = 8;
	#pragma endregion

	public:
		#pragma region Forme canonique orthodoxe
		Fixed(void);
		~Fixed(void);
		Fixed(const Fixed& other);
		Fixed& operator= (const Fixed& other);
		#pragma endregion

		#pragma region Acces aux bits bruts
		int		getRawBits( void ) const;
		void	setRawBits( int const raw );
		#pragma endregion
};
#endif
