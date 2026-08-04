#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>

class Fixed
{
	private:
		int					_rawBits;
		static const int	_fractionalBits = 8;

	public:
		Fixed(void);
		Fixed(const int nbr);
		Fixed(const float nbr);
		~Fixed(void);
		Fixed(const Fixed& other);
		Fixed& 			operator=(const Fixed& other);
		int				getRawBits(void) const;
		void			setRawBits(const int raw);
		float			toFloat( void ) const;
		int				toInt( void ) const;
	};
	std::ostream&	operator<<(std::ostream& output, const Fixed& fixed );

#endif
