/*
** Assignment name  : argo
** Expected files   : argo.c
** Allowed functions: getc, ungetc, printf, malloc, calloc, realloc, free,
**                    isdigit, fscanf, write
**
** Write the following function:
**
** int argo(json *dst, FILE *stream);
**
** The function parses a small JSON file into the AST declared in argo.h.
** Only integers, strings and maps/objects have to be handled.
**
** Strings only support escaping for:
** - backslash: "\\"
** - quotation mark: "\""
**
** Spaces are not skipped: outside of strings they are invalid tokens.
*/

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

/*
** In the exam, this structure is normally provided by argo.h.
** It is repeated here so this file stays directly testable while training.
*/

#ifndef ARGO_H

typedef struct pair	pair;

typedef struct json
{
	enum
	{
		MAP,
		INTEGER,
		STRING
	}	type;
	union
	{
		struct
		{
			pair	*data;
			size_t	size;
		}	map;
		int		integer;
		char	*string;
	};
}	json;

struct pair
{
	char	*key;
	json	value;
};

#endif

/*
** Small grammar:
**
** value = integer | string | map
** map   = '{' [ string ':' value { ',' string ':' value } ] '}'
*/

static int	parse_value(json *dst, FILE *stream);

static int	peek(FILE *stream)
{
	int	c;

	c = getc(stream);
	if (c != EOF)
		ungetc(c, stream);
	return (c);
}

static int	unexpected(int c)
{
	if (c == EOF)
		printf("unexpected end of input\n");
	else
		printf("unexpected token '%c'\n", c);
	return (-1);
}

static void	free_json(json *dst)
{
	size_t	i;

	if (dst->type == STRING)
		free(dst->string);
	else if (dst->type == MAP)
	{
		i = 0;
		while (i < dst->map.size)
		{
			free(dst->map.data[i].key);
			free_json(&dst->map.data[i].value);
			i++;
		}
		free(dst->map.data);
	}
}

static int	push_char(char **str, size_t *len, int c)
{
	char	*tmp;

	tmp = realloc(*str, *len + 2);
	if (!tmp)
	{
		free(*str);
		*str = NULL;
		return (-1);
	}
	*str = tmp;
	(*str)[*len] = (char)c;
	(*len)++;
	(*str)[*len] = '\0';
	return (1);
}

static int	parse_string_raw(char **dst, FILE *stream)
{
	char	*str;
	size_t	len;
	int		c;

	c = getc(stream);
	if (c != '"')
		return (unexpected(c));
	str = malloc(1);
	if (!str)
		return (-1);
	str[0] = '\0';
	len = 0;
	while (1)
	{
		c = getc(stream);
		if (c == EOF)
		{
			free(str);
			return (unexpected(EOF));
		}
		if (c == '"')
		{
			*dst = str;
			return (1);
		}
		if (c == '\\')
		{
			c = getc(stream);
			if (c == EOF)
			{
				free(str);
				return (unexpected(EOF));
			}
			if (c != '\\' && c != '"')
			{
				free(str);
				return (unexpected(c));
			}
		}
		if (push_char(&str, &len, c) == -1)
			return (-1);
	}
}

static int	parse_string(json *dst, FILE *stream)
{
	dst->type = STRING;
	return (parse_string_raw(&dst->string, stream));
}

static int	parse_integer(json *dst, FILE *stream)
{
	int	c;
	int	sign;
	int	value;

	sign = 1;
	value = 0;
	c = peek(stream);
	if (c == '-')
	{
		sign = -1;
		getc(stream);
		c = peek(stream);
	}
	if (c == EOF)
		return (unexpected(EOF));
	if (!isdigit((unsigned char)c))
		return (unexpected(c));
	while (c != EOF && isdigit((unsigned char)c))
	{
		value = value * 10 + c - '0';
		getc(stream);
		c = peek(stream);
	}
	dst->type = INTEGER;
	dst->integer = value * sign;
	return (1);
}

static int	append_pair(json *map, char *key, json value)
{
	pair	*tmp;

	tmp = realloc(map->map.data, sizeof(pair) * (map->map.size + 1));
	if (!tmp)
	{
		free(key);
		free_json(&value);
		return (-1);
	}
	map->map.data = tmp;
	map->map.data[map->map.size].key = key;
	map->map.data[map->map.size].value = value;
	map->map.size++;
	return (1);
}

static int	parse_map(json *dst, FILE *stream)
{
	char	*key;
	json	value;
	int		c;

	dst->type = MAP;
	dst->map.data = NULL;
	dst->map.size = 0;
	getc(stream);
	c = peek(stream);
	if (c == '}')
	{
		getc(stream);
		return (1);
	}
	while (1)
	{
		key = NULL;
		if (peek(stream) != '"')
		{
			free_json(dst);
			return (unexpected(peek(stream)));
		}
		if (parse_string_raw(&key, stream) == -1)
		{
			free_json(dst);
			return (-1);
		}
		c = getc(stream);
		if (c != ':')
		{
			free(key);
			free_json(dst);
			return (unexpected(c));
		}
		if (parse_value(&value, stream) == -1)
		{
			free(key);
			free_json(dst);
			return (-1);
		}
		if (append_pair(dst, key, value) == -1)
		{
			free_json(dst);
			return (-1);
		}
		c = getc(stream);
		if (c == '}')
			return (1);
		if (c != ',')
		{
			free_json(dst);
			return (unexpected(c));
		}
	}
}

static int	parse_value(json *dst, FILE *stream)
{
	int	c;

	c = peek(stream);
	if (c == EOF)
		return (unexpected(EOF));
	if (c == '"')
		return (parse_string(dst, stream));
	if (c == '{')
		return (parse_map(dst, stream));
	if (c == '-' || isdigit((unsigned char)c))
		return (parse_integer(dst, stream));
	return (unexpected(c));
}

int	argo(json *dst, FILE *stream)
{
	int	c;

	if (!dst || !stream)
		return (-1);
	if (parse_value(dst, stream) == -1)
		return (-1);
	c = peek(stream);
	if (c != EOF)
	{
		free_json(dst);
		return (unexpected(c));
	}
	return (1);
}

#ifdef TEST_ARGO

static void	serialize_string(char *str)
{
	size_t	i;

	i = 0;
	printf("\"");
	while (str[i])
	{
		if (str[i] == '\\' || str[i] == '"')
			printf("\\%c", str[i]);
		else
			printf("%c", str[i]);
		i++;
	}
	printf("\"");
}

static void	serialize_json(json *src)
{
	size_t	i;

	if (src->type == INTEGER)
		printf("%d", src->integer);
	else if (src->type == STRING)
		serialize_string(src->string);
	else if (src->type == MAP)
	{
		i = 0;
		printf("{");
		while (i < src->map.size)
		{
			if (i > 0)
				printf(",");
			serialize_string(src->map.data[i].key);
			printf(":");
			serialize_json(&src->map.data[i].value);
			i++;
		}
		printf("}");
	}
}

/*
** TEST MAIN:
** Compile with:
** cc -Wall -Wextra -Werror -DTEST_ARGO advanced/argo.c -o /tmp/argo
*/
int	main(int argc, char **argv)
{
	FILE	*stream;
	json	dst;

	if (argc != 2)
		return (1);
	stream = fopen(argv[1], "r");
	if (!stream)
		return (1);
	if (argo(&dst, stream) == -1)
	{
		fclose(stream);
		return (1);
	}
	serialize_json(&dst);
	free_json(&dst);
	fclose(stream);
	return (0);
}

#endif
