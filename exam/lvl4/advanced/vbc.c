/*
** Assignment name  : vbc
** Expected files   : *.c *.h
** Allowed functions: malloc, calloc, realloc, free, printf, isdigit, write
**
** Write a program that will print the result of a math expression given as
** argument.
**
** You must handle:
** - numbers from 0 to 9
** - addition '+'
** - multiplication '*'
** - parenthesis '(' and ')'
**
** No whitespaces have to be handled.
**
** On error:
** "Unexpected token '<token>'\n"
** or, if the token is the end of the string:
** "Unexpected end of input\n"
**
** The program must return 1 on error.
*/

#include <ctype.h>
#include <stdio.h>

/*
** Grammar used by this parser:
**
** expr   = term { '+' term }
** term   = factor { '*' factor }
** factor = digit | '(' expr ')'
**
** The separation between expr and term is what gives '*' priority over '+'.
*/

typedef struct s_parser
{
	char	*s;
	int		error;
}	t_parser;

static int	print_unexpected(char c)
{
	if (c == '\0')
		return (printf("Unexpected end of input\n"));
	return (printf("Unexpected token '%c'\n", c));
}

static int	fail(t_parser *p)
{
	p->error = 1;
	if (print_unexpected(*p->s) < 0)
		return (1);
	return (1);
}

static int	parse_expr(t_parser *p, int *value);

static int	parse_factor(t_parser *p, int *value)
{
	if (p->error)
		return (1);
	if (isdigit((unsigned char)*p->s))
	{
		*value = *p->s - '0';
		p->s++;
		return (0);
	}
	if (*p->s == '(')
	{
		p->s++;
		if (parse_expr(p, value))
			return (1);
		if (*p->s != ')')
			return (fail(p));
		p->s++;
		return (0);
	}
	return (fail(p));
}

static int	parse_term(t_parser *p, int *value)
{
	int	right;

	if (parse_factor(p, value))
		return (1);
	while (*p->s == '*')
	{
		p->s++;
		if (parse_factor(p, &right))
			return (1);
		*value *= right;
	}
	return (0);
}

static int	parse_expr(t_parser *p, int *value)
{
	int	right;

	if (parse_term(p, value))
		return (1);
	while (*p->s == '+')
	{
		p->s++;
		if (parse_term(p, &right))
			return (1);
		*value += right;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_parser	p;
	int			result;

	if (argc != 2)
		return (1);
	p.s = argv[1];
	p.error = 0;
	if (parse_expr(&p, &result))
		return (1);
	if (*p.s != '\0')
		return (fail(&p));
	if (printf("%d\n", result) < 0)
		return (1);
	return (0);
}
