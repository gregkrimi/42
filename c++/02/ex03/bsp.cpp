#include "Point.hpp"

/*
 * Un vecteur represente le deplacement entre deux points :
 * AB = (Bx - Ax, By - Ay) et AP = (Px - Ax, Py - Ay).
 * Le determinant ABx * APy - ABy * APx indique ou se trouve P
 * par rapport au vecteur oriente A -> B :
 *   det == 0 : P est sur la ligne ;
 *   det > 0  : P est du cote gauche ;
 *   det < 0  : P est du cote droit.
 */
where_is_the_point	ft_get_point_side(const Point& a, const Point& b, const Point& point)
{
	double	ab_x;
	double	ab_y;
	double	ap_x;
	double	ap_y;
	double	det;

	// Calcule en double depuis les valeurs brutes pour eviter les arrondis de Fixed.
	// Leur facteur 256 commun ne change pas le signe du determinant.
	ab_x = static_cast<double>(b.get_point_x().getRawBits()) - a.get_point_x().getRawBits();
	ab_y = static_cast<double>(b.get_point_y().getRawBits()) - a.get_point_y().getRawBits();
	ap_x = static_cast<double>(point.get_point_x().getRawBits()) - a.get_point_x().getRawBits();
	ap_y = static_cast<double>(point.get_point_y().getRawBits()) - a.get_point_y().getRawBits();
	det = ab_x * ap_y - ab_y * ap_x;

	if (det == 0)
		return (on_the_line);
	else if (det > 0)
		return (left_side);
	return (right_side);

}	

/*
 * On teste le point avec les trois cotes orientes A -> B, B -> C et C -> A.
 * Le point est strictement dans le triangle si les trois resultats sont
 * identiques et non nuls : trois left_side OU trois right_side.
 * Le cote depend de l'ordre des sommets. Si les resultats sont melanges,
 * ou si l'un vaut on_the_line, le point n'est pas strictement a l'interieur.
 */
bool	bsp( Point const a, Point const b, Point const c, Point const point)
{
	if (ft_get_point_side(a, b, point) == left_side && 
	ft_get_point_side(b,c,point) == left_side && 
	ft_get_point_side(c,a,point) == left_side)
		return (true);
	else if (ft_get_point_side(a, b, point) == right_side && 
	ft_get_point_side(b,c,point) == right_side && 
	ft_get_point_side(c,a,point) == right_side)
	return (true);
	else
		return (false);
}
