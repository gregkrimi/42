

#include <ctype.h>
#include <stdio.h>

typedef	struct s_parser
{
	char	*s;
	int		error;
}	t_parser;

int	ft_print_unexpected(char c)
{
	if (c == 0)
		return (printf("unexoected end\n"));
	return (printf("unexpected token %c\n", c));
}
int	ft_fail(t_parser *p)
{
	p->error = 1;
	if (ft_print_unexpected(*p->s) < 0)
		return (1);
	return (1);
}

int	ft_parse_term(t_parser *p, int *value);

int	ft_parse_factor(t_parser *p, int *value)
{
	if (p->error == 1)
		return (1);
	if (isdigit((unsigned char)(*p->s)))
	{
		*value = *p->s - '0';
		p->s++;
		return (0); 
	}
	if (*p->s == '(')
	{
		p->s++;
		if (ft_parse_expr(p, value))
			return (1);
		if (*p->s != ')')
			return (ft_fail(p));
		p->s++;
		return (0);
	}
	return (ft_fail(p));
}
int	ft_parse_term(t_parser *p, int *value)
{
	int	right;

	if (p->error == 1)
		return (1);
	while (*p->s == '*')
	{
		p->s++;
		if (ft_parse_factor(p, &right))
			return (1);
		*value *= right; 
	}
	return (0);
}