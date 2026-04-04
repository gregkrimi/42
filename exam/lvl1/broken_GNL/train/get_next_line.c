#include "get_next_line.h"

char *ft_strchr(char *s, int c)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == c)
			return (s + i);
		i++;
	}
	if (c == '\0')
		return (s + i);
	return (NULL);
}

void *ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		((char *)dest)[i] = ((char *)src)[i];
		i++;
	}
	return (dest);
}

size_t ft_strlen(char *s)
{
  size_t res = 0;
  if (!s || s[res] == '\0')
	return (0);
  while (s[res])
  {
    res++;
  }
  return res;
}


int ft_str_append_mem(char **s1, char *s2, size_t size2)
{
	if (size2 == 0)
		return (0);

  	size_t size1;
	if (*s1 == NULL)
		size1 = 0;
	else
		size1 = ft_strlen(*s1);
  	char *tmp = malloc(size2 + size1 + 1);
  	if (!tmp)
    	return 1;
	ft_memcpy(tmp, *s1, size1);
	ft_memcpy(tmp + size1, s2, size2);
	tmp[size1 + size2] = '\0';
  	free(*s1);
  	*s1 = tmp;
	return 0; 
}

int ft_str_append_str(char **s1, char *s2)
{
  return ft_str_append_mem(s1, s2, ft_strlen(s2));
}

int	main(void)
{
	char	*str;
	char	find[100] = "World ";

	str = NULL;
	ft_str_append_str(&str, find);
	printf("%s\n",str);
	free (str);
	return (0);
}

void *ft_memmove(void *dest, const void *src, size_t n)
{

	size_t	i;

	if (n == 0 || dest == src)
		return dest;
  	if (dest < src)
	{	
		i = 0;
		while (i < n)
		{
			i++;
			((char *)dest)[i] = ((char *)src)[i];
		}
	}
	else if (dest > src)
	{
		i = n;
		while (i > 0)
		{
			((char *)dest)[i] = ((char *)src)[i];
			i--;
		}
	}
  	return dest;
}

char *get_next_line(int fd)
{
  	static 	char b[BUFFER_SIZE + 1] = "";
  	char 	*ret = NULL;
  	char 	*tmp = ft_strchr(b, '\n');
  	size_t	i;
	int 	read_ret;

  while(tmp == NULL)
  {
    if (str_append_str(&ret, b) == 0)
	{
		free(ret);
		return (NULL);
	}
   
	read_ret = read(fd, b, BUFFER_SIZE);
    if (read_ret == -1)
	{
		free(ret);
		return (NULL);
	}
	if (read_ret == 0)
		break;
	b[read_ret] = '\0';
	tmp = ft_strchr(b, '\n');
  }
  if (tmp)
  {
	  if (str_append_mem(&ret, b, tmp - b + 1) == 1)
	  {
		free(ret);
		return NULL;
	  }
	  i = 0;
	  while (tmp[i + 1])
	  {
		b[i] = tmp[i + 1];
		i++;
	  }
	  b[i] = '\0';
  }
  if (ret == NULL || ret[0] == '\0')
  {
    free(ret);
    return NULL;
  }
  b[0] = '\0';
  return ret;
}