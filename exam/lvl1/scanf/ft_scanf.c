#include <stdarg.h>
#include <stdio.h>
#include <ctype.h>

#define FT_SCANF_MATCH 1
#define FT_SCANF_MATCH_FAIL 0
#define FT_SCANF_INPUT_FAIL -1

/*
** Toute la difficulte de cet exercice vient du fait que scanf()
** ne se contente pas de "lire un type".
**
** Il faut aussi reproduire :
** - la gestion des espaces du format
** - la difference entre "matching failure" et "input failure"
** - le comportement particulier de %c, qui ne saute PAS les espaces
**
** Dans ce fichier :
** - FT_SCANF_MATCH       = succes
** - FT_SCANF_MATCH_FAIL  = l'entree ne correspond pas au format
** - FT_SCANF_INPUT_FAIL  = EOF / erreur avant de pouvoir finir l'etape
*/

/*
** Une suite d'espaces dans le format signifie :
** "consomme tous les espaces d'entree, puis remets le premier non-espace".
**
** Exemple :
**   format : "   %d"
**   entree : "\n\t  42"
**
** On doit ignorer toute la partie blanche, puis laisser le '4'
** disponible pour la conversion suivante.
*/
static int	match_space(FILE *f)
{
	int	c;

	c = fgetc(f);
	while (c != EOF)
	{
		if (!isspace(c))
		{
			ungetc(c, f);
			return (FT_SCANF_MATCH);
		}
		c = fgetc(f);
	}
	if (ferror(f))
		return (FT_SCANF_INPUT_FAIL);
	return (FT_SCANF_INPUT_FAIL);
}

/*
** Essaie de faire correspondre un caractere litteral du format.
**
** Exemple :
**   format : "ab%d"
**   entree : "ab42"
**
** Ici les deux premiers caracteres sont de simples caracteres a matcher.
**
** Si on lit un mauvais caractere, il faut le remettre dans le flux,
** car scanf() s'arrete sans consommer le caractere fautif.
*/
static int	match_char(FILE *f, char expected)
{
	int	c;

	c = fgetc(f);
	if (c == EOF)
		return (FT_SCANF_INPUT_FAIL);
	if (c != (unsigned char)expected)
	{
		ungetc(c, f);
		return (FT_SCANF_MATCH_FAIL);
	}
	return (FT_SCANF_MATCH);
}

/*
** %c lit exactement un caractere, meme si c'est un espace ou un '\n'.
**
** C'est la grosse difference avec %d et %s.
*/
static int	scan_char(FILE *f, va_list ap)
{
	char	*out;
	int		c;

	out = va_arg(ap, char *);
	c = fgetc(f);
	if (c == EOF)
		return (FT_SCANF_INPUT_FAIL);
	*out = (char)c;
	return (FT_SCANF_MATCH);
}

/*
** %d :
** - saute les espaces avant d'arriver ici
** - accepte un signe optionnel
** - exige ensuite au moins un chiffre
**
** Si on lit seulement '+' ou '-' sans chiffre derriere,
** ce n'est PAS une conversion reussie.
**
** Point subtil :
** le vrai scanf() consomme quand meme le signe deja lu,
** mais laisse le premier caractere non valide pour la suite.
*/
static int	scan_int(FILE *f, va_list ap)
{
	int		*out;
	long	value;
	int		sign;
	int		c;

	out = va_arg(ap, int *);
	value = 0;
	sign = 1;
	c = fgetc(f);
	if (c == EOF)
		return (FT_SCANF_INPUT_FAIL);
	if (c == '+' || c == '-')
	{
		if (c == '-')
			sign = -1;
		c = fgetc(f);
		if (c == EOF)
			return (FT_SCANF_MATCH_FAIL);
	}
	if (!isdigit(c))
	{
		ungetc(c, f);
		return (FT_SCANF_MATCH_FAIL);
	}
	while (c != EOF && isdigit(c))
	{
		value = (value * 10) + (c - '0');
		c = fgetc(f);
	}
	if (c != EOF)
		ungetc(c, f);
	*out = (int)(value * sign);
	return (FT_SCANF_MATCH);
}

/*
** %s :
** - saute les espaces avant d'arriver ici
** - lit jusqu'au prochain espace ou EOF
** - ajoute le '\0' final
**
** Il faut lire au moins un caractere non blanc pour reussir.
*/
static int	scan_string(FILE *f, va_list ap)
{
	char	*out;
	int		c;
	int		len;

	out = va_arg(ap, char *);
	len = 0;
	c = fgetc(f);
	if (c == EOF)
		return (FT_SCANF_INPUT_FAIL);
	if (isspace(c))
	{
		ungetc(c, f);
		return (FT_SCANF_MATCH_FAIL);
	}
	while (c != EOF && !isspace(c))
	{
		out[len] = (char)c;
		len++;
		c = fgetc(f);
	}
	if (c != EOF)
		ungetc(c, f);
	out[len] = '\0';
	return (FT_SCANF_MATCH);
}

/*
** Redirige vers la bonne conversion.
**
** Le sujet demande seulement :
** - %c
** - %d
** - %s
**
** On gere aussi "%%" comme un simple caractere '%' litteral,
** ce qui reste coherent avec le vrai scanf().
*/
static int	match_conv(FILE *f, const char **format, va_list ap, int *assigned)
{
	if (**format == 'c')
		return (scan_char(f, ap));
	if (**format == 'd')
	{
		if (match_space(f) == FT_SCANF_INPUT_FAIL)
			return (FT_SCANF_INPUT_FAIL);
		return (scan_int(f, ap));
	}
	if (**format == 's')
	{
		if (match_space(f) == FT_SCANF_INPUT_FAIL)
			return (FT_SCANF_INPUT_FAIL);
		return (scan_string(f, ap));
	}
	if (**format == '%')
	{
		*assigned = 0;
		return (match_char(f, '%'));
	}
	if (**format == '\0')
		return (FT_SCANF_MATCH_FAIL);
	return (FT_SCANF_MATCH_FAIL);
}

/*
** Meme idee que vfscanf():
** - on parcourt le format
** - on consomme l'entree petit a petit
** - on compte seulement les conversions vraiment assignees
**
** Retour :
** - nombre de conversions reussies
** - 0 en cas de matching failure avant toute conversion
** - EOF en cas d'input failure avant toute conversion
*/
static int	ft_vfscanf(FILE *f, const char *format, va_list ap)
{
	int	status;
	int	nconv;
	int	count_this_step;

	status = FT_SCANF_MATCH;
	nconv = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			count_this_step = 1;
			status = match_conv(f, &format, ap, &count_this_step);
			if (status != FT_SCANF_MATCH)
				break ;
			nconv += count_this_step;
			if (*format == '\0')
				break ;
			format++;
			continue ;
		}
		if (isspace((unsigned char)*format))
		{
			while (isspace((unsigned char)*format))
				format++;
			status = match_space(f);
			if (status == FT_SCANF_INPUT_FAIL)
				break ;
			continue ;
		}
		status = match_char(f, *format);
		if (status != FT_SCANF_MATCH)
			break ;
		format++;
	}
	if (ferror(f))
		return (EOF);
	if (status == FT_SCANF_INPUT_FAIL && nconv == 0)
		return (EOF);
	return (nconv);
}

int	ft_scanf(const char *format, ...)
{
	va_list	ap;
	int		ret;

	va_start(ap, format);
	ret = ft_vfscanf(stdin, format, ap);
	va_end(ap);
	return (ret);
}
