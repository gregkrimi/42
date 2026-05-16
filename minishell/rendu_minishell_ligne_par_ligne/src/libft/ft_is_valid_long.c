#include "libft.h"
/*
** read_long_sign() lit le signe optionnel et avance l'index.
**
** Exemple :
**   "-42" retourne -1 et place i sur le premier chiffre.
**
** Exemple complet avec l'evolution des variables :
**   str = "-42"
**   *i = 0
**   str[*i] vaut '-'
**   sign devient -1
**   (*i)++ place i sur '4'
**   retourne -1
*/
/*
** LOGIQUE DE LA FONCTION read_long_sign()
**
** Role: lire un signe optionnel pour ft_is_valid_long.
** Pourquoi: exit accepte +42 et -42.
** La fonction avance l index pour que la verification lise ensuite seulement
** les chiffres.
** Exemple: -42 retourne sign=-1 et place i sur 4.
*/
static int	read_long_sign(char *str, int *i)
{
	int	sign;

	sign = 1;
	if (str[*i] == '+' || str[*i] == '-')
	{
		if (str[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

/*
** long_limit() donne la limite positive selon le signe.
**
** Pourquoi deux limites ?
** LONG_MAX vaut 9223372036854775807.
** LONG_MIN descend jusqu'a -9223372036854775808, donc la valeur absolue
** autorisee est plus grande de 1 pour un nombre negatif.
*/
/*
** LOGIQUE DE LA FONCTION long_limit()
**
** Role: choisir la limite autorisee selon le signe.
** Pourquoi: LONG_MIN a une valeur absolue plus grande de 1 que LONG_MAX.
** Positif: 9223372036854775807. Negatif: 9223372036854775808 autorise en
** valeur absolue.
** Exemple: -9223372036854775808 est valide, +9223372036854775808 ne l est
** pas.
**
** Exemple complet avec l'evolution des variables :
**   sign = 1
**     retourne LLONG_MAX
**
**   sign = -1
**     retourne LLONG_MAX + 1
**     cela autorise la valeur absolue de LONG_MIN
*/
static unsigned long long	long_limit(int sign)
{
	if (sign == 1)
		return (LLONG_MAX);
	return ((unsigned long long)LLONG_MAX + 1);
}

/*
** check_long_digits() valide les chiffres et le depassement.
**
** On verifie le depassement avant de faire result * 10 + digit.
** Comme ca, on ne provoque pas d'overflow pendant la verification.
**
** Exemple :
**   "9223372036854775808" est refuse pour un nombre positif.
*/
/*
** LOGIQUE DE LA FONCTION check_long_digits()
**
** Role: verifier que tous les caracteres sont des chiffres et qu il n y a
** pas overflow.
** Pourquoi: il faut refuser les nombres trop grands avant que le calcul
** deborde.
** La formule teste le depassement avant result * 10 + digit.
** Exemple: 9223372036854775808 est refuse pour un positif.
**
** Exemple complet avec l'evolution des variables :
**   str = "42", i = 0, limit = LLONG_MAX
**   result = 0
**
**   chiffre '4':
**     pas de depassement
**     result devient 4
**
**   chiffre '2':
**     pas de depassement
**     result devient 42
**
**   fin de string, retourne 1
*/
static int	check_long_digits(char *str, int i, unsigned long long limit)
{
	unsigned long long	result;

	result = 0;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		if (result > (limit - (str[i] - '0')) / 10)
			return (0);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (1);
}

/*
** ft_is_valid_long() verifie que str est un nombre valide pour exit.
**
** Pourquoi pour exit ?
** Le builtin exit doit accepter un argument numerique dans la limite d'un
** long. Si l'argument depasse cette limite, bash affiche :
**   numeric argument required
*/
/*
** LOGIQUE DE LA FONCTION ft_is_valid_long()
**
** Role: valider l argument numerique de exit.
** Pourquoi: exit abc ou un nombre hors long doit afficher numeric argument
** required et quitter avec 2.
** La fonction accepte un signe optionnel puis exige au moins un chiffre
** valide.
** Exemple: exit 42 est valide, exit + est invalide.
**
** Exemple complet avec l'evolution des variables :
**   str = "-42"
**   i = 0
**   sign = read_long_sign(str, &i), donc -1 et i pointe sur '4'
**   limit = long_limit(sign)
**   check_long_digits(str, i, limit) retourne 1
**   ft_is_valid_long retourne 1
**
**   avec str = "+":
**     read_long_sign avance apres '+'
**     str[i] vaut '\0', retourne 0
*/
int	ft_is_valid_long(char *str)
{
	int					i;
	int					sign;
	unsigned long long	limit;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	sign = read_long_sign(str, &i);
	if (!str[i])
		return (0);
	limit = long_limit(sign);
	return (check_long_digits(str, i, limit));
}
