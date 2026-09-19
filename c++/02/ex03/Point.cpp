#include "Point.hpp"

#pragma region Constructeur Destructeur and =
/*
 * _x et _y sont const : ils doivent etre construits dans la liste
 * d'initialisation. Il serait trop tard pour leur affecter une valeur
 * une fois entre dans le corps du constructeur.
 */
Point::Point()
: _x(0), _y(0)
{

}
// Construit un point en convertissant les coordonnees fournies en Fixed.
Point::Point(const float x, const float y)
: _x(x), _y(y)
{

}
// Construit un point avec une copie des deux coordonnees de l'autre point.
Point::Point(const Point& other)
: _x(other._x), _y(other._y)
{

}
// Termine la vie du point ; ses deux coordonnees sont detruites automatiquement.
Point::~Point()
{

}
// Conserve le point tel quel, car ses coordonnees constantes ne sont pas modifiables.
Point&	Point::operator=(const Point& other)
{
	// Ne pas faire "*this = other" ici : cela rappellerait cet operateur
	// en boucle. _x et _y etant const, ils ne peuvent pas etre reaffectes.
	(void)other;
	
	return(*this);
}

#pragma endregion
#pragma region getter
/*
 * Le const apres () promet de ne pas modifier Point et autorise l'appel sur
 * un Point const. Le retour const& evite une copie sans permettre de modifier
 * les coordonnees privees a travers la reference.
 */
const Fixed&	Point::get_point_x() const
{
	return (this->_x);
}
// Retourne la coordonnee y par reference constante.
const Fixed&		Point::get_point_y() const
{
	return (this->_y);
}
#pragma endregion
