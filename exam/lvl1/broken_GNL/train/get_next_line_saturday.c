#include "get_next_line.h"

char *ft_strchr(char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] != 0)
	{
		if (s[i] == (char)c)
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
  	return dest;
}

size_t ft_strlen(char *s)
{
  size_t res; 
  
 	res = 0;
  	while (s[res])
  	{
    	res++;
  	}
  	return res;
}

int str_append_mem(char **s1, char *s2, size_t size2)
{
	size_t size1;
	
	if (*s1 == NULL)
		size1 = 0;
	else 
		size1 = ft_strlen(*s1);
	char *tmp = malloc(size2 + size1 + 1);
	if (!tmp)
	{
		free(*s1);
		return 0;
	}
	ft_memcpy(tmp, *s1, size1);
  	ft_memcpy(tmp + size1, s2, size2);
  	tmp[size1 + size2] = '\0';
  	free(*s1);
  	*s1 = tmp;
  	return 1; 
}

int str_append_str(char **s1, char *s2)
{
  return str_append_mem(s1, s2, ft_strlen(s2));
}

void *ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	i;
	size_t	n_cpy;

	i = 0;
	n_cpy = n;
	if (dest < src)
	{
		while (i < n)
		{
			((char*)dest)[i] = ((char*)src)[i];
			i++;
		}		
	}
  	else if (dest > src)
  	{
		while (n_cpy > 0)
		{
			n_cpy--;
			((char*)dest)[n_cpy] = ((char*)src)[n_cpy];
			
		}
  	}
  	else if (dest == src)
    	return dest;
	return dest;
}

char *get_next_line(int fd)
{
  static char b[BUFFER_SIZE + 1] = "";
  char *ret = NULL;
  char *tmp = ft_strchr(b, '\n');
  size_t	i;

  i = 0;
  while(tmp == NULL)
  {
    if (str_append_str(&ret, b) == 0)
    	return (NULL);
    int read_ret = read(fd, b, BUFFER_SIZE);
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

	if (tmp != NULL)
	{
		if (!str_append_mem(&ret, b, tmp - b + 1))
  		{
			free(ret);
			return NULL;
  		}
		while(tmp[i + 1])
		{
			b[i] = tmp[i + 1];
			i++;
		}
		b[i] = '\0';
	}
	else
	{
		if (ret == NULL || ret[0] == '\0')
		{
			free(ret);
			return(NULL);
		}
		b[0] = '\0';
	}
 
  return ret;
}
int	main(void)
{
	int		fd;
	char	str[] = "Hello";
	char	*dest;

	fd = open("get_next_line.h", O_RDONLY);
	dest = get_next_line(fd);
	printf("%s\n", dest);
	free (dest);
	close (fd);
	return (0);
}	


